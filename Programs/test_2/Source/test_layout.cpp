#include "test_layout.h"
#include "clay.h"
#include "clay_types.h"

Clay_RenderCommandArray test_layout()
{
    Clay_BeginLayout();
    Clay_Sizing layoutExpand = { .width = CLAY_SIZING_GROW( 0 ), .height = CLAY_SIZING_GROW( 0 ) };

    auto id = CLAY_STRING( "OuterContainer" );
    Clay__OpenElementWithId( Clay__HashString( id, 0 ) );
    auto layout = Clay_LayoutConfig{
        .sizing = layoutExpand, .padding = Clay_Padding{ 0, 0, 0, 0 }, .childGap = 0, .layoutDirection = CLAY_TOP_TO_BOTTOM };
    auto ed = Clay_ElementDeclaration{ .layout = layout, .backgroundColor = { 43, 61, 51, 255 } };
    Clay__ConfigureOpenElement( ed );
    {
        {
            auto id_0 = CLAY_STRING( "header_bar" );
            Clay__OpenElementWithId( Clay__HashString( id_0, 0 ) );
            auto layout_0 = Clay_LayoutConfig{ .sizing         = { .width = CLAY_SIZING_GROW( 0 ), .height = CLAY_SIZING_FIXED( 60 ) },
                                               .padding        = Clay_Padding{ 16, 16, 0, 0 },
                                               .childGap       = 16,
                                               .childAlignment = { .y = CLAY_ALIGN_Y_CENTER },
                                               .layoutDirection = CLAY_LEFT_TO_RIGHT };
            auto ed_0     = Clay_ElementDeclaration{ .layout = layout_0, .backgroundColor = { 3, 21, 51, 255 } };
            Clay__ConfigureOpenElement( ed_0 );
            {
            }
            Clay__CloseElement();
        }

        {
            auto id_0 = CLAY_STRING( "lower_contents" );
            Clay__OpenElementWithId( Clay__HashString( id_0, 0 ) );
            auto layout_0 = Clay_LayoutConfig{ .sizing = layoutExpand, .childGap = 0, .layoutDirection = CLAY_LEFT_TO_RIGHT };
            auto ed_0     = Clay_ElementDeclaration{ .layout = layout_0, .backgroundColor = { 43, 11, 51, 255 } };
            Clay__ConfigureOpenElement( ed_0 );
            {
            }
            Clay__CloseElement();
        }
    }
    Clay__CloseElement();

    return Clay_EndLayout( 0 );
}
