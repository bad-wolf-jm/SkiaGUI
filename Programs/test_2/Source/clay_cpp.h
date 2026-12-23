#pragma once

#include "clay_types.h"
namespace Clay
{
    void                            BeginLayout();
    Clay::Array<Clay_RenderCommand> EndLayout( float dt );

    void OpenElement();
    void OpenElementWithId( Clay_ElementId elementId );
    void OpenTextElement( Clay_String text, Clay_TextElementConfig textConfig );
    void ConfigureOpenElement( const Clay_ElementDeclaration declaration );
    void CloseElement();
} // namespace Clay
