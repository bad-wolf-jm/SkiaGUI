#pragma once

#include "clay_api.h"
#include "clay_internal.h"

#include <format>

namespace Clay
{
    void Fill();

    void              Box( Clay_Color backgroundColor, Clay_Color borderColor, float radius, float thickness );
    Clay_LayoutConfig VerticalLayout();
    Clay_LayoutConfig HorizontalLayout();

    template <typename... _Args>
    Clay_String Format( std::format_string<_Args...> fm, _Args &&...args )
    {
        auto [chars, max_length] = Clay::Internal::GetStringArenaNextAllocation();

        auto [out, length] = std::format_to_n( chars.ptr, max_length, fm, args... );
        auto strlength     = std::min( (int32_t)length, max_length );

        Clay::Internal::UpdateStringArena( strlength );

        return Clay_String{ .isStaticallyAllocated = false, .length = (int32_t)strlength, .chars = chars.ptr };
    }

    template <typename... _Args>
    void Text( Clay_Color color, int32_t font_size, std::format_string<_Args...> fm, _Args &&...args )
    {
        auto [chars, max_length] = Clay::Internal::GetStringArenaNextAllocation();

        auto [out, length] = std::format_to_n( chars.ptr, max_length, fm, args... );
        auto strlength     = std::min( (int32_t)length, max_length );

        Clay::Internal::UpdateStringArena( strlength );

        auto string = Clay_String{ .isStaticallyAllocated = false, .length = (int32_t)strlength, .chars = chars.ptr };
        Clay_TextElementConfig config{};
        config.fontSize  = font_size;
        config.textColor = color;
        config.fontId    = 0;
        Clay::OpenTextElement( string, config );
    }
} // namespace Clay
