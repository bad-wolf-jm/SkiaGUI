#include "test_layout.h"

#include "clay.h"
#include "clay_cpp.h"
#include "clay_types.h"

#include <string>

Clay_RenderCommandArray test_layout()
{
    Clay_BeginLayout();
    Clay_Sizing layoutExpand = { .width = CLAY_SIZING_GROW( 0 ), .height = CLAY_SIZING_GROW( 0 ) };

    auto layout_0 =
        Clay_LayoutConfig{ .sizing = layoutExpand, .padding = { 0, 0, 0, 0 }, .childGap = 0, .layoutDirection = CLAY_TOP_TO_BOTTOM };
    Clay::OpenElementWithId( Clay__HashString( CLAY_STRING( "OuterContainer" ), 0 ) );
    Clay::ConfigureOpenElement( Clay_ElementDeclaration{ .layout = layout_0, .backgroundColor = Clay_Color{ 255, 61, 51, 255 } } );
    {
        auto layout_1 = Clay_LayoutConfig{ .sizing          = { .width = CLAY_SIZING_GROW( 0 ), .height = CLAY_SIZING_FIXED( 50 ) },
                                           .padding         = { 0, 0, 10, 10 },
                                           .childGap        = 0,
                                           .childAlignment  = { .y = CLAY_ALIGN_Y_CENTER },
                                           .layoutDirection = CLAY_LEFT_TO_RIGHT };

        Clay::OpenElementWithId( Clay__HashString( CLAY_STRING( "HeaderBar" ), 0 ) );
        Clay::ConfigureOpenElement( Clay_ElementDeclaration{ .layout = layout_1, .backgroundColor = Clay_Color{ 3, 55, 51, 255 } } );
        {
            Clay_LayoutConfig sidebarButtonLayout = { .sizing  = { .width = CLAY_SIZING_FIT( 0 ), .height = CLAY_SIZING_GROW( 0 ) },
                                                      .padding = CLAY_PADDING_ALL( 56 ),
                                                      .childAlignment = { .y = CLAY_ALIGN_Y_CENTER } };

            Clay::OpenElement();
            Clay::ConfigureOpenElement( { .layout = sidebarButtonLayout, .backgroundColor = Clay_Color{ 120, 120, 120, 255 } } );
            Clay::OpenTextElement( CLAY_STRING( "FOO" ), { .textColor = { 255, 255, 255, 255 }, .fontId = 0, .fontSize = 10 } );
            Clay::CloseElement();

            Clay::OpenElement();
            Clay::ConfigureOpenElement( { .layout = sidebarButtonLayout, .backgroundColor = Clay_Color{ 120, 120, 120, 255 } } );
            Clay::OpenTextElement( CLAY_STRING( "FOOBAR" ), { .textColor = { 255, 255, 255, 255 }, .fontId = 0, .fontSize = 10 } );
            Clay::CloseElement();

            Clay::OpenElement();
            Clay::ConfigureOpenElement( { .layout = sidebarButtonLayout, .backgroundColor = Clay_Color{ 120, 120, 120, 255 } } );
            Clay::OpenTextElement( CLAY_STRING( "BAR" ), { .textColor = { 255, 255, 255, 255 }, .fontId = 0, .fontSize = 10 } );
            Clay::CloseElement();
        }
        Clay::CloseElement();

        Clay::OpenElementWithId( Clay__HashString( CLAY_STRING( "LowerContents" ), 0 ) );
        Clay::ConfigureOpenElement(
            Clay_ElementDeclaration{ .layout = { .sizing = layoutExpand, .childGap = 0, .layoutDirection = CLAY_LEFT_TO_RIGHT },
                                     .backgroundColor = Clay_Color{ 43, 11, 55, 255 } } );
        {
        }
        Clay::CloseElement();
    }
    Clay::CloseElement();

    return Clay_EndLayout( 0 );
}
