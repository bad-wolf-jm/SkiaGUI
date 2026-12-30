#include <algorithm>
#include <cctype>
#include <deque>
#include <iostream>
#include <optional>
#include <string>
#include <sys/select.h>
#include <termios.h>
#include <unistd.h>
#include <unordered_map>
#include <vector>

// ============================================================================
// 1. Key Representation & Terminal Raw Mode
// ============================================================================

enum class KeyCode
{
    None,
    Char,
    Escape,
    Enter,
    Backspace,
    Up,
    Down,
    Left,
    Right
};

struct KeyEvent
{
    KeyCode code = KeyCode::None;
    char    ch   = 0;

    bool operator==( const KeyEvent &o ) const
    {
        return code == o.code && ch == o.ch;
    }
};

class TerminalRawMode
{
    termios orig_{};
    bool    active_ = false;

  public:
    TerminalRawMode()
    {
        if( tcgetattr( STDIN_FILENO, &orig_ ) == 0 )
        {
            termios raw = orig_;
            raw.c_iflag &= ~( BRKINT | ICRNL | INPCK | ISTRIP | IXON );
            raw.c_oflag &= ~( OPOST );
            raw.c_cflag |= ( CS8 );
            raw.c_lflag &= ~( ECHO | ICANON | IEXTEN | ISIG );
            raw.c_cc[VMIN]  = 0;
            raw.c_cc[VTIME] = 0;
            tcsetattr( STDIN_FILENO, TCSAFLUSH, &raw );
            active_ = true;
        }
    }

    ~TerminalRawMode()
    {
        if( active_ )
            tcsetattr( STDIN_FILENO, TCSAFLUSH, &orig_ );
    }
};

// Reads a byte with timeout in milliseconds (used to distinguish lone ESC vs CSI sequences)
bool read_byte_timeout( char &out, int timeout_ms )
{
    fd_set fds;
    FD_ZERO( &fds );
    FD_SET( STDIN_FILENO, &fds );

    timeval tv{};
    tv.tv_sec  = timeout_ms / 1000;
    tv.tv_usec = ( timeout_ms % 1000 ) * 1000;

    int ready = select( STDIN_FILENO + 1, &fds, nullptr, nullptr, timeout_ms < 0 ? nullptr : &tv );
    if( ready > 0 && FD_ISSET( STDIN_FILENO, &fds ) )
    {
        return read( STDIN_FILENO, &out, 1 ) == 1;
    }
    return false;
}

KeyEvent read_terminal_key( int ttimeoutlen_ms = 50 )
{
    char c = 0;
    if( !read_byte_timeout( c, -1 ) )
        return {}; // Block until first byte arrives

    if( c == '\x1b' )
    {
        char seq[2];
        // Wait briefly for '['; if nothing arrives, it's a literal Escape key
        if( !read_byte_timeout( seq[0], ttimeoutlen_ms ) )
        {
            return { KeyCode::Escape, 0 };
        }
        if( seq[0] == '[' && read_byte_timeout( seq[1], ttimeoutlen_ms ) )
        {
            switch( seq[1] )
            {
            case 'A':
                return { KeyCode::Up, 0 };
            case 'B':
                return { KeyCode::Down, 0 };
            case 'C':
                return { KeyCode::Right, 0 };
            case 'D':
                return { KeyCode::Left, 0 };
            }
        }
        return { KeyCode::Escape, 0 };
    }
    if( c == '\r' || c == '\n' )
        return { KeyCode::Enter, 0 };
    if( c == 127 || c == '\b' )
        return { KeyCode::Backspace, 0 };
    return { KeyCode::Char, c };
}

// ============================================================================
// 2. Typeahead Queue & Remap Engine
// ============================================================================

enum class Mode
{
    Normal,
    Insert,
    Command
};

class InputMapper
{
    std::deque<KeyEvent> typeahead_;
    // Simple string-to-string key mappings per mode (e.g., "jk" -> "<Esc>")
    std::unordered_map<Mode, std::unordered_map<std::string, std::vector<KeyEvent>>> maps_;
    std::string                                                                      pending_seq_;

  public:
    void add_mapping( Mode mode, const std::string &lhs, const std::vector<KeyEvent> &rhs )
    {
        maps_[mode][lhs] = rhs;
    }

    void push_front( const std::vector<KeyEvent> &keys )
    {
        for( auto it = keys.rbegin(); it != keys.rend(); ++it )
        {
            typeahead_.push_front( *it );
        }
    }

    KeyEvent next_key( Mode mode, int timeoutlen_ms = 500 )
    {
        if( !typeahead_.empty() )
        {
            KeyEvent k = typeahead_.front();
            typeahead_.pop_front();
            return k;
        }

        const auto &mode_map = maps_[mode];
        while( true )
        {
            int      wait_ms = pending_seq_.empty() ? -1 : timeoutlen_ms;
            KeyEvent k       = read_terminal_key( 50 ); // Initial block handled inside if pending_seq_ empty
            (void)wait_ms;

            if( k.code != KeyCode::Char )
            {
                if( !pending_seq_.empty() )
                {
                    // Flush buffered chars before emitting non-char key
                    for( size_t i = 1; i < pending_seq_.size(); ++i )
                        typeahead_.push_back( { KeyCode::Char, pending_seq_[i] } );
                    typeahead_.push_back( k );
                    char first = pending_seq_[0];
                    pending_seq_.clear();
                    return { KeyCode::Char, first };
                }
                return k;
            }

            pending_seq_.push_back( k.ch );

            // Exact match found
            auto exact = mode_map.find( pending_seq_ );
            if( exact != mode_map.end() )
            {
                pending_seq_.clear();
                push_front( exact->second );
                KeyEvent out = typeahead_.front();
                typeahead_.pop_front();
                return out;
            }

            // Check if current sequence is a prefix of any mapping
            bool is_prefix = false;
            for( const auto &[lhs, _] : mode_map )
            {
                if( lhs.rfind( pending_seq_, 0 ) == 0 )
                {
                    is_prefix = true;
                    break;
                }
            }

            if( !is_prefix )
            {
                for( size_t i = 1; i < pending_seq_.size(); ++i )
                    typeahead_.push_back( { KeyCode::Char, pending_seq_[i] } );
                char first = pending_seq_[0];
                pending_seq_.clear();
                return { KeyCode::Char, first };
            }
        }
    }
};

// ============================================================================
// 3. Text Buffer & Vim Modal State Machine
// ============================================================================

struct Position
{
    int row = 0;
    int col = 0;
};

struct MotionResult
{
    Position target{};
    bool     linewise = false;
    bool     valid    = false;
};

class VimEditor
{
    std::vector<std::string> lines_ = { "Hello world from C++ Vim!", "Try motions: 2w, b, j, k, $, 0",
                                        "Try operators: dw, 2dd, ciw, x, i, :q" };
    Position                 cursor_{ 0, 0 };
    Mode                     mode_ = Mode::Normal;
    std::string              cmd_buffer_;
    std::string              status_msg_ = "-- NORMAL --";
    bool                     running_    = true;

    // Normal-mode grammar registers
    int  count1_                 = 0;
    char pending_op_             = 0; // 'd' (delete), 'c' (change)
    int  count2_                 = 0;
    char pending_textobj_prefix_ = 0; // 'i' (inner), 'a' (around)

    void reset_grammar()
    {
        count1_                 = 0;
        pending_op_             = 0;
        count2_                 = 0;
        pending_textobj_prefix_ = 0;
    }

    int effective_count() const
    {
        int c1 = ( count1_ == 0 ) ? 1 : count1_;
        int c2 = ( count2_ == 0 ) ? 1 : count2_;
        return c1 * c2;
    }

    void clamp_cursor()
    {
        if( lines_.empty() )
            lines_.push_back( "" );
        cursor_.row = std::clamp( cursor_.row, 0, static_cast<int>( lines_.size() ) - 1 );
        int max_col = static_cast<int>( lines_[cursor_.row].size() );
        if( mode_ == Mode::Normal && max_col > 0 )
            max_col -= 1;
        cursor_.col = std::clamp( cursor_.col, 0, std::max( 0, max_col ) );
    }

    MotionResult compute_motion( char motion, int count )
    {
        Position           p    = cursor_;
        const std::string &line = lines_[p.row];

        switch( motion )
        {
        case 'h':
            p.col = std::max( 0, p.col - count );
            return { p, false, true };
        case 'l':
            p.col = std::min( (int)line.size(), p.col + count );
            return { p, false, true };
        case 'j':
            p.row = std::min( (int)lines_.size() - 1, p.row + count );
            return { p, true, true };
        case 'k':
            p.row = std::max( 0, p.row - count );
            return { p, true, true };
        case '0':
            p.col = 0;
            return { p, false, true };
        case '$':
            p.col = (int)line.size();
            return { p, false, true };
        case 'w':
        {
            for( int n = 0; n < count; ++n )
            {
                const std::string &cur = lines_[p.row];
                while( p.col < (int)cur.size() && !std::isspace( (unsigned char)cur[p.col] ) )
                    p.col++;
                while( p.col < (int)cur.size() && std::isspace( (unsigned char)cur[p.col] ) )
                    p.col++;
                if( p.col >= (int)cur.size() && p.row + 1 < (int)lines_.size() )
                {
                    p.row++;
                    p.col = 0;
                }
            }
            return { p, false, true };
        }
        case 'b':
        {
            for( int n = 0; n < count; ++n )
            {
                if( p.col == 0 && p.row > 0 )
                {
                    p.row--;
                    p.col = (int)lines_[p.row].size();
                }
                const std::string &cur = lines_[p.row];
                while( p.col > 0 && std::isspace( (unsigned char)cur[p.col - 1] ) )
                    p.col--;
                while( p.col > 0 && !std::isspace( (unsigned char)cur[p.col - 1] ) )
                    p.col--;
            }
            return { p, false, true };
        }
        }
        return {};
    }

    void apply_operator_range( char op, Position start, Position end, bool linewise )
    {
        if( linewise )
        {
            int r1 = std::min( start.row, end.row );
            int r2 = std::max( start.row, end.row );
            lines_.erase( lines_.begin() + r1, lines_.begin() + r2 + 1 );
            if( lines_.empty() )
                lines_.push_back( "" );
            cursor_ = { std::min( r1, (int)lines_.size() - 1 ), 0 };
            if( op == 'c' )
            {
                lines_.insert( lines_.begin() + cursor_.row, "" );
                mode_       = Mode::Insert;
                status_msg_ = "-- INSERT --";
            }
        }
        else if( start.row == end.row )
        {
            int c1 = std::min( start.col, end.col );
            int c2 = std::min( (int)lines_[start.row].size(), std::max( start.col, end.col ) );

            lines_[start.row].erase( c1, c2 - c1 );
            cursor_ = { start.row, c1 };
            if( op == 'c' )
            {
                mode_       = Mode::Insert;
                status_msg_ = "-- INSERT --";
            }
        }
        clamp_cursor();
    }
    void handle_normal( KeyEvent k )
    {
        if( k.code == KeyCode::Escape )
        {
            reset_grammar();
            return;
        }
        if( k.code != KeyCode::Char )
            return;
        char c = k.ch;
        // 1. Accumulate counts ([count1] or [count2] after operator)
        if( std::isdigit( (unsigned char)c ) && !( c == '0' && count1_ == 0 && pending_op_ == 0 ) )
        {
            int digit = c - '0';
            if( pending_op_ == 0 )
                count1_ = count1_ * 10 + digit;
            else
                count2_ = count2_ * 10 + digit;
            return;
        }
        // 2. Text object handling (e.g., ciw, diw)
        if( pending_op_ != 0 && ( c == 'i' || c == 'a' ) && pending_textobj_prefix_ == 0 )
        {
            pending_textobj_prefix_ = c;
            return;
        }
        if( pending_op_ != 0 && pending_textobj_prefix_ != 0 && c == 'w' )
        {
            std::string &line = lines_[cursor_.row];
            int          l = cursor_.col, r = cursor_.col;
            while( l > 0 && std::isalnum( (unsigned char)line[l - 1] ) )
                l--;
            while( r < (int)line.size() && std::isalnum( (unsigned char)line[r] ) )
                r++;
            apply_operator_range( pending_op_, { cursor_.row, l }, { cursor_.row, r }, false );
            reset_grammar();
            return;
        }
        // 3. Doubled linewise operators (dd, cc)
        if( pending_op_ != 0 && c == pending_op_ )
        {
            int end_row = std::min( (int)lines_.size() - 1, cursor_.row + effective_count() - 1 );
            apply_operator_range( pending_op_, cursor_, { end_row, 0 }, true );
            reset_grammar();
            return;
        }
        // 4. Start an operator ('d', 'c')
        if( pending_op_ == 0 && ( c == 'd' || c == 'c' ) )
        {
            pending_op_ = c;
            return;
        }
        // 5. Motions (standalone or paired with pending operator)
        MotionResult m = compute_motion( c, effective_count() );
        if( m.valid )
        {
            if( pending_op_ != 0 )
            {
                apply_operator_range( pending_op_, cursor_, m.target, m.linewise );
            }
            else
            {
                cursor_ = m.target;
                clamp_cursor();
            }
            reset_grammar();
            return;
        }
        // 6. Immediate Normal commands
        if( pending_op_ == 0 )
        {
            switch( c )
            {
            case 'i':
                mode_       = Mode::Insert;
                status_msg_ = "-- INSERT --";
                break;
            case 'a':
                if( !lines_[cursor_.row].empty() )
                    cursor_.col++;
                mode_       = Mode::Insert;
                status_msg_ = "-- INSERT --";
                break;
            case 'x':
                apply_operator_range( 'd', cursor_, { cursor_.row, cursor_.col + effective_count() }, false );
                break;
            case ':':
                mode_ = Mode::Command;
                cmd_buffer_.clear();
                break;
            }
        }
        reset_grammar();
    }
    void handle_insert( KeyEvent k )
    {
        std::string &line = lines_[cursor_.row];
        if( k.code == KeyCode::Escape )
        {
            mode_       = Mode::Normal;
            status_msg_ = "-- NORMAL --";
            if( cursor_.col > 0 )
                cursor_.col--;
            clamp_cursor();
        }
        else if( k.code == KeyCode::Enter )
        {
            std::string tail = line.substr( cursor_.col );
            line.erase( cursor_.col );
            lines_.insert( lines_.begin() + cursor_.row + 1, tail );
            cursor_ = { cursor_.row + 1, 0 };
        }
        else if( k.code == KeyCode::Backspace )
        {
            if( cursor_.col > 0 )
            {
                line.erase( cursor_.col - 1, 1 );
                cursor_.col--;
            }
            else if( cursor_.row > 0 )
            {
                int prev_len = (int)lines_[cursor_.row - 1].size();
                lines_[cursor_.row - 1] += line;
                lines_.erase( lines_.begin() + cursor_.row );
                cursor_ = { cursor_.row - 1, prev_len };
            }
        }
        else if( k.code == KeyCode::Char )
        {
            line.insert( cursor_.col, 1, k.ch );
            cursor_.col++;
        }
    }
    void handle_command( KeyEvent k )
    {
        if( k.code == KeyCode::Escape )
        {
            mode_       = Mode::Normal;
            status_msg_ = "-- NORMAL --";
        }
        else if( k.code == KeyCode::Backspace )
        {
            if( !cmd_buffer_.empty() )
                cmd_buffer_.pop_back();
            else
            {
                mode_       = Mode::Normal;
                status_msg_ = "-- NORMAL --";
            }
        }
        else if( k.code == KeyCode::Enter )
        {
            if( cmd_buffer_ == "q" || cmd_buffer_ == "q!" )
                running_ = false;
            else
                status_msg_ = "Unknown command: :" + cmd_buffer_;
            mode_ = Mode::Normal;
        }
        else if( k.code == KeyCode::Char )
        {
            cmd_buffer_.push_back( k.ch );
        }
    }

  public:
    void process_key( KeyEvent k )
    {
        switch( mode_ )
        {
        case Mode::Normal:
            handle_normal( k );
            break;
        case Mode::Insert:
            handle_insert( k );
            break;
        case Mode::Command:
            handle_command( k );
            break;
        }
    }
    Mode mode() const
    {
        return mode_;
    }
    bool is_running() const
    {
        return running_;
    }
    void render() const
    {
        std::cout << "\x1b[2J\x1b[H"; // Clear screen and home cursor
        for( size_t i = 0; i < lines_.size(); ++i )
        {
            std::cout << ( i + 1 ) << " | " << lines_[i] << "\r\n";
        }
        std::cout << "\r\n";
        if( mode_ == Mode::Command )
        {
            std::cout << ":" << cmd_buffer_;
        }
        else
        {
            std::cout << status_msg_ << "  [row:" << cursor_.row + 1 << " col:" << cursor_.col + 1 << "]";
        }
        // Position terminal cursor (offset by "N | " = 4 cols)
        if( mode_ != Mode::Command )
        {
            std::cout << "\x1b[" << ( cursor_.row + 1 ) << ";" << ( cursor_.col + 5 ) << "H";
        }
        std::cout.flush();
    }
};

int main()
{
    TerminalRawMode raw_guard;
    InputMapper     mapper;
    VimEditor       editor;

    // Example inoremap: typing "jk" in Insert mode triggers Escape
    mapper.add_mapping( Mode::Insert, "jk", { { KeyCode::Escape, 0 } } );
    while( editor.is_running() )
    {
        editor.render();
        KeyEvent key = mapper.next_key( editor.mode() );
        editor.process_key( key );
    }

    std::cout << "\x1b[2J\x1b[H";
    return 0;
}
