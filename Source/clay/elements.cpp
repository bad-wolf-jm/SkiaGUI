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
} // namespace Clay
