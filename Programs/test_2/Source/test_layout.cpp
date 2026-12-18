#include "test_layout.h"
#include "clay.h"
#include "clay_types.h"
#include <iostream>

struct Layout
{
    Clay_LayoutConfig _layout;
    Clay_Color        _color;
    std::string       _id;

    Layout()
    {
        Clay__OpenElement();
    };

    Layout( Clay_String const &id )
    {
        _id = id.chars;
        Clay__OpenElementWithId( Clay__HashString( id, 0 ) );
    };

    Layout &setLayout( Clay_LayoutConfig layout )
    {
        _layout = layout;
        return *this;
    }

    Layout &setBackground( Clay_Color color )
    {
        _color = color;
        return *this;
    }

    Layout &Open()
    {
        auto ed = Clay_ElementDeclaration{ .layout = _layout, .backgroundColor = _color };
        Clay__ConfigureOpenElement( ed );
        return *this;
    }

    ~Layout()
    {
        Clay__CloseElement();
    }
};

// #define _CONCAT( x, y ) x##y
// #define CONCAT( x, y )  _CONCAT( x, y )
// #define NEW_NAME( x )   CONCAT( x, __COUNTER__ )

#define ELEMENT( x )               \
    Layout x( CLAY_STRING( #x ) ); \
    x

#define UNNAMED_ELEMENT() \
    Layout _unnamed;      \
    _unnamed

Clay_RenderCommandArray test_layout()
{
    Clay_BeginLayout();
    Clay_Sizing layoutExpand = { .width = CLAY_SIZING_GROW( 0 ), .height = CLAY_SIZING_GROW( 0 ) };

    {
        ELEMENT( OuterContainer )
            .setLayout( { .sizing = layoutExpand, .padding = { 0, 0, 0, 0 }, .childGap = 0, .layoutDirection = CLAY_TOP_TO_BOTTOM } )
            .setBackground( { 255, 61, 51, 255 } )
            .Open();
        {
            {
                ELEMENT( HeaderBar )
                    .setLayout( { .sizing          = { .width = CLAY_SIZING_GROW( 0 ), .height = CLAY_SIZING_FIXED( 50 ) },
                                  .padding         = { 16, 16, 0, 0 },
                                  .childGap        = 0,
                                  .childAlignment  = { .y = CLAY_ALIGN_Y_CENTER },
                                  .layoutDirection = CLAY_LEFT_TO_RIGHT } )
                    .setBackground( { 3, 55, 51, 255 } )
                    .Open();
                {
                    Clay_LayoutConfig sidebarButtonLayout = {
                        .sizing         = { .width = CLAY_SIZING_FIT( 0 ), .height = CLAY_SIZING_GROW( 0 ) },
                        .padding        = CLAY_PADDING_ALL( 16 ),
                        .childAlignment = { .y = CLAY_ALIGN_Y_CENTER } };

                    {
                        UNNAMED_ELEMENT().setLayout( sidebarButtonLayout ).setBackground( { 120, 120, 120, 255 } ).Open();
                        Clay__OpenTextElement(
                            CLAY_STRING( "FOO" ),
                            Clay_TextElementConfig{ .textColor = { 255, 255, 255, 255 }, .fontId = 0, .fontSize = 10 } );
                    }

                    {
                        UNNAMED_ELEMENT().setLayout( sidebarButtonLayout ).setBackground( { 120, 120, 120, 255 } ).Open();
                        Clay__OpenTextElement(
                            CLAY_STRING( "BAR" ),
                            Clay_TextElementConfig{ .textColor = { 255, 255, 255, 255 }, .fontId = 0, .fontSize = 15 } );
                    }

                    {
                        UNNAMED_ELEMENT().setLayout( sidebarButtonLayout ).setBackground( { 120, 120, 120, 255 } ).Open();
                        Clay__OpenTextElement(
                            CLAY_STRING( "BRA" ),
                            Clay_TextElementConfig{ .textColor = { 255, 255, 255, 255 }, .fontId = 0, .fontSize = 20 } );
                    }
                }
            }

            {
                ELEMENT( LowerContents )
                    .setLayout( { .sizing = layoutExpand, .childGap = 0, .layoutDirection = CLAY_LEFT_TO_RIGHT } )
                    .setBackground( { 43, 11, 255, 255 } )
                    .Open();
                {
                }
            }
        }
    }

    return Clay_EndLayout( 0 );
}
