#include "test_layout.h"
#include "elements.h"
#include "render_skia.h"

#include <clay.h>
#include <clay_api.h>
#include <format>

auto tokyo_bg       = Clay_Color{ 0x1a, 0x1b, 0x26, 0xFF }; // #1a1b26 -- night bg
auto tokyo_bg_storm = Clay_Color{ 0x24, 0x28, 0x3b, 0xFF }; // #24283b -- storm bg
auto tokyo_fg       = Clay_Color{ 0xc0, 0xca, 0xf5, 0xFF }; // #c0caf5 -- varaibles
auto tokyo_fg_dark  = Clay_Color{ 0xa9, 0xb1, 0xd6, 0xFF }; // #a9b1d6
auto tokyo_comment  = Clay_Color{ 0x56, 0x5f, 0x89, 0xFF }; // #565f89
auto tokyo_blue     = Clay_Color{ 0x7a, 0xa2, 0xf7, 0xFF }; // #7aa2f7
auto tokyo_cyan     = Clay_Color{ 0x7d, 0xcf, 0xff, 0xFF }; // #7dcfff
auto tokyo_green    = Clay_Color{ 0x9e, 0xce, 0x6a, 0xFF }; // #9ece6a
auto tokyo_magenta  = Clay_Color{ 0xbb, 0x9a, 0xf7, 0xFF }; // #bb9af7
auto tokyo_purple   = Clay_Color{ 0x9d, 0x7c, 0xd8, 0xFF }; // #9d7cd8
auto tokyo_orange   = Clay_Color{ 0xff, 0x9e, 0x64, 0xFF }; // #ff9e64
auto tokyo_yellow   = Clay_Color{ 0xe0, 0xaf, 0x68, 0xFF }; // #e0af68
auto tokyo_red      = Clay_Color{ 0xf7, 0x76, 0x8e, 0xFF }; // #f7768e
auto tokyo_teal     = Clay_Color{ 0x1a, 0xbc, 0x9c, 0xFF }; // #1abc9c
auto tokyo_terminal = Clay_Color{ 0x41, 0x48, 0x68, 0xFF }; // #414868

auto TRANSPARENT                = Clay_Color{ 0x00, 0x00, 0x00, 0x00 };
auto BACKGROUND_HEADER          = Clay_Color{ 0x24, 0x28, 0x3b, 0xFF };
auto BACKGROUND_INFO_BAR        = Clay_Color{ 0x21, 0x28, 0x48, 0xFF };
auto BACKGROUND_SIDEBAR         = Clay_Color{ 0x3f, 0x3b, 0x56, 0xFF };
auto BACKGROUND_CONTENT         = Clay_Color{ 0x1a, 0x1b, 0x26, 0xFF };
auto FOREGROUND                 = Clay_Color{ 0xc0, 0xca, 0xf5, 0xFF };
auto FOREGROUND_DATE            = Clay_Color{ 0xa9, 0xb1, 0xd6, 0xFE };
auto FOREGROUND_TIME            = Clay_Color{ 0x9d, 0x7c, 0xd8, 0xFF };
auto FOREGROUND_LABEL           = Clay_Color{ 0x66, 0x6f, 0x99, 0xFF };
auto FOREGROUND_UNIT            = Clay_Color{ 0xa9, 0xb1, 0xd6, 0xFF };
auto FOREGROUND_SCAN_NUM        = Clay_Color{ 0x1a, 0xbc, 0x9c, 0xFF };
auto FOREGROUND_TRACKER_LABEL   = Clay_Color{ 0x9d, 0x7c, 0xd8, 0xFF };
auto FOREGROUND_TRACKER_VERSION = Clay_Color{ 0xf7, 0x76, 0x8e, 0xFF };

bool          is_transmitting   = false;
const int32_t default_font_size = 15;

void NumberWithUnit( Clay_String number, Clay_String unit, int32_t spacing = 2 )
{
    Clay::OpenElement();
    Clay_LayoutConfig _layout{};
    _layout.sizing          = { .width = CLAY_SIZING_FIT( 0 ), .height = CLAY_SIZING_GROW( 0 ) };
    _layout.padding         = CLAY_PADDING_ALL( 1 );
    _layout.childGap        = spacing;
    _layout.layoutDirection = CLAY_LEFT_TO_RIGHT;
    _layout.childAlignment  = { .x = CLAY_ALIGN_X_LEFT, .y = CLAY_ALIGN_Y_CENTER };
    Clay::ConfigureOpenElement( { .layout = _layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
    Clay::OpenTextElement( number, { .textColor = FOREGROUND, .fontId = 0, .fontSize = default_font_size } );
    Clay::OpenTextElement( unit, { .textColor = FOREGROUND_UNIT, .fontId = 0, .fontSize = default_font_size } );
    Clay::CloseElement();
}

void RenderHeaderSection()
{
    Clay::OpenElement();
    {
        auto _layout   = Clay::VerticalLayout();
        _layout.sizing = { .width = CLAY_SIZING_FIXED( 100 ), .height = CLAY_SIZING_GROW( 0 ) };
        Clay::ConfigureOpenElement( { .layout = _layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
        Clay::OpenTextElement( CLAY_STRING( "XTRACKER" ),
                               { .textColor = FOREGROUND_LABEL, .fontId = 0, .fontSize = default_font_size } );
        int major    = 12;
        int minor    = 0;
        int revision = 0;
        Clay::Text( FOREGROUND, default_font_size, "V{}.{}.{}", major, minor, revision );
    }
    Clay::CloseElement();

    Clay::Fill();

    Clay::OpenElement();
    {
        auto _layout           = Clay::VerticalLayout();
        _layout.sizing         = { .width = CLAY_SIZING_FIT( 0 ), .height = CLAY_SIZING_GROW( 0 ) };
        _layout.padding        = CLAY_PADDING_ALL( 10 );
        _layout.childGap       = 8;
        _layout.childAlignment = { .x = CLAY_ALIGN_X_CENTER, .y = CLAY_ALIGN_Y_CENTER };
        Clay::ConfigureOpenElement( { .layout = _layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
        Clay::OpenTextElement( CLAY_STRING( "R10SS-3DS (Simulator)" ),
                               { .textColor = FOREGROUND_LABEL, .fontId = 0, .fontSize = default_font_size } );
        Clay::Text( FOREGROUND, default_font_size, "{}", "192.168.1.199" );
    }
    Clay::CloseElement();

    Clay::Fill();

    Clay::OpenElement();
    {
        Clay_LayoutConfig xmit_button_layout{};
        xmit_button_layout.sizing         = { .width = CLAY_SIZING_FIXED( 100 ), .height = CLAY_SIZING_GROW( 0 ) };
        xmit_button_layout.padding        = CLAY_PADDING_ALL( 10 );
        xmit_button_layout.childAlignment = { .x = CLAY_ALIGN_X_CENTER, .y = CLAY_ALIGN_Y_CENTER };
        Clay_ElementDeclaration xmit_button_decl{};
        xmit_button_decl.layout    = xmit_button_layout;
        xmit_button_decl.clickable = true;
        if( is_transmitting )
            xmit_button_decl.backgroundColor = tokyo_red;
        else
            xmit_button_decl.backgroundColor = tokyo_green;
        Clay::ConfigureOpenElement( xmit_button_decl );
        if( Clay_Clicked() )
        {
            is_transmitting = !is_transmitting;
        }
        Clay_TextElementConfig xmit_button_text{};
        xmit_button_text.fontId   = 0;
        xmit_button_text.fontSize = default_font_size;
        if( is_transmitting )
            xmit_button_text.textColor = tokyo_fg;
        else
            xmit_button_text.textColor = tokyo_bg;
        auto const text_stby = CLAY_STRING( "XMIT" );
        auto const text_xmit = CLAY_STRING( "STBY" );
        if( is_transmitting )
            Clay::OpenTextElement( text_xmit, xmit_button_text );
        else
            Clay::OpenTextElement( text_stby, xmit_button_text );
    }
    Clay::CloseElement();
}

void RenderInfoSection()
{
    Clay::OpenElement();
    {
        auto _layout     = Clay::HorizontalLayout();
        _layout.childGap = 5;
        Clay::ConfigureOpenElement( { .layout = _layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
        Clay::OpenTextElement( CLAY_STRING( "TRACKER:" ),
                               { .textColor = FOREGROUND_TRACKER_LABEL, .fontId = 0, .fontSize = default_font_size } );
        Clay::OpenTextElement( CLAY_STRING( "V1" ),
                               { .textColor = FOREGROUND_TRACKER_VERSION, .fontId = 0, .fontSize = default_font_size } );
    }
    Clay::CloseElement();

    Clay::OpenElement();
    {
        auto _layout     = Clay::HorizontalLayout();
        _layout.childGap = 5;
        Clay::ConfigureOpenElement( { .layout = _layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
        Clay::OpenTextElement( CLAY_STRING( "SCAN" ), { .textColor = FOREGROUND, .fontId = 0, .fontSize = default_font_size } );
        Clay::OpenTextElement( CLAY_STRING( "[" ), { .textColor = FOREGROUND, .fontId = 0, .fontSize = default_font_size } );
        Clay::OpenTextElement( CLAY_STRING( "000000" ),
                               { .textColor = FOREGROUND_SCAN_NUM, .fontId = 0, .fontSize = default_font_size } );
        Clay::OpenTextElement( CLAY_STRING( "]" ), { .textColor = FOREGROUND, .fontId = 0, .fontSize = default_font_size } );
    }
    Clay::CloseElement();

    Clay::OpenElement();
    {
        auto _layout     = Clay::HorizontalLayout();
        _layout.childGap = 5;
        Clay::ConfigureOpenElement( { .layout = _layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
        Clay::OpenTextElement( CLAY_STRING( "SCAN INTERVAL:" ),
                               { .textColor = FOREGROUND_LABEL, .fontId = 0, .fontSize = default_font_size } );
        NumberWithUnit( CLAY_STRING( "500" ), CLAY_STRING( "ms" ), 5 );
    }
    Clay::CloseElement();

    Clay::OpenElement();
    {
        auto _layout     = Clay::HorizontalLayout();
        _layout.childGap = 5;
        Clay::ConfigureOpenElement( { .layout = _layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
        Clay::OpenTextElement( CLAY_STRING( "LAT:" ), { .textColor = FOREGROUND_LABEL, .fontId = 0, .fontSize = default_font_size } );
        NumberWithUnit( CLAY_STRING( "00.000" ), CLAY_STRING( "\xC2\xB0" ) );
    }
    Clay::CloseElement();
    Clay::OpenElement();
    {
        auto _layout     = Clay::HorizontalLayout();
        _layout.childGap = 5;
        Clay::ConfigureOpenElement( { .layout = _layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
        Clay::OpenTextElement( CLAY_STRING( "LON:" ), { .textColor = FOREGROUND_LABEL, .fontId = 0, .fontSize = default_font_size } );
        NumberWithUnit( CLAY_STRING( "00.000" ), CLAY_STRING( "\xC2\xB0" ) );
    }
    Clay::CloseElement();

    Clay::OpenElement();
    {
        auto _layout     = Clay::HorizontalLayout();
        _layout.childGap = 10;
        Clay::ConfigureOpenElement( { .layout = _layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
        Clay::OpenTextElement( CLAY_STRING( "SPEED:" ),
                               { .textColor = FOREGROUND_LABEL, .fontId = 0, .fontSize = default_font_size } );
        NumberWithUnit( CLAY_STRING( "0.000" ), CLAY_STRING( "m/s" ), 5 );
    }
    Clay::CloseElement();

    Clay::OpenElement();
    {
        auto _layout     = Clay::HorizontalLayout();
        _layout.childGap = 10;
        Clay::ConfigureOpenElement( { .layout = _layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
        Clay::OpenTextElement( CLAY_STRING( "HEADING:" ),
                               { .textColor = FOREGROUND_LABEL, .fontId = 0, .fontSize = default_font_size } );
        NumberWithUnit( CLAY_STRING( "00.000" ), CLAY_STRING( "\xC2\xB0" ) );
    }
    Clay::CloseElement();

    Clay::OpenElement();
    {
        auto _layout     = Clay::HorizontalLayout();
        _layout.childGap = 10;
        Clay::ConfigureOpenElement( { .layout = _layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
        Clay::OpenTextElement( CLAY_STRING( "PITCH:" ),
                               { .textColor = FOREGROUND_LABEL, .fontId = 0, .fontSize = default_font_size } );
        NumberWithUnit( CLAY_STRING( "00.000" ), CLAY_STRING( "\xC2\xB0" ) );
    }
    Clay::CloseElement();

    Clay::OpenElement();
    {
        auto _layout     = Clay::HorizontalLayout();
        _layout.childGap = 10;
        Clay::ConfigureOpenElement( { .layout = _layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
        Clay::OpenTextElement( CLAY_STRING( "ROLL:" ), { .textColor = FOREGROUND_LABEL, .fontId = 0, .fontSize = default_font_size } );
        NumberWithUnit( CLAY_STRING( "00.000" ), CLAY_STRING( "\xC2\xB0" ) );
    }
    Clay::CloseElement();

    Clay::OpenElement();
    {
        auto _layout     = Clay::HorizontalLayout();
        _layout.childGap = 2;
        Clay::ConfigureOpenElement( { .layout = _layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
        Clay::OpenTextElement( CLAY_STRING( "RANGE:" ),
                               { .textColor = FOREGROUND_LABEL, .fontId = 0, .fontSize = default_font_size } );
        NumberWithUnit( CLAY_STRING( "5000.000" ), CLAY_STRING( "m" ), 5 );
    }
    Clay::CloseElement();

    Clay::Fill();

    Clay::OpenElement();
    {
        auto _layout     = Clay::HorizontalLayout();
        _layout.childGap = 2;
        Clay::ConfigureOpenElement( { .layout = _layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
        Clay::OpenTextElement( CLAY_STRING( "00-00-0000" ),
                               { .textColor = FOREGROUND_DATE, .fontId = 0, .fontSize = default_font_size } );
        Clay::OpenTextElement( CLAY_STRING( "T" ), { .textColor = FOREGROUND_LABEL, .fontId = 0, .fontSize = default_font_size } );
        Clay::OpenTextElement( CLAY_STRING( "00:00:00.000" ),
                               { .textColor = FOREGROUND_TIME, .fontId = 0, .fontSize = default_font_size } );
    }
    Clay::CloseElement();
}

void RenderFooterSection()
{
    Clay::OpenElement();
    {
        auto _layout     = Clay::HorizontalLayout();
        _layout.childGap = 5;
        Clay::ConfigureOpenElement( { .layout = _layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
        Clay::OpenTextElement( CLAY_STRING( "STAP:" ), { .textColor = FOREGROUND_LABEL, .fontId = 0, .fontSize = default_font_size } );
        Clay::OpenTextElement( CLAY_STRING( "ON" ), { .textColor = FOREGROUND, .fontId = 0, .fontSize = default_font_size } );
    }
    Clay::CloseElement();
    Clay::OpenElement();
    {
        auto _layout     = Clay::HorizontalLayout();
        _layout.childGap = 5;
        Clay::ConfigureOpenElement( { .layout = _layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
        Clay::OpenTextElement( CLAY_STRING( "CFAR:" ), { .textColor = FOREGROUND_LABEL, .fontId = 0, .fontSize = default_font_size } );
        Clay::OpenTextElement( CLAY_STRING( "0" ), { .textColor = FOREGROUND, .fontId = 0, .fontSize = default_font_size } );
    }
    Clay::CloseElement();
    Clay::OpenElement();
    {
        auto _layout     = Clay::HorizontalLayout();
        _layout.childGap = 5;
        Clay::ConfigureOpenElement( { .layout = _layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
        Clay::OpenTextElement( CLAY_STRING( "DETECTION THRESHOLD:" ),
                               { .textColor = FOREGROUND_LABEL, .fontId = 0, .fontSize = default_font_size } );
        NumberWithUnit( CLAY_STRING( "0.000" ), CLAY_STRING( "dB" ), 5 );
    }
    Clay::CloseElement();
    Clay::OpenElement();
    {
        auto _layout     = Clay::HorizontalLayout();
        _layout.childGap = 5;
        Clay::ConfigureOpenElement( { .layout = _layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
        Clay::OpenTextElement( CLAY_STRING( "CELL SIZE:" ),
                               { .textColor = FOREGROUND_LABEL, .fontId = 0, .fontSize = default_font_size } );
        NumberWithUnit( CLAY_STRING( "0.000" ), CLAY_STRING( "m" ), 5 );
    }
    Clay::CloseElement();
    Clay::Fill();
    Clay::OpenElement();
    {
        auto _layout     = Clay::HorizontalLayout();
        _layout.childGap = 5;
        Clay::ConfigureOpenElement( { .layout = _layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
        Clay::OpenTextElement( CLAY_STRING( "INPUT VOLTAGE:" ),
                               { .textColor = FOREGROUND_LABEL, .fontId = 0, .fontSize = default_font_size } );
        NumberWithUnit( CLAY_STRING( "0.0" ), CLAY_STRING( "V" ), 5 );
    }
    Clay::CloseElement();

    Clay::OpenElement();
    {
        auto _layout     = Clay::HorizontalLayout();
        _layout.childGap = 5;
        Clay::ConfigureOpenElement( { .layout = _layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
        Clay::OpenTextElement( CLAY_STRING( "INPUT CURRENT:" ),
                               { .textColor = FOREGROUND_LABEL, .fontId = 0, .fontSize = default_font_size } );
        NumberWithUnit( CLAY_STRING( "0.0" ), CLAY_STRING( "A" ), 5 );
    }
    Clay::CloseElement();

    Clay::OpenElement();
    {
        auto _layout     = Clay::HorizontalLayout();
        _layout.childGap = 5;
        Clay::ConfigureOpenElement( { .layout = _layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
        Clay::OpenTextElement( CLAY_STRING( "CPU TEMPERATURE:" ),
                               { .textColor = FOREGROUND_LABEL, .fontId = 0, .fontSize = default_font_size } );
        NumberWithUnit( CLAY_STRING( "00.000" ), CLAY_STRING( "\xC2\xB0\x43" ) );
    }
    Clay::CloseElement();

    Clay::OpenElement();
    {
        auto _layout     = Clay::HorizontalLayout();
        _layout.childGap = 5;
        Clay::ConfigureOpenElement( { .layout = _layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
        Clay::OpenTextElement( CLAY_STRING( "RF TEMPERATURE:" ),
                               { .textColor = FOREGROUND_LABEL, .fontId = 0, .fontSize = default_font_size } );
        NumberWithUnit( CLAY_STRING( "00.000" ), CLAY_STRING( "\xC2\xB0\x43" ) );
    }
    Clay::CloseElement();
}

// void Box( Clay_Color backgroundColor, Clay_Color borderColor, float radius, float thickness )
// {
//     auto _layout     = Clay_LayoutConfig{};
//     _layout.sizing   = { CLAY_SIZING_FIXED( 250 ), CLAY_SIZING_FIXED( 150 ) };
//     _layout.padding  = { 5, 5, 5, 5 };
//     _layout.childGap = 0;
//     Clay_ElementDeclaration _element{};
//     _element.layout          = _layout;
//     _element.backgroundColor = backgroundColor;
//     _element.cornerRadius    = Clay_CornerRadius{ radius, radius, radius, radius };
//     _element.border          = Clay_BorderElementConfig{};
//     _element.border.color    = borderColor;
//     uint16_t th              = static_cast<uint16_t>( thickness );
//     _element.border.width    = Clay_BorderWidth{ th, th, th, th };
//     Clay::ConfigureOpenElement( _element );
// }

struct WidgetRenderingData
{
    uint32_t type;
};

Clay_TransitionData EnterExitSlideUp( Clay_TransitionData initialState, Clay_TransitionProperty properties )
{
    std::cout << "setup transition" << std::endl;
    Clay_TransitionData targetState = initialState;
    if( properties & CLAY_TRANSITION_PROPERTY_Y )
    {
        targetState.boundingBox.y += 20;
    }
    if( properties & CLAY_TRANSITION_PROPERTY_OVERLAY_COLOR )
    {
        targetState.overlayColor = (Clay_Color){ 255, 255, 255, 255 };
    }
    return targetState;
}

void RenderMainContents()
{
    Clay::OpenElementWithId( Clay__HashString( CLAY_STRING( "row_0" ), 0 ) );
    {
        auto _layout     = Clay::HorizontalLayout();
        _layout.padding  = CLAY_PADDING_ALL( 25 );
        _layout.childGap = 5;
        Clay::ConfigureOpenElement( { .layout = _layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );

        int w = 200;

        Clay::OpenElement();
        {
            auto backgroundColor = Clay_Color{ 0x00, 0x00, 0x00, 0x11 };
            auto borderColor     = Clay_Color{ 0x44, 0x44, 0x44, 0xFF };
            Clay::Box( backgroundColor, borderColor, 10, 2 );
        }
        Clay::CloseElement();

        Clay::OpenElement();
        {
            auto backgroundColor = Clay_Color{ 0xf7, 0x76, 0x8e, 0x11 };
            auto borderColor     = Clay_Color{ 0xf7, 0x76, 0x8e, 0xFF };
            Clay::Box( backgroundColor, borderColor, 10, 2 );
        }
        Clay::CloseElement();

        Clay::OpenElement();
        {
            auto backgroundColor = Clay_Color{ 0x9e, 0xce, 0x6a, 0x11 };
            auto borderColor     = Clay_Color{ 0x9e, 0xce, 0x6a, 0xFF };
            Clay::Box( backgroundColor, borderColor, 10, 2 );
        }
        Clay::CloseElement();

        Clay::OpenElement();
        {
            auto backgroundColor = Clay_Color{ 0xff, 0x9e, 0x64, 0x11 };
            auto borderColor     = Clay_Color{ 0xff, 0x9e, 0x64, 0xFF };
            Clay::Box( backgroundColor, borderColor, 10, 2 );
        }
        Clay::CloseElement();

        Clay::OpenElement();
        {
            auto backgroundColor = Clay_Color{ 0xe0, 0xaf, 0x68, 0x11 };
            auto borderColor     = Clay_Color{ 0xe0, 0xaf, 0x68, 0xFF };
            Clay::Box( backgroundColor, borderColor, 10, 2 );
        }
        Clay::CloseElement();

        Clay::OpenElement();
        {
            auto backgroundColor = Clay_Color{ 0xbb, 0x9a, 0xf7, 0x11 };
            auto borderColor     = Clay_Color{ 0xbb, 0x9a, 0xf7, 0xFF };
            Clay::Box( backgroundColor, borderColor, 10, 2 );
        }
        Clay::CloseElement();
    }
    Clay::CloseElement();

    Clay::OpenElementWithId( Clay__HashString( CLAY_STRING( "ContentArea" ), 0 ) );
    {
        Clay_LayoutConfig _layout{};
        _layout.sizing          = { .width = CLAY_SIZING_GROW( 0 ), .height = CLAY_SIZING_GROW( 0 ) };
        _layout.childGap        = 10;
        _layout.padding         = { 5, 5, 5, 5 };
        _layout.layoutDirection = CLAY_LEFT_TO_RIGHT;
        _layout.childAlignment  = { .x = CLAY_ALIGN_X_LEFT, .y = CLAY_ALIGN_Y_CENTER };

        Clay_ElementDeclaration _element{};
        _element.layout          = _layout;
        _element.backgroundColor = TRANSPARENT;
        Clay::ConfigureOpenElement( _element );

        // Example table
        Clay::OpenElement();
        {
            auto backgroundColor    = Clay_Color{ 0x00, 0x00, 0x00, 0x22 };
            auto borderColor        = Clay_Color{ 0x44, 0x44, 0x44, 0xFF };
            auto _layout            = Clay_LayoutConfig{};
            _layout.sizing          = { CLAY_SIZING_FIXED( 550 ), CLAY_SIZING_GROW( 0 ) };
            _layout.padding         = { 2, 2, 2, 2 };
            _layout.childGap        = 5;
            _layout.layoutDirection = CLAY_TOP_TO_BOTTOM;
            Clay_ElementDeclaration _element{};
            _element.layout           = _layout;
            _element.backgroundColor  = backgroundColor;
            _element.cornerRadius     = Clay_CornerRadius{ 0, 0, 0, 0 };
            _element.border           = Clay_BorderElementConfig{};
            _element.border.color     = borderColor;
            _element.border.width     = Clay_BorderWidth{ 1, 1, 1, 1 };
            _element.clip.vertical    = true;
            _element.clip.childOffset = Clay_GetScrollOffset();
            Clay::ConfigureOpenElement( _element );
            for( int i = 0; i < 100; i++ )
            {
                Clay::Text( FOREGROUND, default_font_size, "{}", i );
            }
        }
        Clay::CloseElement();

        // Example text
        Clay::OpenElement();
        {
            auto backgroundColor = Clay_Color{ 0x00, 0x00, 0x00, 0x22 };
            auto borderColor     = Clay_Color{ 0x44, 0x44, 0x44, 0xFF };

            // clang-format off
            auto text = CLAY_STRING("The Secret Life of Squirrels: Nature's Clever Acrobats\nSquirrels are often overlooked creatures, dismissed as mere park inhabitants or backyard nuisances. Yet, beneath their fluffy tails and twitching noses lies an intricate world of cunning, agility, and survival tactics that are nothing short of fascinating. As one of the most common mammals in North America, squirrels have adapted to a wide range of environments from bustling urban centers to tranquil forests and have developed a variety of unique behaviors that continue to intrigue scientists and nature enthusiasts alike.\n""\n""Master Tree Climbers\n""At the heart of a squirrel's skill set is its impressive ability to navigate trees with ease. Whether they're darting from branch to branch or leaping across wide gaps, squirrels possess an innate talent for acrobatics. Their powerful hind legs, which are longer than their front legs, give them remarkable jumping power. With a tail that acts as a counterbalance, squirrels can leap distances of up to ten times the length of their body, making them some of the best aerial acrobats in the animal kingdom.\n""But it's not just their agility that makes them exceptional climbers. Squirrels' sharp, curved claws allow them to grip tree bark with precision, while the soft pads on their feet provide traction on slippery surfaces. Their ability to run at high speeds and scale vertical trunks with ease is a testament to the evolutionary adaptations that have made them so successful in their arboreal habitats.\n""\n""Food Hoarders Extraordinaire\n""Squirrels are often seen frantically gathering nuts, seeds, and even fungi in preparation for winter. While this behavior may seem like instinctual hoarding, it is actually a survival strategy that has been honed over millions of years. Known as \"scatter hoarding,\" squirrels store their food in a variety of hidden locations, often burying it deep in the soil or stashing it in hollowed-out tree trunks.\n""Interestingly, squirrels have an incredible memory for the locations of their caches. Research has shown that they can remember thousands of hiding spots, often returning to them months later when food is scarce. However, they don't always recover every stash some forgotten caches eventually sprout into new trees, contributing to forest regeneration. This unintentional role as forest gardeners highlights the ecological importance of squirrels in their ecosystems.\n""\n""The Great Squirrel Debate: Urban vs. Wild\n""While squirrels are most commonly associated with rural or wooded areas, their adaptability has allowed them to thrive in urban environments as well. In cities, squirrels have become adept at finding food sources in places like parks, streets, and even garbage cans. However, their urban counterparts face unique challenges, including traffic, predators, and the lack of natural shelters. Despite these obstacles, squirrels in urban areas are often observed using human infrastructure such as buildings, bridges, and power lines as highways for their acrobatic escapades.\n""There is, however, a growing concern regarding the impact of urban life on squirrel populations. Pollution, deforestation, and the loss of natural habitats are making it more difficult for squirrels to find adequate food and shelter. As a result, conservationists are focusing on creating squirrel-friendly spaces within cities, with the goal of ensuring these resourceful creatures continue to thrive in both rural and urban landscapes.\n""\n""A Symbol of Resilience\n""In many cultures, squirrels are symbols of resourcefulness, adaptability, and preparation. Their ability to thrive in a variety of environments while navigating challenges with agility and grace serves as a reminder of the resilience inherent in nature. Whether you encounter them in a quiet forest, a city park, or your own backyard, squirrels are creatures that never fail to amaze with their endless energy and ingenuity.\n""In the end, squirrels may be small, but they are mighty in their ability to survive and thrive in a world that is constantly changing. So next time you spot one hopping across a branch or darting across your lawn, take a moment to appreciate the remarkable acrobat at work a true marvel of the natural world.\n");
            // clang-format on

            auto _layout            = Clay_LayoutConfig{};
            _layout.sizing          = { CLAY_SIZING_FIXED( 650 ), CLAY_SIZING_GROW( 0 ) };
            _layout.padding         = { 5, 5, 5, 5 };
            _layout.childGap        = 5;
            _layout.layoutDirection = CLAY_TOP_TO_BOTTOM;
            Clay_ElementDeclaration _element{};
            _element.layout           = _layout;
            _element.backgroundColor  = backgroundColor;
            _element.cornerRadius     = Clay_CornerRadius{ 0, 0, 0, 0 };
            _element.clip.vertical    = true;
            _element.clip.childOffset = Clay_GetScrollOffset();
            _element.border           = Clay_BorderElementConfig{};
            _element.border.color     = borderColor;
            _element.border.width     = Clay_BorderWidth{ 1, 1, 1, 1 };
            Clay::ConfigureOpenElement( _element );

            Clay::OpenTextElement( text, { .textColor = FOREGROUND, .fontId = 0, .fontSize = default_font_size } );
        }
        Clay::CloseElement();

        // Example Basic Widgets
        Clay::OpenElement();
        {
            auto backgroundColor    = Clay_Color{ 0x00, 0x00, 0x00, 0x22 };
            auto borderColor        = Clay_Color{ 0x44, 0x44, 0x44, 0xFF };
            auto _layout            = Clay_LayoutConfig{};
            _layout.sizing          = { CLAY_SIZING_FIXED( 550 ), CLAY_SIZING_GROW( 0 ) };
            _layout.padding         = { 10, 10, 10, 10 };
            _layout.childGap        = 15;
            _layout.layoutDirection = CLAY_TOP_TO_BOTTOM;
            Clay_ElementDeclaration _element{};
            _element.layout           = _layout;
            _element.backgroundColor  = backgroundColor;
            _element.cornerRadius     = Clay_CornerRadius{ 0, 0, 0, 0 };
            _element.border           = Clay_BorderElementConfig{};
            _element.border.color     = borderColor;
            _element.border.width     = Clay_BorderWidth{ 1, 1, 1, 1 };
            _element.clip.vertical    = true;
            _element.clip.childOffset = Clay_GetScrollOffset();
            Clay::ConfigureOpenElement( _element );

            // Progress bar
            Clay::OpenElement();
            {
                auto _layout           = Clay::HorizontalLayout();
                _layout.sizing         = { .width = CLAY_SIZING_GROW( 0 ), .height = CLAY_SIZING_FIXED( 10 ) };
                _layout.padding        = CLAY_PADDING_ALL( 0 );
                _layout.childGap       = 0;
                _layout.childAlignment = { .x = CLAY_ALIGN_X_CENTER, .y = CLAY_ALIGN_Y_CENTER };
                Clay::ConfigureOpenElement( { .layout = _layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );

                auto borderThickness = 2;
                auto backgroundColor = Clay_Color{ 0x00, 0x00, 0x00, 0x00 };
                auto borderColor     = Clay_Color{ 0xa9, 0xb1, 0xd6, 0xFF };
                auto fillColor       = Clay_Color{ 0x9d, 0x7c, 0xd8, 0xFF };

                float minValue = 0.0f;
                float maxValue = 100.0f;
                float value    = 100.0f;
                value          = std::clamp( value, minValue, maxValue );
                if( value == minValue )
                {
                    Clay::OpenElement();
                    {
                        auto _layout     = Clay_LayoutConfig{};
                        _layout.sizing   = { CLAY_SIZING_GROW( 0 ), CLAY_SIZING_GROW( 0 ) };
                        _layout.padding  = { 0, 0, 0, 0 };
                        _layout.childGap = 0;
                        Clay_ElementDeclaration _element{};
                        _element.layout          = _layout;
                        _element.backgroundColor = backgroundColor;
                        _element.cornerRadius    = Clay_CornerRadius{ 5, 5, 5, 5 };
                        _element.border          = Clay_BorderElementConfig{};
                        _element.border.color    = borderColor;
                        uint16_t th              = static_cast<uint16_t>( borderThickness );
                        _element.border.width    = Clay_BorderWidth{ th, th, th, th };
                        Clay::ConfigureOpenElement( _element );
                    }
                    Clay::CloseElement();
                }
                else if( value == maxValue )
                {
                    Clay::OpenElement();
                    {
                        auto _layout     = Clay_LayoutConfig{};
                        _layout.sizing   = { CLAY_SIZING_GROW( 0 ), CLAY_SIZING_GROW( 0 ) };
                        _layout.padding  = { 0, 0, 0, 0 };
                        _layout.childGap = 0;
                        Clay_ElementDeclaration _element{};
                        _element.layout          = _layout;
                        _element.backgroundColor = fillColor;
                        _element.cornerRadius    = Clay_CornerRadius{ 5, 5, 5, 5 };
                        _element.border          = Clay_BorderElementConfig{};
                        _element.border.color    = borderColor;
                        uint16_t th              = static_cast<uint16_t>( borderThickness );
                        _element.border.width    = Clay_BorderWidth{ th, th, th, th };
                        Clay::ConfigureOpenElement( _element );
                    }
                    Clay::CloseElement();
                }
                else
                {
                    Clay::OpenElement();
                    {
                        auto _layout       = Clay_LayoutConfig{};
                        auto width         = Clay_SizingAxis{};
                        width.type         = CLAY__SIZING_TYPE_PERCENT;
                        width.size.percent = static_cast<float>( value - minValue ) / static_cast<float>( maxValue - minValue );
                        _layout.sizing     = { width, CLAY_SIZING_GROW( 0 ) };
                        _layout.padding    = { 0, 0, 0, 0 };
                        _layout.childGap   = 0;
                        Clay_ElementDeclaration _element{};
                        _element.layout          = _layout;
                        _element.backgroundColor = fillColor;
                        _element.cornerRadius    = Clay_CornerRadius{ 5, 0, 5, 0 };
                        _element.border          = Clay_BorderElementConfig{};
                        _element.border.color    = borderColor;
                        uint16_t th              = static_cast<uint16_t>( borderThickness );
                        _element.border.width    = Clay_BorderWidth{ th, 0, th, th };
                        Clay::ConfigureOpenElement( _element );
                    }
                    Clay::CloseElement();
                    Clay::OpenElement();
                    {
                        auto _layout     = Clay_LayoutConfig{};
                        _layout.sizing   = { CLAY_SIZING_GROW( 0 ), CLAY_SIZING_GROW( 0 ) };
                        _layout.padding  = { 0, 0, 0, 0 };
                        _layout.childGap = 0;
                        Clay_ElementDeclaration _element{};
                        _element.layout          = _layout;
                        _element.backgroundColor = backgroundColor;
                        _element.cornerRadius    = Clay_CornerRadius{ 0, 5, 0, 5 };
                        _element.border          = Clay_BorderElementConfig{};
                        _element.border.color    = borderColor;
                        uint16_t th              = static_cast<uint16_t>( borderThickness );
                        _element.border.width    = Clay_BorderWidth{ 0, th, th, th };
                        Clay::ConfigureOpenElement( _element );
                    }
                    Clay::CloseElement();
                }
            }
            Clay::CloseElement();

            // Simple button
            Clay::OpenElement();
            {
                auto _layout     = Clay::HorizontalLayout();
                _layout.childGap = 5;
                Clay::ConfigureOpenElement( { .layout = _layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );

                Clay::OpenElement();
                {
                    auto backgroundColor      = Clay_Color{ 0x24, 0x28, 0x3b, 0xFF };
                    auto backgroundColorHover = Clay_Color{ 0x34, 0x38, 0x4b, 0xFF };

                    Clay::OpenElement();
                    {
                        auto _layout     = Clay_LayoutConfig{};
                        _layout.sizing   = { CLAY_SIZING_FIXED( 150 ), CLAY_SIZING_FIXED( 35 ) };
                        _layout.padding  = { 0, 0, 0, 0 };
                        _layout.childGap = 0;
                        Clay_ElementDeclaration _element{};
                        _element.layout          = _layout;
                        _element.backgroundColor = Clay_Hovered() ? backgroundColorHover : backgroundColor;
                        _element.cornerRadius    = Clay_CornerRadius{ 5, 5, 5, 5 };
                        Clay::ConfigureOpenElement( _element );

                        Clay::OpenElement();
                        {
                            auto _layout           = Clay::HorizontalLayout();
                            _layout.sizing         = { .width = CLAY_SIZING_GROW( 0 ), .height = CLAY_SIZING_GROW( 0 ) };
                            _layout.padding        = CLAY_PADDING_ALL( 10 );
                            _layout.childGap       = 8;
                            _layout.childAlignment = { .x = CLAY_ALIGN_X_CENTER, .y = CLAY_ALIGN_Y_CENTER };
                            Clay::ConfigureOpenElement( { .layout = _layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                            Clay::OpenTextElement( CLAY_STRING( "Normal button" ),
                                                   { .textColor = FOREGROUND, .fontId = 0, .fontSize = default_font_size } );
                        }
                        Clay::CloseElement();
                    }
                    Clay::CloseElement();
                }
                Clay::CloseElement();

                Clay::OpenElement();
                {
                    auto backgroundColor      = Clay_Color{ 0x3e, 0x7e, 0x0a, 0xFF };
                    auto backgroundColorHover = Clay_Color{ 0x4e, 0x8e, 0x1a, 0xFF };

                    Clay::OpenElement();
                    {
                        auto _layout     = Clay_LayoutConfig{};
                        _layout.sizing   = { CLAY_SIZING_FIXED( 150 ), CLAY_SIZING_FIXED( 35 ) };
                        _layout.padding  = { 0, 0, 0, 0 };
                        _layout.childGap = 0;
                        Clay_ElementDeclaration _element{};
                        _element.layout          = _layout;
                        _element.backgroundColor = Clay_Hovered() ? backgroundColorHover : backgroundColor;
                        _element.cornerRadius    = Clay_CornerRadius{ 5, 5, 5, 5 };
                        Clay::ConfigureOpenElement( _element );

                        Clay::OpenElement();
                        {
                            auto _layout           = Clay::HorizontalLayout();
                            _layout.sizing         = { .width = CLAY_SIZING_GROW( 0 ), .height = CLAY_SIZING_GROW( 0 ) };
                            _layout.padding        = CLAY_PADDING_ALL( 10 );
                            _layout.childGap       = 8;
                            _layout.childAlignment = { .x = CLAY_ALIGN_X_CENTER, .y = CLAY_ALIGN_Y_CENTER };
                            Clay::ConfigureOpenElement( { .layout = _layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                            Clay::OpenTextElement( CLAY_STRING( "Ok button" ),
                                                   { .textColor = FOREGROUND, .fontId = 0, .fontSize = default_font_size } );
                        }
                        Clay::CloseElement();
                    }
                    Clay::CloseElement();
                }
                Clay::CloseElement();

                Clay::OpenElement();
                {
                    auto backgroundColor      = Clay_Color{ 0xb7, 0x36, 0x4e, 0xFF };
                    auto backgroundColorHover = Clay_Color{ 0xcf, 0x46, 0x5e, 0xFF };

                    Clay::OpenElement();
                    {
                        auto _layout     = Clay_LayoutConfig{};
                        _layout.sizing   = { CLAY_SIZING_FIXED( 150 ), CLAY_SIZING_FIXED( 35 ) };
                        _layout.padding  = { 0, 0, 0, 0 };
                        _layout.childGap = 0;
                        Clay_ElementDeclaration _element{};
                        _element.layout          = _layout;
                        _element.backgroundColor = Clay_Hovered() ? backgroundColorHover : backgroundColor;
                        _element.cornerRadius    = Clay_CornerRadius{ 5, 5, 5, 5 };
                        Clay::ConfigureOpenElement( _element );

                        Clay::OpenElement();
                        {
                            auto _layout           = Clay::HorizontalLayout();
                            _layout.sizing         = { .width = CLAY_SIZING_GROW( 0 ), .height = CLAY_SIZING_GROW( 0 ) };
                            _layout.padding        = CLAY_PADDING_ALL( 10 );
                            _layout.childGap       = 8;
                            _layout.childAlignment = { .x = CLAY_ALIGN_X_CENTER, .y = CLAY_ALIGN_Y_CENTER };
                            Clay::ConfigureOpenElement( { .layout = _layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                            Clay::OpenTextElement( CLAY_STRING( "Cancel button" ),
                                                   { .textColor = FOREGROUND, .fontId = 0, .fontSize = default_font_size } );
                        }
                        Clay::CloseElement();
                    }
                    Clay::CloseElement();
                }
                Clay::CloseElement();
            }
            Clay::CloseElement();

            // Labels
            Clay::OpenElement();
            {
                auto _layout     = Clay::HorizontalLayout();
                _layout.childGap = 5;
                Clay::ConfigureOpenElement( { .layout = _layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );

                Clay::OpenElement();
                {
                    float thickness       = 2.0f;
                    auto  backgroundColor = Clay_Color{ 0xc0, 0xca, 0xf5, 0x22 };
                    auto  borderColor     = Clay_Color{ 0x90, 0x9a, 0xc5, 0xFF };

                    Clay::OpenElement();
                    {
                        auto _layout     = Clay_LayoutConfig{};
                        _layout.sizing   = { CLAY_SIZING_FIXED( 150 ), CLAY_SIZING_FIXED( 35 ) };
                        _layout.padding  = { 0, 0, 0, 0 };
                        _layout.childGap = 0;
                        Clay_ElementDeclaration _element{};
                        _element.layout          = _layout;
                        _element.backgroundColor = backgroundColor;
                        _element.cornerRadius    = Clay_CornerRadius{ 5, 5, 5, 5 };
                        _element.border          = Clay_BorderElementConfig{};
                        _element.border.color    = borderColor;
                        uint16_t th              = static_cast<uint16_t>( thickness );
                        _element.border.width    = Clay_BorderWidth{ th, th, th, th };
                        Clay::ConfigureOpenElement( _element );

                        Clay::OpenElement();
                        {
                            auto _layout           = Clay::HorizontalLayout();
                            _layout.sizing         = { .width = CLAY_SIZING_GROW( 0 ), .height = CLAY_SIZING_GROW( 0 ) };
                            _layout.padding        = CLAY_PADDING_ALL( 10 );
                            _layout.childGap       = 8;
                            _layout.childAlignment = { .x = CLAY_ALIGN_X_CENTER, .y = CLAY_ALIGN_Y_CENTER };
                            Clay::ConfigureOpenElement( { .layout = _layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                            Clay::OpenTextElement( CLAY_STRING( "Normal tag" ),
                                                   { .textColor = FOREGROUND, .fontId = 0, .fontSize = default_font_size } );
                        }
                        Clay::CloseElement();
                    }
                    Clay::CloseElement();
                }
                Clay::CloseElement();
            }
            Clay::CloseElement();
        }
        Clay::CloseElement();

        // // Example floating element
        // Clay::OpenElementWithId( Clay__HashString( CLAY_STRING( "FOOBAR" ), 0 ) );
        // {
        //     auto backgroundColor = Clay_Color{ 0xFF, 0x00, 0x00, 0x88 };
        //     auto borderColor     = Clay_Color{ 0x44, 0x44, 0x44, 0xFF };
        //
        //     auto _layout            = Clay_LayoutConfig{};
        //     _layout.sizing          = { CLAY_SIZING_FIXED( 650 ), CLAY_SIZING_FIXED( 300 ) };
        //     _layout.padding         = { 5, 5, 5, 5 };
        //     _layout.childGap        = 5;
        //     _layout.layoutDirection = CLAY_TOP_TO_BOTTOM;
        //     Clay_ElementDeclaration _element{};
        //     _element.layout            = _layout;
        //     _element.backgroundColor   = backgroundColor;
        //     _element.cornerRadius      = Clay_CornerRadius{ 0, 0, 0, 0 };
        //     _element.clip.vertical     = true;
        //     _element.clip.childOffset  = Clay_GetScrollOffset();
        //     _element.border            = Clay_BorderElementConfig{};
        //     _element.border.color      = borderColor;
        //     _element.border.width      = Clay_BorderWidth{ 1, 1, 1, 1 };
        //     _element.floating.attachTo = CLAY_ATTACH_TO_ROOT;
        //     _element.floating.offset   = { 10.0, 10.0 };
        //     Clay::ConfigureOpenElement( _element );
        // }
        // Clay::CloseElement();
    }
    Clay::CloseElement();
}

Clay_RenderCommandArray test_layout( float dt )
{
    Clay::BeginLayout();

    Clay::OpenElementWithId( Clay__HashString( CLAY_STRING( "OuterContainer" ), 0 ) );
    {
        Clay_Sizing layoutExpand = { .width = CLAY_SIZING_GROW( 0 ), .height = CLAY_SIZING_GROW( 0 ) };
        auto        _layout      = Clay_LayoutConfig{
                        .sizing = layoutExpand, .padding = { 0, 0, 0, 0 }, .childGap = 0, .layoutDirection = CLAY_TOP_TO_BOTTOM };

        Clay::ConfigureOpenElement( Clay_ElementDeclaration{ .layout = _layout, .backgroundColor = Clay_Color{ 255, 61, 51, 255 } } );
        Clay::OpenElementWithId( Clay__HashString( CLAY_STRING( "HeaderBar" ), 0 ) );
        {
            auto _layout            = Clay_LayoutConfig{};
            _layout.sizing          = { .width = CLAY_SIZING_GROW( 0 ), .height = CLAY_SIZING_FIXED( 75 ) };
            _layout.padding         = { 0, 0, 0, 0 };
            _layout.childGap        = 0;
            _layout.childAlignment  = { .y = CLAY_ALIGN_Y_CENTER };
            _layout.layoutDirection = CLAY_LEFT_TO_RIGHT;
            Clay::ConfigureOpenElement( Clay_ElementDeclaration{ .layout = _layout, .backgroundColor = BACKGROUND_HEADER } );
            RenderHeaderSection();
        }
        Clay::CloseElement();

        Clay::OpenElementWithId( Clay__HashString( CLAY_STRING( "InfoBar" ), 0 ) );
        {
            Clay_LayoutConfig _layout{};
            _layout.sizing          = { .width = CLAY_SIZING_GROW( 0 ), .height = CLAY_SIZING_FIT( 0 ) };
            _layout.padding         = { 10, 10, 5, 5 };
            _layout.childGap        = 20;
            _layout.layoutDirection = CLAY_LEFT_TO_RIGHT,
            _layout.childAlignment  = { .x = CLAY_ALIGN_X_LEFT, .y = CLAY_ALIGN_Y_CENTER };

            Clay::ConfigureOpenElement( { .layout = _layout, .backgroundColor = BACKGROUND_INFO_BAR } );
            RenderInfoSection();
        }
        Clay::CloseElement();

        Clay::OpenElementWithId( Clay__HashString( CLAY_STRING( "LowerContents" ), 0 ) );
        {
            auto _layout            = Clay_LayoutConfig{};
            _layout.sizing          = { .width = CLAY_SIZING_GROW( 0 ), .height = CLAY_SIZING_GROW( 0 ) };
            _layout.padding         = { 0, 0, 0, 0 };
            _layout.childGap        = 0;
            _layout.layoutDirection = CLAY_TOP_TO_BOTTOM;
            Clay::ConfigureOpenElement( Clay_ElementDeclaration{ .layout = _layout, .backgroundColor = BACKGROUND_CONTENT } );
            RenderMainContents();
        }
        Clay::CloseElement();
        Clay::OpenElementWithId( Clay__HashString( CLAY_STRING( "FooterBar" ), 0 ) );
        {
            auto _layout = Clay_LayoutConfig{ .sizing          = { .width = CLAY_SIZING_GROW( 0 ), .height = CLAY_SIZING_FIT( 0 ) },
                                              .padding         = { 10, 10, 5, 5 },
                                              .childGap        = 20,
                                              .childAlignment  = { .y = CLAY_ALIGN_Y_CENTER },
                                              .layoutDirection = CLAY_LEFT_TO_RIGHT };
            Clay::ConfigureOpenElement( Clay_ElementDeclaration{ .layout = _layout, .backgroundColor = BACKGROUND_HEADER } );
            RenderFooterSection();
        }
        Clay::CloseElement();
    }
    Clay::CloseElement();

    return Clay::EndLayout( dt );
}
