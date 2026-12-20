
#include "clay.h"
#include "render_skia.h"
#include "clay_types.h"
#include "include/core/SkFontMetrics.h"
#include "include/core/SkFontTypes.h"
#include "include/core/SkScalar.h"
#include "stdlib.h"
#include <iostream>

<<<<<<< HEAD
=======
#include "include/core/SkFont.h"
#include "include/core/SkTypeface.h"
#include <include/core/SkCanvas.h>
>>>>>>> 1b7a5b2 (Text measurements)
#include <include/core/SkRRect.h>
#include <include/core/SkFont.h>

bool Clay_PointIsInsideRect( Clay_Vector2 point, Clay_BoundingBox rect )
{
    return point.x >= rect.x && point.x < rect.x + rect.width && point.y >= rect.y && point.y < rect.y + rect.height;
}

Clay_Dimensions Console_MeasureText( Clay_StringSlice text, Clay_TextElementConfig *config, void *userData )
{
    Clay_Dimensions textSize = { 100 };

    auto  fontSize      = config->fontSize;
    auto  textAlignment = config->textAlignment;
    auto *typeface      = (sk_sp<SkTypeface> *)userData;

    SkFont font( *typeface, fontSize );

    SkRect bounds;
    font.measureText( text.chars, text.length, SkTextEncoding::kUTF8, &bounds );

    // // TODO this function is very wrong, it measures in characters, I have no idea what is the size in pixels
    // float maxTextWidth  = 0.0f;
    // float lineTextWidth = 0;

    // float textHeight = 1;

    // for( int i = 0; i < text.length; ++i )
    // {
    //     if( text.chars[i] == '\n' )
    //     {
    //         maxTextWidth  = maxTextWidth > lineTextWidth ? maxTextWidth : lineTextWidth;
    //         lineTextWidth = 0;
    //         textHeight++;
    //         continue;
    //     }
    //     lineTextWidth++;
    // }

    // maxTextWidth = maxTextWidth > lineTextWidth ? maxTextWidth : lineTextWidth;

    textSize.width  = bounds.width();
    textSize.height = bounds.height();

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

    Clay_BoundingBox scissorBox = fullWindow;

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
            SkScalar      l = font.getMetrics( &metrics );
            canvas->drawString( text.chars, (int)boundingBox.x, (int)boundingBox.y - metrics.fAscent, font, paint );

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
            SkRRect        outer;
            const SkVector outerRadii[4] = { { radii[0].fX + thickness.left, radii[0].fY + thickness.top },
                                             { radii[1].fX + thickness.right, radii[1].fY + thickness.top },
                                             { radii[2].fX + thickness.right, radii[2].fY + thickness.bottom },
                                             { radii[3].fX + thickness.left, radii[3].fY + thickness.bottom } };
            outer.setRectRadii( SkRect::MakeXYWH( boundingBox.x, boundingBox.y, boundingBox.width + thickness.left + thickness.right,
                                                  boundingBox.height + thickness.top + thickness.bottom ),
                                outerRadii );

            // Inner (content) rrect
            SkRRect inner;
            inner.setRectRadii( SkRect::MakeXYWH( thickness.left, thickness.top, boundingBox.width, boundingBox.height ), radii );

            SkPaint paint;
            paint.setAntiAlias( true );
            paint.setColor( SkColorSetRGB( color.r, color.g, color.b ) );
            paint.setAlpha( color.a );
            canvas->drawDRRect( outer, inner, paint );
            break;
        }
        case CLAY_RENDER_COMMAND_TYPE_SCISSOR_START:
        {
            scissorBox = boundingBox;
            break;
        }
        case CLAY_RENDER_COMMAND_TYPE_SCISSOR_END:
        {
            scissorBox = fullWindow;
            break;
        }
        case CLAY_RENDER_COMMAND_TYPE_IMAGE:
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

    // Console_MoveCursor( -1, -1 ); // TODO make the user not be able to write
}
