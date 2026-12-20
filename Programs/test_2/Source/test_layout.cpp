#include "test_layout.h"

#include "clay.h"
#include "clay_cpp.h"
#include "clay_types.h"
#include <array>

Clay_RenderCommandArray test_layout()
{
    auto *context = Clay_GetCurrentContext();
    Clay::BeginLayout();
    Clay_Sizing layoutExpand = { .width = CLAY_SIZING_GROW( 0 ), .height = CLAY_SIZING_GROW( 0 ) };

    auto layout_0 =
        Clay_LayoutConfig{ .sizing = layoutExpand, .padding = { 0, 0, 0, 0 }, .childGap = 0, .layoutDirection = CLAY_TOP_TO_BOTTOM };
    Clay::OpenElementWithId( Clay__HashString( CLAY_STRING( "OuterContainer" ), 0 ) );
    Clay::ConfigureOpenElement( Clay_ElementDeclaration{ .layout = layout_0, .backgroundColor = Clay_Color{ 255, 61, 51, 255 } } );
    {
        auto layout_1 = Clay_LayoutConfig{ .sizing          = { .width = CLAY_SIZING_GROW( 0 ), .height = CLAY_SIZING_FIXED( 35 ) },
                                           .padding         = { 0, 0, 10, 10 },
                                           .childGap        = 0,
                                           .childAlignment  = { .y = CLAY_ALIGN_Y_CENTER },
                                           .layoutDirection = CLAY_LEFT_TO_RIGHT };

        Clay::OpenElementWithId( Clay__HashString( CLAY_STRING( "HeaderBar" ), 0 ) );
        Clay::ConfigureOpenElement( Clay_ElementDeclaration{
            .layout = layout_1, .backgroundColor = context->Style.Colors[(size_t)Clay::Style::Color::BACKGROUND_SECONDARY] } );
        {
            Clay_LayoutConfig sidebarButtonLayout = { .sizing  = { .width = CLAY_SIZING_FIT( 0 ), .height = CLAY_SIZING_GROW( 0 ) },
                                                      .padding = CLAY_PADDING_ALL( 56 ),
                                                      .childAlignment = { .y = CLAY_ALIGN_Y_CENTER } };

            Clay::OpenElement();
            Clay::ConfigureOpenElement( { .layout = sidebarButtonLayout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
            Clay::OpenTextElement(
                CLAY_STRING( "FOO" ),
                { .textColor = context->Style.Colors[(size_t)Clay::Style::Color::TEXT], .fontId = 0, .fontSize = 10 } );
            Clay::CloseElement();

            Clay::OpenElement();
            Clay::ConfigureOpenElement( { .layout = sidebarButtonLayout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
            Clay::OpenTextElement(
                CLAY_STRING( "FOOBAR" ),
                { .textColor = context->Style.Colors[(size_t)Clay::Style::Color::TEXT], .fontId = 0, .fontSize = 10 } );
            Clay::CloseElement();

            Clay::OpenElement();
            Clay::ConfigureOpenElement(
                { .layout          = sidebarButtonLayout,
                  .backgroundColor = Clay_Hovered() ? Clay_Color{ 220, 120, 120, 255 } : Clay_Color{ 0, 0, 0, 0 } } );
            Clay::OpenTextElement(
                CLAY_STRING( "BAR" ),
                { .textColor = context->Style.Colors[(size_t)Clay::Style::Color::TEXT], .fontId = 0, .fontSize = 10 } );
            Clay::CloseElement();
        }
        Clay::CloseElement();

        Clay::OpenElementWithId( Clay__HashString( CLAY_STRING( "LowerContents" ), 0 ) );
        Clay::ConfigureOpenElement(
            Clay_ElementDeclaration{ .layout = { .sizing = layoutExpand, .childGap = 0, .layoutDirection = CLAY_LEFT_TO_RIGHT },
                                     .backgroundColor = context->Style.Colors[(size_t)Clay::Style::Color::BACKGROUND_PRIMARY] } );
        {
            Clay::OpenElementWithId( Clay__HashString( CLAY_STRING( "SideBar" ), 0 ) );
            Clay::ConfigureOpenElement(
                Clay_ElementDeclaration{ .layout = { .sizing = { .width = CLAY_SIZING_FIXED( 150 ), .height = CLAY_SIZING_GROW( 0 ) },
                                                     .childGap        = 0,
                                                     .layoutDirection = CLAY_TOP_TO_BOTTOM },
                                         .backgroundColor = context->Style.Colors[(size_t)Clay::Style::Color::BACKGROUND_PRIMARY] } );
            {
                Clay_LayoutConfig sidebarButtonLayout = { .sizing = { .width = CLAY_SIZING_GROW( 0 ), .height = CLAY_SIZING_FIT( 0 ) },
                                                          .padding        = CLAY_PADDING_ALL( 16 ),
                                                          .childAlignment = { .y = CLAY_ALIGN_Y_CENTER } };
                Clay::OpenElement();
                Clay::ConfigureOpenElement(
                    { .layout          = sidebarButtonLayout,
                      .backgroundColor = Clay_Hovered() ? Clay_Color{ 220, 120, 120, 255 } : Clay_Color{ 0, 0, 0, 0 } } );
                Clay::OpenTextElement(
                    CLAY_STRING( "Text" ),
                    { .textColor = context->Style.Colors[(size_t)Clay::Style::Color::TEXT], .fontId = 0, .fontSize = 10 } );
                Clay::CloseElement();

                Clay::OpenElement();
                Clay::ConfigureOpenElement(
                    { .layout          = sidebarButtonLayout,
                      .backgroundColor = Clay_Hovered() ? Clay_Color{ 220, 120, 120, 255 } : Clay_Color{ 0, 0, 0, 0 } } );
                Clay::OpenTextElement(
                    CLAY_STRING( "Buttons" ),
                    { .textColor = context->Style.Colors[(size_t)Clay::Style::Color::TEXT], .fontId = 0, .fontSize = 10 } );
                Clay::CloseElement();

                Clay::OpenElement();
                Clay::ConfigureOpenElement(
                    { .layout          = sidebarButtonLayout,
                      .backgroundColor = Clay_Hovered() ? Clay_Color{ 220, 120, 120, 255 } : Clay_Color{ 0, 0, 0, 0 } } );
                Clay::OpenTextElement(
                    CLAY_STRING( "Toggles" ),
                    { .textColor = context->Style.Colors[(size_t)Clay::Style::Color::TEXT], .fontId = 0, .fontSize = 10 } );
                Clay::CloseElement();

                Clay::OpenElement();
                Clay::ConfigureOpenElement(
                    { .layout          = sidebarButtonLayout,
                      .backgroundColor = Clay_Hovered() ? Clay_Color{ 220, 120, 120, 255 } : Clay_Color{ 0, 0, 0, 0 } } );
                Clay::OpenTextElement(
                    CLAY_STRING( "Input" ),
                    { .textColor = context->Style.Colors[(size_t)Clay::Style::Color::TEXT], .fontId = 0, .fontSize = 10 } );
                Clay::CloseElement();
            }
            Clay::CloseElement();
            Clay::OpenElementWithId( Clay__HashString( CLAY_STRING( "ContentArea" ), 0 ) );
            Clay::ConfigureOpenElement(
                Clay_ElementDeclaration{ .layout = { .sizing = layoutExpand, .childGap = 0, .layoutDirection = CLAY_TOP_TO_BOTTOM },
                                         .backgroundColor = context->Style.Colors[(size_t)Clay::Style::Color::BACKGROUND_PRIMARY] } );
            {
            }
            Clay::CloseElement();
        }
        Clay::CloseElement();
    }
    Clay::CloseElement();

    return Clay::EndLayout( 0 );
}
