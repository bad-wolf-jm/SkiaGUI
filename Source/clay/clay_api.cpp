#include "clay_api.h"

namespace Clay
{
    Clay_Context *GetCurrentContext( void )
    {
        return Clay_GetCurrentContext();
    }

    void SetCurrentContext( Clay_Context *context )
    {
        Clay_SetCurrentContext( context );
    }

    void BeginLayout()
    {
        Clay_BeginLayout();
    }

    Clay_RenderCommandArray EndLayout( float dt )
    {
        return Clay_EndLayout( dt );
    }

    void OpenElement()
    {
        Clay__OpenElement();
    }

    void OpenElementWithId( Clay_ElementId elementId )
    {
        Clay__OpenElementWithId( elementId );
    }

    void OpenTextElement( Clay_String text, Clay_TextElementConfig textConfig )
    {
        Clay__OpenTextElement( text, textConfig );
    }

    void ConfigureOpenElement( const Clay_ElementDeclaration declaration )
    {
        Clay__ConfigureOpenElement( declaration );
    }

    void CloseElement()
    {
        Clay__CloseElement();
    }
} // namespace Clay
