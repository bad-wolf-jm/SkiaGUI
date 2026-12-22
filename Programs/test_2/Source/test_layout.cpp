#include "test_layout.h"

#include "clay.h"
#include "clay_context.h"
#include "clay_cpp.h"
#include "clay_types.h"
#include <array>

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
                                                            //
                                                            //

auto TRANSPARENT         = Clay_Color{ 0x00, 0x00, 0x00, 0x00 };
auto BACKGROUND_HEADER   = Clay_Color{ 0x24, 0x28, 0x3b, 0xFF };
auto BACKGROUND_INFO_BAR = Clay_Color{ 0x21, 0x28, 0x48, 0xFF };
auto BACKGROUND_SIDEBAR  = Clay_Color{ 0x3f, 0x3b, 0x56, 0xFF };
auto BACKGROUND_CONTENT  = Clay_Color{ 0x1a, 0x1b, 0x26, 0xFF };
auto FOREGROUND          = Clay_Color{ 0xc0, 0xca, 0xf5, 0xFF };
auto FOREGROUND_DATE     = Clay_Color{ 0xa9, 0xb1, 0xd6, 0xFE };
auto FOREGROUND_TIME     = Clay_Color{ 0x9d, 0x7c, 0xd8, 0xFF };
auto FOREGROUND_DIM      = Clay_Color{ 0x66, 0x6f, 0x99, 0xFF };
auto FOREGROUND_SCAN_NUM = Clay_Color{ 0x9d, 0x7c, 0xd8, 0xFF };

bool is_transmitting = false;

Clay_RenderCommandArray test_layout()
{
    const int32_t default_font_size = 15;

    Clay::BeginLayout();
    Clay_Sizing layoutExpand = { .width = CLAY_SIZING_GROW( 0 ), .height = CLAY_SIZING_GROW( 0 ) };

    auto layout_0 =
        Clay_LayoutConfig{ .sizing = layoutExpand, .padding = { 0, 0, 0, 0 }, .childGap = 0, .layoutDirection = CLAY_TOP_TO_BOTTOM };
    Clay::OpenElementWithId( Clay__HashString( CLAY_STRING( "OuterContainer" ), 0 ) );
    Clay::ConfigureOpenElement( Clay_ElementDeclaration{ .layout = layout_0, .backgroundColor = Clay_Color{ 255, 61, 51, 255 } } );
    {
        auto layout_1 = Clay_LayoutConfig{ .sizing          = { .width = CLAY_SIZING_GROW( 0 ), .height = CLAY_SIZING_FIXED( 75 ) },
                                           .padding         = { 0, 0, 0, 0 },
                                           .childGap        = 0,
                                           .childAlignment  = { .y = CLAY_ALIGN_Y_CENTER },
                                           .layoutDirection = CLAY_LEFT_TO_RIGHT };

        Clay::OpenElementWithId( Clay__HashString( CLAY_STRING( "HeaderBar" ), 0 ) );
        Clay::ConfigureOpenElement( Clay_ElementDeclaration{ .layout = layout_1, .backgroundColor = BACKGROUND_HEADER } );
        {
            Clay::OpenElement();
            {
                Clay_LayoutConfig _layout{};
                _layout.sizing          = { .width = CLAY_SIZING_FIXED( 100 ), .height = CLAY_SIZING_GROW( 0 ) };
                _layout.padding         = CLAY_PADDING_ALL( 10 );
                _layout.childGap        = 10;
                _layout.layoutDirection = CLAY_TOP_TO_BOTTOM,
                _layout.childAlignment  = { .x = CLAY_ALIGN_X_CENTER, .y = CLAY_ALIGN_Y_CENTER };
                Clay::ConfigureOpenElement( { .layout = _layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                Clay::OpenTextElement( CLAY_STRING( "XTRACKER" ),
                                       { .textColor = FOREGROUND_DIM, .fontId = 0, .fontSize = default_font_size } );
                Clay::OpenTextElement( CLAY_STRING( "V12.0.0" ),
                                       { .textColor = FOREGROUND, .fontId = 0, .fontSize = default_font_size } );
            }
            Clay::CloseElement();
            {
                Clay::OpenElement();
                Clay_LayoutConfig _fill_layout{};
                _fill_layout.sizing = { .width = CLAY_SIZING_GROW( 0 ), .height = CLAY_SIZING_GROW( 0 ) };
                Clay::ConfigureOpenElement( { .layout = _fill_layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                Clay::CloseElement();
            }

            Clay::OpenElement();
            {
                Clay_LayoutConfig _layout{};
                _layout.sizing          = { .width = CLAY_SIZING_FIT( 0 ), .height = CLAY_SIZING_GROW( 0 ) };
                _layout.padding         = CLAY_PADDING_ALL( 10 );
                _layout.childGap        = 8;
                _layout.layoutDirection = CLAY_TOP_TO_BOTTOM,
                _layout.childAlignment  = { .x = CLAY_ALIGN_X_CENTER, .y = CLAY_ALIGN_Y_CENTER };
                Clay::ConfigureOpenElement( { .layout = _layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                Clay::OpenTextElement( CLAY_STRING( "R10SS-3DS (Simulator)" ),
                                       { .textColor = FOREGROUND_DIM, .fontId = 0, .fontSize = default_font_size } );
                Clay::OpenTextElement( CLAY_STRING( "192.168.1.199" ),
                                       { .textColor = FOREGROUND, .fontId = 0, .fontSize = default_font_size } );
            }
            Clay::CloseElement();

            {
                Clay::OpenElement();
                Clay_LayoutConfig _fill_layout{};
                _fill_layout.sizing = { .width = CLAY_SIZING_GROW( 0 ), .height = CLAY_SIZING_GROW( 0 ) };
                Clay::ConfigureOpenElement( { .layout = _fill_layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                Clay::CloseElement();
            }

            // Clay::OpenElement();
            // {
            //     Clay_LayoutConfig _layout{};
            //     _layout.sizing          = { .width = CLAY_SIZING_FIT( 0 ), .height = CLAY_SIZING_GROW( 0 ) };
            //     _layout.padding         = CLAY_PADDING_ALL( 0 );
            //     _layout.childGap        = 10;
            //     _layout.layoutDirection = CLAY_TOP_TO_BOTTOM,
            //     _layout.childAlignment  = { .x = CLAY_ALIGN_X_CENTER, .y = CLAY_ALIGN_Y_CENTER };
            //     Clay::ConfigureOpenElement( { .layout = _layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
            // }
            // Clay::CloseElement();

            Clay::OpenElement();
            {
                Clay_LayoutConfig xmit_button_layout{};
                xmit_button_layout.sizing         = { .width = CLAY_SIZING_FIXED( 100 ), .height = CLAY_SIZING_GROW( 0 ) };
                xmit_button_layout.padding        = CLAY_PADDING_ALL( 10 );
                xmit_button_layout.childAlignment = { .x = CLAY_ALIGN_X_CENTER, .y = CLAY_ALIGN_Y_CENTER };
                Clay_ElementDeclaration xmit_button_decl{};
                xmit_button_decl.layout = xmit_button_layout;
                if( is_transmitting )
                    xmit_button_decl.backgroundColor = tokyo_red;
                else
                    xmit_button_decl.backgroundColor = tokyo_green;
                Clay::ConfigureOpenElement( xmit_button_decl );
                Clay_TextElementConfig xmit_button_text{};
                if( is_transmitting )
                    xmit_button_text.textColor = tokyo_fg;
                else
                    xmit_button_text.textColor = tokyo_bg;
                xmit_button_text.fontId   = 0;
                xmit_button_text.fontSize = default_font_size;
                auto const text_stby      = CLAY_STRING( "XMIT" );
                auto const text_xmit      = CLAY_STRING( "STBY" );
                if( is_transmitting )
                    Clay::OpenTextElement( text_xmit, xmit_button_text );
                else
                    Clay::OpenTextElement( text_stby, xmit_button_text );
            }
            Clay::CloseElement();

            // Clay::OpenElement();
            // Clay_LayoutConfig _layout{};
            // _layout.sizing          = { .width = CLAY_SIZING_FIT( 0 ), .height = CLAY_SIZING_GROW( 0 ) };
            // _layout.padding         = CLAY_PADDING_ALL( 10 );
            // _layout.childGap        = 5;
            // _layout.layoutDirection = CLAY_LEFT_TO_RIGHT,
            // _layout.childAlignment  = { .x = CLAY_ALIGN_X_LEFT, .y = CLAY_ALIGN_Y_CENTER };
            // Clay::ConfigureOpenElement( { .layout = _layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
            // Clay::OpenTextElement( CLAY_STRING( "SCAN" ), { .textColor = FOREGROUND, .fontId = 0, .fontSize = default_font_size } );
            // Clay::OpenTextElement( CLAY_STRING( "[" ), { .textColor = FOREGROUND, .fontId = 0, .fontSize = default_font_size } );
            // Clay::OpenTextElement( CLAY_STRING( "000000" ),
            //                        { .textColor = FOREGROUND_SCAN_NUM, .fontId = 0, .fontSize = default_font_size } );
            // Clay::OpenTextElement( CLAY_STRING( "]" ), { .textColor = FOREGROUND, .fontId = 0, .fontSize = default_font_size } );
            // Clay::CloseElement();

            // Clay_LayoutConfig _layout_1{};
            // _layout_1.sizing          = { .width = CLAY_SIZING_FIT( 0 ), .height = CLAY_SIZING_GROW( 0 ) };
            // _layout_1.padding         = CLAY_PADDING_ALL( 10 );
            // _layout_1.childGap        = 10;
            // _layout_1.layoutDirection = CLAY_LEFT_TO_RIGHT,
            // _layout_1.childAlignment  = { .x = CLAY_ALIGN_X_LEFT, .y = CLAY_ALIGN_Y_CENTER };
            //
            // Clay::OpenElement();
            // Clay::ConfigureOpenElement( { .layout = _layout_1, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
            // Clay::OpenTextElement( CLAY_STRING( "TRACKER TYPE:" ),
            //                        { .textColor = FOREGROUND_DIM, .fontId = 0, .fontSize = default_font_size } );
            // Clay::OpenTextElement( CLAY_STRING( "N/A" ), { .textColor = FOREGROUND, .fontId = 0, .fontSize = default_font_size } );
            // Clay::CloseElement();

            // Clay::OpenElement();
            // Clay::ConfigureOpenElement( { .layout = _layout_1, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
            // Clay::OpenTextElement( CLAY_STRING( "PITCH:" ),
            //                        { .textColor = FOREGROUND_DIM, .fontId = 0, .fontSize = default_font_size } );
            // Clay::OpenTextElement( CLAY_STRING( "00.000" ), { .textColor = FOREGROUND, .fontId = 0, .fontSize = default_font_size }
            // ); Clay::CloseElement();
            //
            // Clay::OpenElement();
            // Clay::ConfigureOpenElement( { .layout = _layout_1, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
            // Clay::OpenTextElement( CLAY_STRING( "ROLL:" ),
            //                        { .textColor = FOREGROUND_DIM, .fontId = 0, .fontSize = default_font_size } );
            // Clay::OpenTextElement( CLAY_STRING( "00.000" ), { .textColor = FOREGROUND, .fontId = 0, .fontSize = default_font_size }
            // ); Clay::CloseElement();

            // Clay::OpenElement();
            // Clay::ConfigureOpenElement( { .layout = _layout_1, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
            // Clay::OpenTextElement( CLAY_STRING( "SCAN TIME:" ),
            //                        { .textColor = FOREGROUND_DIM, .fontId = 0, .fontSize = default_font_size } );
            // Clay::OpenTextElement( CLAY_STRING( "000.0" ), { .textColor = FOREGROUND, .fontId = 0, .fontSize = default_font_size }
            // ); Clay::CloseElement();

            // Clay::OpenElement();
            // Clay::ConfigureOpenElement( { .layout = _layout_1, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
            // Clay::OpenTextElement( CLAY_STRING( "CELL SIZE:" ),
            //                        { .textColor = FOREGROUND_DIM, .fontId = 0, .fontSize = default_font_size } );
            // Clay::OpenTextElement( CLAY_STRING( "0.0" ), { .textColor = FOREGROUND, .fontId = 0, .fontSize = default_font_size } );
            // Clay::CloseElement();

            // Clay::OpenElement();
            // Clay::ConfigureOpenElement( { .layout = _layout_1, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
            // Clay::OpenTextElement( CLAY_STRING( "BEAMS:" ),
            //                        { .textColor = FOREGROUND_DIM, .fontId = 0, .fontSize = default_font_size } );
            // Clay::OpenTextElement( CLAY_STRING( "0" ), { .textColor = FOREGROUND, .fontId = 0, .fontSize = default_font_size } );
            // Clay::CloseElement();

            // Clay::OpenElement();
            // Clay::ConfigureOpenElement( { .layout = _layout_1, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
            // Clay::OpenTextElement( CLAY_STRING( "CELLS:" ),
            //                        { .textColor = FOREGROUND_DIM, .fontId = 0, .fontSize = default_font_size } );
            // Clay::OpenTextElement( CLAY_STRING( "0" ), { .textColor = FOREGROUND, .fontId = 0, .fontSize = default_font_size } );
            // Clay::CloseElement();

            // Clay::OpenElement();
            // Clay::ConfigureOpenElement( { .layout = _layout_1, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
            // Clay::OpenTextElement( CLAY_STRING( "DOPPLER BINS:" ),
            //                        { .textColor = FOREGROUND_DIM, .fontId = 0, .fontSize = default_font_size } );
            // Clay::OpenTextElement( CLAY_STRING( "0" ), { .textColor = FOREGROUND, .fontId = 0, .fontSize = default_font_size } );
            // Clay::CloseElement();
        }
        Clay::CloseElement();
        Clay::OpenElementWithId( Clay__HashString( CLAY_STRING( "InfoBar" ), 0 ) );
        {
            Clay_LayoutConfig _layout{};
            _layout.sizing          = { .width = CLAY_SIZING_GROW( 0 ), .height = CLAY_SIZING_FIT( 0 ) };
            _layout.padding         = CLAY_PADDING_ALL( 10 );
            _layout.childGap        = 10;
            _layout.layoutDirection = CLAY_LEFT_TO_RIGHT,
            _layout.childAlignment  = { .x = CLAY_ALIGN_X_LEFT, .y = CLAY_ALIGN_Y_CENTER };

            Clay::ConfigureOpenElement( { .layout = _layout, .backgroundColor = BACKGROUND_INFO_BAR } );
            Clay::OpenElement();
            {
                Clay_LayoutConfig _layout{};
                _layout.sizing          = { .width = CLAY_SIZING_FIT( 0 ), .height = CLAY_SIZING_FIT( 0 ) };
                _layout.padding         = CLAY_PADDING_ALL( 0 );
                _layout.childGap        = 5;
                _layout.layoutDirection = CLAY_LEFT_TO_RIGHT,
                _layout.childAlignment  = { .x = CLAY_ALIGN_X_LEFT, .y = CLAY_ALIGN_Y_CENTER };
                Clay::ConfigureOpenElement( { .layout = _layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                Clay::OpenTextElement( CLAY_STRING( "SCAN" ),
                                       { .textColor = FOREGROUND, .fontId = 0, .fontSize = default_font_size } );
                Clay::OpenTextElement( CLAY_STRING( "[" ), { .textColor = FOREGROUND, .fontId = 0, .fontSize = default_font_size } );
                Clay::OpenTextElement( CLAY_STRING( "000000" ),
                                       { .textColor = FOREGROUND_SCAN_NUM, .fontId = 0, .fontSize = default_font_size } );
                Clay::OpenTextElement( CLAY_STRING( "]" ), { .textColor = FOREGROUND, .fontId = 0, .fontSize = default_font_size } );
            }
            Clay::CloseElement();

            Clay::OpenElement();
            {
                Clay_LayoutConfig _layout{};
                _layout.sizing          = { .width = CLAY_SIZING_FIT( 0 ), .height = CLAY_SIZING_GROW( 0 ) };
                _layout.padding         = CLAY_PADDING_ALL( 10 );
                _layout.childGap        = 2;
                _layout.layoutDirection = CLAY_LEFT_TO_RIGHT,
                _layout.childAlignment  = { .x = CLAY_ALIGN_X_LEFT, .y = CLAY_ALIGN_Y_CENTER };
                Clay::ConfigureOpenElement( { .layout = _layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                Clay::OpenTextElement( CLAY_STRING( "00-00-0000" ),
                                       { .textColor = FOREGROUND_DATE, .fontId = 0, .fontSize = default_font_size } );
                Clay::OpenTextElement( CLAY_STRING( "T" ),
                                       { .textColor = FOREGROUND_DIM, .fontId = 0, .fontSize = default_font_size } );
                Clay::OpenTextElement( CLAY_STRING( "00:00:00.000" ),
                                       { .textColor = FOREGROUND_TIME, .fontId = 0, .fontSize = default_font_size } );
            }
            Clay::CloseElement();

            Clay::OpenElement();
            {
                Clay_LayoutConfig _layout{};
                _layout.sizing          = { .width = CLAY_SIZING_FIT( 0 ), .height = CLAY_SIZING_FIT( 0 ) };
                _layout.padding         = CLAY_PADDING_ALL( 0 );
                _layout.childGap        = 30;
                _layout.layoutDirection = CLAY_LEFT_TO_RIGHT,
                _layout.childAlignment  = { .x = CLAY_ALIGN_X_LEFT, .y = CLAY_ALIGN_Y_CENTER };
                Clay::ConfigureOpenElement( { .layout = _layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                Clay::OpenElement();
                {
                    Clay_LayoutConfig _layout{};
                    _layout.sizing          = { .width = CLAY_SIZING_FIT( 0 ), .height = CLAY_SIZING_GROW( 0 ) };
                    _layout.padding         = CLAY_PADDING_ALL( 0 );
                    _layout.childGap        = 5;
                    _layout.layoutDirection = CLAY_LEFT_TO_RIGHT,
                    _layout.childAlignment  = { .x = CLAY_ALIGN_X_LEFT, .y = CLAY_ALIGN_Y_CENTER };
                    Clay::ConfigureOpenElement( { .layout = _layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                    Clay::OpenTextElement( CLAY_STRING( "LATITUDE:" ),
                                           { .textColor = FOREGROUND_DIM, .fontId = 0, .fontSize = default_font_size } );
                    Clay::OpenTextElement( CLAY_STRING( "00.000" ),
                                           { .textColor = FOREGROUND, .fontId = 0, .fontSize = default_font_size } );
                }
                Clay::CloseElement();
                Clay::OpenElement();
                {
                    Clay_LayoutConfig _layout{};
                    _layout.sizing          = { .width = CLAY_SIZING_FIT( 0 ), .height = CLAY_SIZING_GROW( 0 ) };
                    _layout.padding         = CLAY_PADDING_ALL( 0 );
                    _layout.childGap        = 10;
                    _layout.layoutDirection = CLAY_LEFT_TO_RIGHT,
                    _layout.childAlignment  = { .x = CLAY_ALIGN_X_LEFT, .y = CLAY_ALIGN_Y_CENTER };
                    Clay::ConfigureOpenElement( { .layout = _layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                    Clay::ConfigureOpenElement( { .layout = _layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                    Clay::OpenTextElement( CLAY_STRING( "LONGITUDE:" ),
                                           { .textColor = FOREGROUND_DIM, .fontId = 0, .fontSize = default_font_size } );
                    Clay::OpenTextElement( CLAY_STRING( "00.000" ),
                                           { .textColor = FOREGROUND, .fontId = 0, .fontSize = default_font_size } );
                }
                Clay::CloseElement();

                Clay::OpenElement();
                {
                    Clay_LayoutConfig _layout{};
                    _layout.sizing          = { .width = CLAY_SIZING_FIT( 0 ), .height = CLAY_SIZING_GROW( 0 ) };
                    _layout.padding         = CLAY_PADDING_ALL( 0 );
                    _layout.childGap        = 10;
                    _layout.layoutDirection = CLAY_LEFT_TO_RIGHT,
                    _layout.childAlignment  = { .x = CLAY_ALIGN_X_LEFT, .y = CLAY_ALIGN_Y_CENTER };
                    Clay::ConfigureOpenElement( { .layout = _layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                    Clay::ConfigureOpenElement( { .layout = _layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                    Clay::OpenTextElement( CLAY_STRING( "HEADING:" ),
                                           { .textColor = FOREGROUND_DIM, .fontId = 0, .fontSize = default_font_size } );
                    Clay::OpenTextElement( CLAY_STRING( "00.000" ),
                                           { .textColor = FOREGROUND, .fontId = 0, .fontSize = default_font_size } );
                }
                Clay::CloseElement();
                Clay::OpenElement();
                {
                    Clay_LayoutConfig _layout{};
                    _layout.sizing          = { .width = CLAY_SIZING_FIT( 0 ), .height = CLAY_SIZING_GROW( 0 ) };
                    _layout.padding         = CLAY_PADDING_ALL( 0 );
                    _layout.childGap        = 10;
                    _layout.layoutDirection = CLAY_LEFT_TO_RIGHT,
                    _layout.childAlignment  = { .x = CLAY_ALIGN_X_LEFT, .y = CLAY_ALIGN_Y_CENTER };
                    Clay::ConfigureOpenElement( { .layout = _layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                    Clay::ConfigureOpenElement( { .layout = _layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                    Clay::OpenTextElement( CLAY_STRING( "SPEED:" ),
                                           { .textColor = FOREGROUND_DIM, .fontId = 0, .fontSize = default_font_size } );
                    Clay::OpenTextElement( CLAY_STRING( "00.000" ),
                                           { .textColor = FOREGROUND, .fontId = 0, .fontSize = default_font_size } );
                }
                Clay::CloseElement();
            }
            Clay::CloseElement();
        }
        Clay::CloseElement();

        Clay::OpenElementWithId( Clay__HashString( CLAY_STRING( "LowerContents" ), 0 ) );
        Clay::ConfigureOpenElement(
            Clay_ElementDeclaration{ .layout = { .sizing = layoutExpand, .childGap = 0, .layoutDirection = CLAY_LEFT_TO_RIGHT },
                                     .backgroundColor = BACKGROUND_CONTENT } );
        {
            Clay::OpenElementWithId( Clay__HashString( CLAY_STRING( "SideBar" ), 0 ) );
            Clay::ConfigureOpenElement(
                Clay_ElementDeclaration{ .layout = { .sizing = { .width = CLAY_SIZING_FIXED( 350 ), .height = CLAY_SIZING_GROW( 0 ) },
                                                     .childGap        = 0,
                                                     .layoutDirection = CLAY_TOP_TO_BOTTOM },
                                         .backgroundColor = BACKGROUND_SIDEBAR } );
            {
                Clay_LayoutConfig sidebarButtonLayout = { .sizing = { .width = CLAY_SIZING_GROW( 0 ), .height = CLAY_SIZING_FIT( 0 ) },
                                                          .padding        = CLAY_PADDING_ALL( 16 ),
                                                          .childAlignment = { .y = CLAY_ALIGN_Y_CENTER } };
                Clay_LayoutConfig _layout_1{};
                _layout_1.sizing          = { .width = CLAY_SIZING_GROW( 0 ), .height = CLAY_SIZING_FIT( 0 ) };
                _layout_1.padding         = CLAY_PADDING_ALL( 10 );
                _layout_1.childGap        = 5;
                _layout_1.layoutDirection = CLAY_LEFT_TO_RIGHT,
                _layout_1.childAlignment  = { .x = CLAY_ALIGN_X_LEFT, .y = CLAY_ALIGN_Y_CENTER };

                Clay::OpenElement();
                Clay::ConfigureOpenElement( { .layout = _layout_1, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                Clay::OpenTextElement( CLAY_STRING( "RADAR RANGE:" ),
                                       { .textColor = FOREGROUND_DIM, .fontId = 0, .fontSize = default_font_size } );
                {
                    Clay::OpenElement();
                    Clay_LayoutConfig _fill_layout{};
                    _fill_layout.sizing = { .width = CLAY_SIZING_GROW( 0 ), .height = CLAY_SIZING_GROW( 0 ) };
                    Clay::ConfigureOpenElement( { .layout = _fill_layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                    Clay::CloseElement();
                }
                Clay::OpenTextElement( CLAY_STRING( "00.000" ),
                                       { .textColor = FOREGROUND, .fontId = 0, .fontSize = default_font_size } );
                Clay::CloseElement();

                Clay::OpenElement();
                Clay::ConfigureOpenElement( { .layout = _layout_1, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                Clay::OpenTextElement( CLAY_STRING( "CELL SIZE:" ),
                                       { .textColor = FOREGROUND_DIM, .fontId = 0, .fontSize = default_font_size } );
                {
                    Clay::OpenElement();
                    Clay_LayoutConfig _fill_layout{};
                    _fill_layout.sizing = { .width = CLAY_SIZING_GROW( 0 ), .height = CLAY_SIZING_GROW( 0 ) };
                    Clay::ConfigureOpenElement( { .layout = _fill_layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                    Clay::CloseElement();
                }
                Clay::OpenTextElement( CLAY_STRING( "00.000" ),
                                       { .textColor = FOREGROUND, .fontId = 0, .fontSize = default_font_size } );
                Clay::CloseElement();

                Clay::OpenElement();
                Clay::ConfigureOpenElement( { .layout = _layout_1, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                Clay::OpenTextElement( CLAY_STRING( "BEAMS:" ),
                                       { .textColor = FOREGROUND_DIM, .fontId = 0, .fontSize = default_font_size } );
                {
                    Clay::OpenElement();
                    Clay_LayoutConfig _fill_layout{};
                    _fill_layout.sizing = { .width = CLAY_SIZING_GROW( 0 ), .height = CLAY_SIZING_GROW( 0 ) };
                    Clay::ConfigureOpenElement( { .layout = _fill_layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                    Clay::CloseElement();
                }
                Clay::OpenTextElement( CLAY_STRING( "00.000" ),
                                       { .textColor = FOREGROUND, .fontId = 0, .fontSize = default_font_size } );
                Clay::CloseElement();

                Clay::OpenElement();
                Clay::ConfigureOpenElement( { .layout = _layout_1, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                Clay::OpenTextElement( CLAY_STRING( "RANGE CELLS:" ),
                                       { .textColor = FOREGROUND_DIM, .fontId = 0, .fontSize = default_font_size } );
                {
                    Clay::OpenElement();
                    Clay_LayoutConfig _fill_layout{};
                    _fill_layout.sizing = { .width = CLAY_SIZING_GROW( 0 ), .height = CLAY_SIZING_GROW( 0 ) };
                    Clay::ConfigureOpenElement( { .layout = _fill_layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                    Clay::CloseElement();
                }
                Clay::OpenTextElement( CLAY_STRING( "00.000" ),
                                       { .textColor = FOREGROUND, .fontId = 0, .fontSize = default_font_size } );
                Clay::CloseElement();

                Clay::OpenElement();
                Clay::ConfigureOpenElement( { .layout = _layout_1, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                Clay::OpenTextElement( CLAY_STRING( "DOPPLER BINS:" ),
                                       { .textColor = FOREGROUND_DIM, .fontId = 0, .fontSize = default_font_size } );
                {
                    Clay::OpenElement();
                    Clay_LayoutConfig _fill_layout{};
                    _fill_layout.sizing = { .width = CLAY_SIZING_GROW( 0 ), .height = CLAY_SIZING_GROW( 0 ) };
                    Clay::ConfigureOpenElement( { .layout = _fill_layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                    Clay::CloseElement();
                }
                Clay::OpenTextElement( CLAY_STRING( "00.000" ),
                                       { .textColor = FOREGROUND, .fontId = 0, .fontSize = default_font_size } );
                Clay::CloseElement();

                Clay::OpenElement();
                Clay::ConfigureOpenElement( { .layout = _layout_1, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                Clay::OpenTextElement( CLAY_STRING( "PITCH:" ),
                                       { .textColor = FOREGROUND_DIM, .fontId = 0, .fontSize = default_font_size } );
                {
                    Clay::OpenElement();
                    Clay_LayoutConfig _fill_layout{};
                    _fill_layout.sizing = { .width = CLAY_SIZING_GROW( 0 ), .height = CLAY_SIZING_GROW( 0 ) };
                    Clay::ConfigureOpenElement( { .layout = _fill_layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                    Clay::CloseElement();
                }
                Clay::OpenTextElement( CLAY_STRING( "00.000" ),
                                       { .textColor = FOREGROUND, .fontId = 0, .fontSize = default_font_size } );
                Clay::CloseElement();

                Clay::OpenElement();
                Clay::ConfigureOpenElement( { .layout = _layout_1, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                Clay::OpenTextElement( CLAY_STRING( "ROLL:" ),
                                       { .textColor = FOREGROUND_DIM, .fontId = 0, .fontSize = default_font_size } );
                {
                    Clay::OpenElement();
                    Clay_LayoutConfig _fill_layout{};
                    _fill_layout.sizing = { .width = CLAY_SIZING_GROW( 0 ), .height = CLAY_SIZING_GROW( 0 ) };
                    Clay::ConfigureOpenElement( { .layout = _fill_layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                    Clay::CloseElement();
                }
                Clay::OpenTextElement( CLAY_STRING( "00.000" ),
                                       { .textColor = FOREGROUND, .fontId = 0, .fontSize = default_font_size } );
                Clay::CloseElement();

                Clay::OpenElement();
                Clay::ConfigureOpenElement( { .layout = _layout_1, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                Clay::OpenTextElement( CLAY_STRING( "AZ POS:" ),
                                       { .textColor = FOREGROUND_DIM, .fontId = 0, .fontSize = default_font_size } );
                {
                    Clay::OpenElement();
                    Clay_LayoutConfig _fill_layout{};
                    _fill_layout.sizing = { .width = CLAY_SIZING_GROW( 0 ), .height = CLAY_SIZING_GROW( 0 ) };
                    Clay::ConfigureOpenElement( { .layout = _fill_layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                    Clay::CloseElement();
                }
                Clay::OpenTextElement( CLAY_STRING( "00.000" ),
                                       { .textColor = FOREGROUND, .fontId = 0, .fontSize = default_font_size } );
                Clay::CloseElement();

                Clay::OpenElement();
                Clay::ConfigureOpenElement( { .layout = _layout_1, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                Clay::OpenTextElement( CLAY_STRING( "DETECTION THRESHOLD:" ),
                                       { .textColor = FOREGROUND_DIM, .fontId = 0, .fontSize = default_font_size } );
                {
                    Clay::OpenElement();
                    Clay_LayoutConfig _fill_layout{};
                    _fill_layout.sizing = { .width = CLAY_SIZING_GROW( 0 ), .height = CLAY_SIZING_GROW( 0 ) };
                    Clay::ConfigureOpenElement( { .layout = _fill_layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                    Clay::CloseElement();
                }
                Clay::OpenTextElement( CLAY_STRING( "00.000" ),
                                       { .textColor = FOREGROUND, .fontId = 0, .fontSize = default_font_size } );
                Clay::CloseElement();

                Clay::OpenElement();
                Clay::ConfigureOpenElement( { .layout = _layout_1, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                Clay::OpenTextElement( CLAY_STRING( "GEOPOS:" ),
                                       { .textColor = FOREGROUND_DIM, .fontId = 0, .fontSize = default_font_size } );
                {
                    Clay::OpenElement();
                    Clay_LayoutConfig _fill_layout{};
                    _fill_layout.sizing = { .width = CLAY_SIZING_GROW( 0 ), .height = CLAY_SIZING_GROW( 0 ) };
                    Clay::ConfigureOpenElement( { .layout = _fill_layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                    Clay::CloseElement();
                }
                Clay::OpenTextElement( CLAY_STRING( "00.000" ),
                                       { .textColor = FOREGROUND, .fontId = 0, .fontSize = default_font_size } );
                Clay::CloseElement();

                Clay::OpenElement();
                Clay::ConfigureOpenElement( { .layout = _layout_1, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                Clay::OpenTextElement( CLAY_STRING( "VOLTAGE:" ),
                                       { .textColor = FOREGROUND_DIM, .fontId = 0, .fontSize = default_font_size } );
                {
                    Clay::OpenElement();
                    Clay_LayoutConfig _fill_layout{};
                    _fill_layout.sizing = { .width = CLAY_SIZING_GROW( 0 ), .height = CLAY_SIZING_GROW( 0 ) };
                    Clay::ConfigureOpenElement( { .layout = _fill_layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                    Clay::CloseElement();
                }
                Clay::OpenTextElement( CLAY_STRING( "00.000" ),
                                       { .textColor = FOREGROUND, .fontId = 0, .fontSize = default_font_size } );
                Clay::CloseElement();

                Clay::OpenElement();
                Clay::ConfigureOpenElement( { .layout = _layout_1, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                Clay::OpenTextElement( CLAY_STRING( "CURRENT:" ),
                                       { .textColor = FOREGROUND_DIM, .fontId = 0, .fontSize = default_font_size } );
                {
                    Clay::OpenElement();
                    Clay_LayoutConfig _fill_layout{};
                    _fill_layout.sizing = { .width = CLAY_SIZING_GROW( 0 ), .height = CLAY_SIZING_GROW( 0 ) };
                    Clay::ConfigureOpenElement( { .layout = _fill_layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                    Clay::CloseElement();
                }
                Clay::OpenTextElement( CLAY_STRING( "00.000" ),
                                       { .textColor = FOREGROUND, .fontId = 0, .fontSize = default_font_size } );
                Clay::CloseElement();

                Clay::OpenElement();
                Clay::ConfigureOpenElement( { .layout = _layout_1, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                Clay::OpenTextElement( CLAY_STRING( "CPU TEMP:" ),
                                       { .textColor = FOREGROUND_DIM, .fontId = 0, .fontSize = default_font_size } );
                {
                    Clay::OpenElement();
                    Clay_LayoutConfig _fill_layout{};
                    _fill_layout.sizing = { .width = CLAY_SIZING_GROW( 0 ), .height = CLAY_SIZING_GROW( 0 ) };
                    Clay::ConfigureOpenElement( { .layout = _fill_layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                    Clay::CloseElement();
                }
                Clay::OpenTextElement( CLAY_STRING( "00.000" ),
                                       { .textColor = FOREGROUND, .fontId = 0, .fontSize = default_font_size } );
                Clay::CloseElement();

                Clay::OpenElement();
                Clay::ConfigureOpenElement( { .layout = _layout_1, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                Clay::OpenTextElement( CLAY_STRING( "RF TEMP:" ),
                                       { .textColor = FOREGROUND_DIM, .fontId = 0, .fontSize = default_font_size } );
                {
                    Clay::OpenElement();
                    Clay_LayoutConfig _fill_layout{};
                    _fill_layout.sizing = { .width = CLAY_SIZING_GROW( 0 ), .height = CLAY_SIZING_GROW( 0 ) };
                    Clay::ConfigureOpenElement( { .layout = _fill_layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                    Clay::CloseElement();
                }
                Clay::OpenTextElement( CLAY_STRING( "00.000" ),
                                       { .textColor = FOREGROUND, .fontId = 0, .fontSize = default_font_size } );
                Clay::CloseElement();

                Clay::OpenElement();
                Clay::ConfigureOpenElement( { .layout = _layout_1, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                Clay::OpenTextElement( CLAY_STRING( "COURSE:" ),
                                       { .textColor = FOREGROUND_DIM, .fontId = 0, .fontSize = default_font_size } );
                {
                    Clay::OpenElement();
                    Clay_LayoutConfig _fill_layout{};
                    _fill_layout.sizing = { .width = CLAY_SIZING_GROW( 0 ), .height = CLAY_SIZING_GROW( 0 ) };
                    Clay::ConfigureOpenElement( { .layout = _fill_layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                    Clay::CloseElement();
                }
                Clay::OpenTextElement( CLAY_STRING( "00.000" ),
                                       { .textColor = FOREGROUND, .fontId = 0, .fontSize = default_font_size } );
                Clay::CloseElement();

                Clay::OpenElement();
                Clay::ConfigureOpenElement( { .layout = _layout_1, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                Clay::OpenTextElement( CLAY_STRING( "SPEED:" ),
                                       { .textColor = FOREGROUND_DIM, .fontId = 0, .fontSize = default_font_size } );
                {
                    Clay::OpenElement();
                    Clay_LayoutConfig _fill_layout{};
                    _fill_layout.sizing = { .width = CLAY_SIZING_GROW( 0 ), .height = CLAY_SIZING_GROW( 0 ) };
                    Clay::ConfigureOpenElement( { .layout = _fill_layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                    Clay::CloseElement();
                }
                Clay::OpenTextElement( CLAY_STRING( "00.000" ),
                                       { .textColor = FOREGROUND, .fontId = 0, .fontSize = default_font_size } );
                Clay::CloseElement();

                Clay::OpenElement();
                Clay::ConfigureOpenElement( { .layout = _layout_1, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                Clay::OpenTextElement( CLAY_STRING( "BASE AZIMUTH:" ),
                                       { .textColor = FOREGROUND_DIM, .fontId = 0, .fontSize = default_font_size } );
                {
                    Clay::OpenElement();
                    Clay_LayoutConfig _fill_layout{};
                    _fill_layout.sizing = { .width = CLAY_SIZING_GROW( 0 ), .height = CLAY_SIZING_GROW( 0 ) };
                    Clay::ConfigureOpenElement( { .layout = _fill_layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                    Clay::CloseElement();
                }
                Clay::OpenTextElement( CLAY_STRING( "00.000" ),
                                       { .textColor = FOREGROUND, .fontId = 0, .fontSize = default_font_size } );
                Clay::CloseElement();

                Clay::OpenElement();
                Clay::ConfigureOpenElement( { .layout = _layout_1, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                Clay::OpenTextElement( CLAY_STRING( "BASE AZIMUTH RATE:" ),
                                       { .textColor = FOREGROUND_DIM, .fontId = 0, .fontSize = default_font_size } );
                {
                    Clay::OpenElement();
                    Clay_LayoutConfig _fill_layout{};
                    _fill_layout.sizing = { .width = CLAY_SIZING_GROW( 0 ), .height = CLAY_SIZING_GROW( 0 ) };
                    Clay::ConfigureOpenElement( { .layout = _fill_layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                    Clay::CloseElement();
                }
                Clay::OpenTextElement( CLAY_STRING( "00.000" ),
                                       { .textColor = FOREGROUND, .fontId = 0, .fontSize = default_font_size } );
                Clay::CloseElement();

                Clay::OpenElement();
                Clay::ConfigureOpenElement( { .layout = _layout_1, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                Clay::OpenTextElement( CLAY_STRING( "BASE ELEVATION:" ),
                                       { .textColor = FOREGROUND_DIM, .fontId = 0, .fontSize = default_font_size } );
                {
                    Clay::OpenElement();
                    Clay_LayoutConfig _fill_layout{};
                    _fill_layout.sizing = { .width = CLAY_SIZING_GROW( 0 ), .height = CLAY_SIZING_GROW( 0 ) };
                    Clay::ConfigureOpenElement( { .layout = _fill_layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                    Clay::CloseElement();
                }
                Clay::OpenTextElement( CLAY_STRING( "00.000" ),
                                       { .textColor = FOREGROUND, .fontId = 0, .fontSize = default_font_size } );
                Clay::CloseElement();

                Clay::OpenElement();
                Clay::ConfigureOpenElement( { .layout = _layout_1, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                Clay::OpenTextElement( CLAY_STRING( "BASE AZ OFFSET:" ),
                                       { .textColor = FOREGROUND_DIM, .fontId = 0, .fontSize = default_font_size } );
                {
                    Clay::OpenElement();
                    Clay_LayoutConfig _fill_layout{};
                    _fill_layout.sizing = { .width = CLAY_SIZING_GROW( 0 ), .height = CLAY_SIZING_GROW( 0 ) };
                    Clay::ConfigureOpenElement( { .layout = _fill_layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                    Clay::CloseElement();
                }
                Clay::OpenTextElement( CLAY_STRING( "00.000" ),
                                       { .textColor = FOREGROUND, .fontId = 0, .fontSize = default_font_size } );
                Clay::CloseElement();

                Clay::OpenElement();
                Clay::ConfigureOpenElement( { .layout = _layout_1, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                Clay::OpenTextElement( CLAY_STRING( "BASE TILT OFFSET:" ),
                                       { .textColor = FOREGROUND_DIM, .fontId = 0, .fontSize = default_font_size } );
                {
                    Clay::OpenElement();
                    Clay_LayoutConfig _fill_layout{};
                    _fill_layout.sizing = { .width = CLAY_SIZING_GROW( 0 ), .height = CLAY_SIZING_GROW( 0 ) };
                    Clay::ConfigureOpenElement( { .layout = _fill_layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                    Clay::CloseElement();
                }
                Clay::OpenTextElement( CLAY_STRING( "00.000" ),
                                       { .textColor = FOREGROUND, .fontId = 0, .fontSize = default_font_size } );
                Clay::CloseElement();

                Clay::OpenElement();
                Clay::ConfigureOpenElement( { .layout = _layout_1, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                Clay::OpenTextElement( CLAY_STRING( "BASE PITCH:" ),
                                       { .textColor = FOREGROUND_DIM, .fontId = 0, .fontSize = default_font_size } );
                {
                    Clay::OpenElement();
                    Clay_LayoutConfig _fill_layout{};
                    _fill_layout.sizing = { .width = CLAY_SIZING_GROW( 0 ), .height = CLAY_SIZING_GROW( 0 ) };
                    Clay::ConfigureOpenElement( { .layout = _fill_layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                    Clay::CloseElement();
                }
                Clay::OpenTextElement( CLAY_STRING( "00.000" ),
                                       { .textColor = FOREGROUND, .fontId = 0, .fontSize = default_font_size } );
                Clay::CloseElement();

                Clay::OpenElement();
                Clay::ConfigureOpenElement( { .layout = _layout_1, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                Clay::OpenTextElement( CLAY_STRING( "BASE ROLL:" ),
                                       { .textColor = FOREGROUND_DIM, .fontId = 0, .fontSize = default_font_size } );
                {
                    Clay::OpenElement();
                    Clay_LayoutConfig _fill_layout{};
                    _fill_layout.sizing = { .width = CLAY_SIZING_GROW( 0 ), .height = CLAY_SIZING_GROW( 0 ) };
                    Clay::ConfigureOpenElement( { .layout = _fill_layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                    Clay::CloseElement();
                }
                Clay::OpenTextElement( CLAY_STRING( "00.000" ),
                                       { .textColor = FOREGROUND, .fontId = 0, .fontSize = default_font_size } );
                Clay::CloseElement();

                Clay::OpenElement();
                Clay::ConfigureOpenElement( { .layout = _layout_1, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                Clay::OpenTextElement( CLAY_STRING( "ACCELEROMETER:" ),
                                       { .textColor = FOREGROUND_DIM, .fontId = 0, .fontSize = default_font_size } );
                {
                    Clay::OpenElement();
                    Clay_LayoutConfig _fill_layout{};
                    _fill_layout.sizing = { .width = CLAY_SIZING_GROW( 0 ), .height = CLAY_SIZING_GROW( 0 ) };
                    Clay::ConfigureOpenElement( { .layout = _fill_layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                    Clay::CloseElement();
                }
                Clay::OpenTextElement( CLAY_STRING( "00.000" ),
                                       { .textColor = FOREGROUND, .fontId = 0, .fontSize = default_font_size } );
                Clay::CloseElement();

                Clay::OpenElement();
                Clay::ConfigureOpenElement( { .layout = _layout_1, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                Clay::OpenTextElement( CLAY_STRING( "MAGNETOMETER:" ),
                                       { .textColor = FOREGROUND_DIM, .fontId = 0, .fontSize = default_font_size } );
                {
                    Clay::OpenElement();
                    Clay_LayoutConfig _fill_layout{};
                    _fill_layout.sizing = { .width = CLAY_SIZING_GROW( 0 ), .height = CLAY_SIZING_GROW( 0 ) };
                    Clay::ConfigureOpenElement( { .layout = _fill_layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                    Clay::CloseElement();
                }
                Clay::OpenTextElement( CLAY_STRING( "00.000" ),
                                       { .textColor = FOREGROUND, .fontId = 0, .fontSize = default_font_size } );
                Clay::CloseElement();

                Clay::OpenElement();
                Clay::ConfigureOpenElement( { .layout = _layout_1, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                Clay::OpenTextElement( CLAY_STRING( "SECTOR START:" ),
                                       { .textColor = FOREGROUND_DIM, .fontId = 0, .fontSize = default_font_size } );
                {
                    Clay::OpenElement();
                    Clay_LayoutConfig _fill_layout{};
                    _fill_layout.sizing = { .width = CLAY_SIZING_GROW( 0 ), .height = CLAY_SIZING_GROW( 0 ) };
                    Clay::ConfigureOpenElement( { .layout = _fill_layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                    Clay::CloseElement();
                }
                Clay::OpenTextElement( CLAY_STRING( "00.000" ),
                                       { .textColor = FOREGROUND, .fontId = 0, .fontSize = default_font_size } );
                Clay::CloseElement();

                Clay::OpenElement();
                Clay::ConfigureOpenElement( { .layout = _layout_1, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                Clay::OpenTextElement( CLAY_STRING( "SECTOR END:" ),
                                       { .textColor = FOREGROUND_DIM, .fontId = 0, .fontSize = default_font_size } );
                {
                    Clay::OpenElement();
                    Clay_LayoutConfig _fill_layout{};
                    _fill_layout.sizing = { .width = CLAY_SIZING_GROW( 0 ), .height = CLAY_SIZING_GROW( 0 ) };
                    Clay::ConfigureOpenElement( { .layout = _fill_layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                    Clay::CloseElement();
                }
                Clay::OpenTextElement( CLAY_STRING( "00.000" ),
                                       { .textColor = FOREGROUND, .fontId = 0, .fontSize = default_font_size } );
                Clay::CloseElement();

                Clay::OpenElement();
                Clay::ConfigureOpenElement( { .layout = _layout_1, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                Clay::OpenTextElement( CLAY_STRING( "SCAN TIME:" ),
                                       { .textColor = FOREGROUND_DIM, .fontId = 0, .fontSize = default_font_size } );
                {
                    Clay::OpenElement();
                    Clay_LayoutConfig _fill_layout{};
                    _fill_layout.sizing = { .width = CLAY_SIZING_GROW( 0 ), .height = CLAY_SIZING_GROW( 0 ) };
                    Clay::ConfigureOpenElement( { .layout = _fill_layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                    Clay::CloseElement();
                }
                Clay::OpenTextElement( CLAY_STRING( "00.000" ),
                                       { .textColor = FOREGROUND, .fontId = 0, .fontSize = default_font_size } );
                Clay::CloseElement();

                Clay::OpenElement();
                Clay::ConfigureOpenElement( { .layout = _layout_1, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                Clay::OpenTextElement( CLAY_STRING( "TRACKER TYPE:" ),
                                       { .textColor = FOREGROUND_DIM, .fontId = 0, .fontSize = default_font_size } );
                {
                    Clay::OpenElement();
                    Clay_LayoutConfig _fill_layout{};
                    _fill_layout.sizing = { .width = CLAY_SIZING_GROW( 0 ), .height = CLAY_SIZING_GROW( 0 ) };
                    Clay::ConfigureOpenElement( { .layout = _fill_layout, .backgroundColor = Clay_Color{ 0, 0, 0, 0 } } );
                    Clay::CloseElement();
                }
                Clay::OpenTextElement( CLAY_STRING( "00.000" ),
                                       { .textColor = FOREGROUND, .fontId = 0, .fontSize = default_font_size } );
                Clay::CloseElement();
            }
            Clay::CloseElement();
            Clay::OpenElementWithId( Clay__HashString( CLAY_STRING( "ContentArea" ), 0 ) );
            Clay::ConfigureOpenElement(
                Clay_ElementDeclaration{ .layout = { .sizing = layoutExpand, .childGap = 0, .layoutDirection = CLAY_TOP_TO_BOTTOM },
                                         .backgroundColor = TRANSPARENT } );
            {
            }
            Clay::CloseElement();
        }
        Clay::CloseElement();
    }
    Clay::CloseElement();

    return Clay::EndLayout( 0 );
}
