#pragma once

#include "clay.h"

namespace Clay
{
    Clay_Context *GetCurrentContext();
    void          SetCurrentContext( Clay_Context *context );

    void                    BeginLayout();
    Clay_RenderCommandArray EndLayout( float dt );

    void OpenElement();
    void OpenElementWithId( Clay_ElementId elementId );
    void OpenTextElement( Clay_String text, Clay_TextElementConfig textConfig );
    void ConfigureOpenElement( const Clay_ElementDeclaration declaration );
    void CloseElement();
} // namespace Clay
