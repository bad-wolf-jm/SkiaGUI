
#pragma once

#include "clay_types.h"

#include "include/core/SkCanvas.h"

bool            Clay_PointIsInsideRect( Clay_Vector2 point, Clay_BoundingBox rect );
void            Clay_Skia_Render( SkCanvas *canvas, Clay_RenderCommandArray renderCommands, int width, int height, int columnWidth );
Clay_Dimensions Console_MeasureText( Clay_StringSlice text, Clay_TextElementConfig *config, void *userData );
void            Console_DrawRectangle( SkCanvas *canvas, SkFont &font, int x0, int y0, int width, int height, Clay_Color color,
                                       Clay_BoundingBox scissorBox );
bool            Clay_PointIsInsideRect( Clay_Vector2 point, Clay_BoundingBox rect );
