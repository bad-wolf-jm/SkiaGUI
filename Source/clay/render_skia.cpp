
#include "render_skia.h"
#include "clay.h"

#include "include/core/SkFontMetrics.h"
#include "include/core/SkFontTypes.h"
#include "include/core/SkScalar.h"
#include "stdlib.h"

#include "include/core/SkFont.h"
#include "include/core/SkTextBlob.h"
#include "include/core/SkTypeface.h"
#include <include/core/SkCanvas.h>
#include <include/core/SkFont.h>
#include <include/core/SkRRect.h>
#include <iostream>

bool Clay_PointIsInsideRect( Clay_Vector2 point, Clay_BoundingBox rect )
{
    return point.x >= rect.x && point.x < rect.x + rect.width && point.y >= rect.y && point.y < rect.y + rect.height;
}

Clay_Dimensions Console_MeasureText( Clay_StringSlice text, Clay_TextElementConfig *config, void *userData )
{

    auto  fontSize = config->fontSize;
    auto *typeface = (sk_sp<SkTypeface> *)userData;

    SkFont        font( *typeface, fontSize );
    SkFontMetrics metrics;
    SkScalar      lineHeight = font.getMetrics( &metrics );

    SkRect bounds;
    auto   width = font.measureText( text.chars, text.length, SkTextEncoding::kUTF8, &bounds );

    Clay_Dimensions textSize = { width, lineHeight };

    return textSize;
}

void Clay_Skia_Render( SkCanvas *canvas, sk_sp<SkTypeface> typeface, Clay_RenderCommandArray renderCommands, int width, int height )
{
    const Clay_BoundingBox fullWindow = {
        .x      = 0,
        .y      = 0,
        .width  = (float)width,
        .height = (float)height,
    };

    for( int j = 0; j < renderCommands.length; j++ )
    {
        Clay_RenderCommand *renderCommand = Clay_RenderCommandArray_Get( &renderCommands, j );
        Clay_BoundingBox    boundingBox   = renderCommand->boundingBox;

        switch( renderCommand->commandType )
        {
        case CLAY_RENDER_COMMAND_TYPE_RECTANGLE:
        {
            auto data         = renderCommand->renderData.rectangle;
            auto cornerRadius = data.cornerRadius;
            auto color        = data.backgroundColor;

            const SkVector radii[4] = { { cornerRadius.topLeft, cornerRadius.topLeft },
                                        { cornerRadius.topRight, cornerRadius.topRight },
                                        { cornerRadius.bottomRight, cornerRadius.bottomRight },
                                        { cornerRadius.bottomLeft, cornerRadius.bottomLeft } };

            SkRRect rect;
            rect.setRectRadii( SkRect::MakeXYWH( boundingBox.x, boundingBox.y, boundingBox.width, boundingBox.height ), radii );

            SkPaint paint;
            paint.setAntiAlias( true );
            paint.setColor( SkColorSetRGB( color.r, color.g, color.b ) );
            paint.setAlpha( color.a );
            canvas->drawRRect( rect, paint );
            break;
        }
        case CLAY_RENDER_COMMAND_TYPE_TEXT:
        {
            Clay_TextRenderData data     = renderCommand->renderData.text;
            Clay_StringSlice    text     = data.stringContents;
            auto                color    = data.textColor;
            auto                fontSize = data.fontSize;

            SkFont  font( typeface, fontSize );
            SkPaint paint;
            paint.setAntiAlias( true );
            paint.setColor( SkColorSetRGB( color.r, color.g, color.b ) );
            paint.setAlpha( color.a );
            SkFontMetrics metrics;
            SkScalar      _ = font.getMetrics( &metrics );
            canvas->drawSimpleText( text.chars, text.length, SkTextEncoding::kUTF8, (int)boundingBox.x,
                                    (int)boundingBox.y - metrics.fAscent, font, paint );

            break;
        }
        case CLAY_RENDER_COMMAND_TYPE_BORDER:
        {
            auto data         = renderCommand->renderData.border;
            auto color        = data.color;
            auto thickness    = data.width;
            auto cornerRadius = data.cornerRadius;

            // Per-corner radii: TL, TR, BR, BL
            const SkVector radii[4] = { { cornerRadius.topLeft, cornerRadius.topLeft },
                                        { cornerRadius.topRight, cornerRadius.topRight },
                                        { cornerRadius.bottomRight, cornerRadius.bottomRight },
                                        { cornerRadius.bottomLeft, cornerRadius.bottomLeft } };

            // Different border widths per side Outer rrect includes the border
            SkRRect outer;
            // const SkVector outerRadii[4] = { { radii[0].fX + thickness.left, radii[0].fY + thickness.top },
            //                                  { radii[1].fX + thickness.right, radii[1].fY + thickness.top },
            //                                  { radii[2].fX + thickness.right, radii[2].fY + thickness.bottom },
            //                                  { radii[3].fX + thickness.left, radii[3].fY + thickness.bottom } };
            outer.setRectRadii( SkRect::MakeXYWH( boundingBox.x, boundingBox.y, boundingBox.width, boundingBox.height ), radii );

            // Inner (content) rrect
            SkRRect inner;
            inner.setRectRadii( SkRect::MakeXYWH( boundingBox.x + thickness.left, boundingBox.y + thickness.top,
                                                  boundingBox.width - thickness.left - thickness.right,
                                                  boundingBox.height - thickness.top - thickness.bottom ),
                                radii );

            SkPaint paint;
            paint.setStroke( false );
            paint.setAntiAlias( true );
            paint.setColor( SkColorSetRGB( color.r, color.g, color.b ) );
            paint.setAlpha( color.a );
            canvas->drawDRRect( outer, inner, paint );
            break;
        }
        case CLAY_RENDER_COMMAND_TYPE_SCISSOR_START:
        {
            canvas->save();
            canvas->clipRect( SkRect::MakeXYWH( boundingBox.x, boundingBox.y, boundingBox.width, boundingBox.height ) );
            break;
        }
        case CLAY_RENDER_COMMAND_TYPE_SCISSOR_END:
        {
            canvas->restore();
            break;
        }
        case CLAY_RENDER_COMMAND_TYPE_IMAGE:
        {
            break;
        }
        case CLAY_RENDER_COMMAND_TYPE_CUSTOM:
        {
            break;
        }
        default:
        {
            // printf( "Error: unhandled render command." );
            exit( 1 );
        }
        }
    }
}
