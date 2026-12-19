#include "test_layout.h"
#include "clay.h"
#include "clay_types.h"
#include <iostream>

struct Layout_Configuration
{
    Clay_LayoutConfig layout;
    Clay_Color        background;
};
struct Layout
{
    std::string       id;
    Clay_LayoutConfig layout;
    Clay_Color        background;

    Layout( Layout_Configuration x )
    {
        layout     = x.layout;
        background = x.background;
        Clay__OpenElement();
        auto ed = Clay_ElementDeclaration{ .layout = layout, .backgroundColor = background };
        Clay__ConfigureOpenElement( ed );
    };

    Layout( Clay_String const &_id, Layout_Configuration x )
    {
        id = _id.chars;

        layout     = x.layout;
        background = x.background;
        Clay__OpenElementWithId( Clay__HashString( _id, 0 ) );
        auto ed = Clay_ElementDeclaration{ .layout = layout, .backgroundColor = background };
        Clay__ConfigureOpenElement( ed );
    }

    Layout( Clay_String const &_id )
    {
        id = _id.chars;
        Clay__OpenElementWithId( Clay__HashString( _id, 0 ) );
    };

    Layout &setLayout( Clay_LayoutConfig layout )
    {
        layout = layout;
        return *this;
    }

    Layout &setBackground( Clay_Color color )
    {
        background = color;
        return *this;
    }

    Layout &Open()
    {
        return *this;
    }

    operator bool() const
    {
        return true;
    }

    ~Layout()
    {
        Clay__CloseElement();
    }
};

#define _CONCATENATE( x, y )        x##y
#define CONCATENATE( x, y )         _CONCATENATE( x, y )
#define CLAY_INTERNAL_NEW_NAME( x ) CONCATENATE( x, __COUNTER__ )

#define ELEMENT( id, ... ) \
    if( Layout const &CLAY_INTERNAL_NEW_NAME( element ) = Layout( CLAY_STRING( #id ), Layout_Configuration __VA_ARGS__ ) )
#define UNNAMED_ELEMENT( ... ) if( Layout const &CLAY_INTERNAL_NEW_NAME( element ) = Layout( Layout_Configuration __VA_ARGS__ ) )

#define TEXT_ELEMENT( text, ... ) Clay__OpenTextElement( CLAY_STRING( text ), Clay_TextElementConfig __VA_ARGS__ );

Clay_RenderCommandArray test_layout()
{
    Clay_BeginLayout();
    Clay_Sizing layoutExpand = { .width = CLAY_SIZING_GROW( 0 ), .height = CLAY_SIZING_GROW( 0 ) };

    ELEMENT( OuterContainer,
             { .layout = { .sizing = layoutExpand, .padding = { 0, 0, 0, 0 }, .childGap = 0, .layoutDirection = CLAY_TOP_TO_BOTTOM },
               .background = { 255, 61, 51, 255 } } )
    {
        ELEMENT( HeaderBar, { .layout     = { .sizing          = { .width = CLAY_SIZING_GROW( 0 ), .height = CLAY_SIZING_FIXED( 50 ) },
                                              .padding         = { 16, 16, 0, 0 },
                                              .childGap        = 0,
                                              .childAlignment  = { .y = CLAY_ALIGN_Y_CENTER },
                                              .layoutDirection = CLAY_LEFT_TO_RIGHT },
                              .background = { 3, 55, 51, 255 } } )
        {
            Clay_LayoutConfig sidebarButtonLayout = { .sizing  = { .width = CLAY_SIZING_FIT( 0 ), .height = CLAY_SIZING_GROW( 0 ) },
                                                      .padding = CLAY_PADDING_ALL( 56 ),
                                                      .childAlignment = { .y = CLAY_ALIGN_Y_CENTER } };
            UNNAMED_ELEMENT( { .layout = sidebarButtonLayout, .background = { 120, 120, 120, 255 } } )
            {
                TEXT_ELEMENT( "FOO", { .textColor = { 255, 255, 255, 255 }, .fontId = 0, .fontSize = 10 } );
            }

            UNNAMED_ELEMENT( { .layout = sidebarButtonLayout, .background = { 120, 120, 120, 255 } } )
            {
                TEXT_ELEMENT( "FOOBAR", { .textColor = { 255, 255, 255, 255 }, .fontId = 0, .fontSize = 10 } );
            }

            UNNAMED_ELEMENT( { .layout = sidebarButtonLayout, .background = { 120, 120, 120, 255 } } )
            {
                TEXT_ELEMENT( "BAR", { .textColor = { 255, 255, 255, 255 }, .fontId = 0, .fontSize = 10 } );
            }
        }

        ELEMENT( LowerContents, { .layout     = { .sizing = layoutExpand, .childGap = 0, .layoutDirection = CLAY_LEFT_TO_RIGHT },
                                  .background = { 43, 11, 55, 255 } } )
        {
        }
    }

    return Clay_EndLayout( 0 );
}
