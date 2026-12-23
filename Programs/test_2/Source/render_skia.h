
#pragma once

#include "clay_types.h"

#include "include/core/SkCanvas.h"
#include "include/core/SkTypeface.h"

bool Clay_PointIsInsideRect( Clay_Vector2 point, Clay_BoundingBox rect );
void Clay_Skia_Render( SkCanvas *canvas, sk_sp<SkTypeface> typeface, Clay::Array<Clay_RenderCommand> renderCommands, int width,
                       int height );
Clay_Dimensions Console_MeasureText( Clay_StringSlice text, Clay_TextElementConfig *config, void *userData );
bool            Clay_PointIsInsideRect( Clay_Vector2 point, Clay_BoundingBox rect );
