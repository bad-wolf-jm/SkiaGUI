#include "elements.h"

#include "clay_api.h"

namespace Clay
{
    void Fill()
    {
        Clay::OpenElement();
        Clay_LayoutConfig _fill_layout{};
        _fill_layout.sizing = { .width = CLAY_SIZING_GROW( 0 ), .height = CLAY_SIZING_GROW( 0 ) };
        Clay::ConfigureOpenElement( { .layout = _fill_layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
        Clay::CloseElement();
    }

    Clay_LayoutConfig VerticalLayout()
    {
        Clay_LayoutConfig _layout{};
        _layout.padding         = CLAY_PADDING_ALL( 10 );
        _layout.childGap        = 10;
        _layout.layoutDirection = CLAY_TOP_TO_BOTTOM;
        _layout.childAlignment  = { .x = CLAY_ALIGN_X_LEFT, .y = CLAY_ALIGN_Y_CENTER };

        return _layout;
    }

    Clay_LayoutConfig HorizontalLayout()
    {
        Clay_LayoutConfig _layout{};
        _layout.sizing          = { .width = CLAY_SIZING_FIT( 0 ), .height = CLAY_SIZING_FIT( 0 ) };
        _layout.padding         = CLAY_PADDING_ALL( 0 );
        _layout.childGap        = 10;
        _layout.layoutDirection = CLAY_LEFT_TO_RIGHT;
        _layout.childAlignment  = { .x = CLAY_ALIGN_X_LEFT, .y = CLAY_ALIGN_Y_CENTER };

        return _layout;
    }

    void Box( Clay_Color backgroundColor, Clay_Color borderColor, float radius, float thickness )
    {
        auto _layout     = Clay_LayoutConfig{};
        _layout.sizing   = { CLAY_SIZING_FIXED( 250 ), CLAY_SIZING_FIXED( 150 ) };
        _layout.padding  = { 5, 5, 5, 5 };
        _layout.childGap = 0;
        Clay_ElementDeclaration _element{};
        _element.layout          = _layout;
        _element.backgroundColor = backgroundColor;
        _element.cornerRadius    = Clay_CornerRadius{ radius, radius, radius, radius };
        _element.border          = Clay_BorderElementConfig{};
        _element.border.color    = borderColor;
        uint16_t th              = static_cast<uint16_t>( thickness );
        _element.border.width    = Clay_BorderWidth{ th, th, th, th };
        Clay::ConfigureOpenElement( _element );
    }
} // namespace Clay
