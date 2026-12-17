
#include "clay.h"

#include "clay_types.h"
#include "stdlib.h"
#include <iostream>

bool Clay_PointIsInsideRect( Clay_Vector2 point, Clay_BoundingBox rect )
{
    return point.x >= rect.x && point.x < rect.x + rect.width && point.y >= rect.y && point.y < rect.y + rect.height;
}

void Console_DrawRectangle( SkCanvas *canvas, int x0, int y0, int width, int height, Clay_Color color, Clay_BoundingBox scissorBox )
{
    SkPaint paint;
    paint.setAntiAlias( true );
    paint.setColor( SkColorSetRGB( color.r, color.g, color.b ) );
    canvas->drawRect( { (float)x0, (float)y0, (float)width, (float)height }, paint );
}

Clay_Dimensions Console_MeasureText( Clay_StringSlice text, Clay_TextElementConfig *config, void *userData )
{
    Clay_Dimensions textSize = { 0 };

    // TODO this function is very wrong, it measures in characters, I have no idea what is the size in pixels
    float maxTextWidth  = 0.0f;
    float lineTextWidth = 0;

    float textHeight = 1;

    for( int i = 0; i < text.length; ++i )
    {
        if( text.chars[i] == '\n' )
        {
            maxTextWidth  = maxTextWidth > lineTextWidth ? maxTextWidth : lineTextWidth;
            lineTextWidth = 0;
            textHeight++;
            continue;
        }
        lineTextWidth++;
    }

    maxTextWidth = maxTextWidth > lineTextWidth ? maxTextWidth : lineTextWidth;

    textSize.width  = maxTextWidth;
    textSize.height = textHeight;

    return textSize;
}

void Clay_Skia_Render( SkCanvas *canvas, SkFont &font, Clay_RenderCommandArray renderCommands, int width, int height )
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
            Clay_RectangleRenderData data = renderCommand->renderData.rectangle;
            Console_DrawRectangle( canvas, (int)boundingBox.x, (int)boundingBox.y, (int)boundingBox.width, (int)boundingBox.height,
                                   data.backgroundColor, scissorBox );
            break;
        }
        case CLAY_RENDER_COMMAND_TYPE_TEXT:
        {
            Clay_TextRenderData data  = renderCommand->renderData.text;
            Clay_StringSlice    text  = data.stringContents;
            auto                color = data.textColor;

            SkPaint paint;
            paint.setAntiAlias( true );
            paint.setColor( SkColorSetRGB( color.r, color.g, color.b ) );
            canvas->drawString( text.chars, (int)boundingBox.x, (int)boundingBox.y, font, paint );

            break;
        }
        case CLAY_RENDER_COMMAND_TYPE_BORDER:
        {
            auto data         = renderCommand->renderData.border;
            auto color        = data.color;
            auto thickness    = data.width;
            auto cornerRadius = data.cornerRadius;

            SkPaint paint;
            paint.setAntiAlias( true );
            paint.setColor( SkColorSetRGB( color.r, color.g, color.b ) );
            canvas->drawRect( { (float)boundingBox.x, (float)boundingBox.y, (float)boundingBox.width, (float)boundingBox.height },
                              paint );
            // Clay_BorderRenderData data = renderCommand->renderData.border;
            // // Left border
            // if( data.width.left > 0 )
            // {
            //     Console_DrawRectangle(
            //         canvas, (int)( boundingBox.x ), (int)( boundingBox.y + data.cornerRadius.topLeft ), (int)data.width.left,
            //         (int)( boundingBox.height - data.cornerRadius.topLeft - data.cornerRadius.bottomLeft ), data.color, scissorBox
            //         );
            // }
            // // Right border
            // if( data.width.right > 0 )
            // {
            //     Console_DrawRectangle( canvas, (int)( boundingBox.x + boundingBox.width - data.width.right ),
            //                            (int)( boundingBox.y + data.cornerRadius.topRight ), (int)data.width.right,
            //                            (int)( boundingBox.height - data.cornerRadius.topRight - data.cornerRadius.bottomRight ),
            //                            data.color, scissorBox );
            // }
            // // Top border
            // if( data.width.top > 0 )
            // {
            //     Console_DrawRectangle( (int)( boundingBox.x + data.cornerRadius.topLeft ), (int)( boundingBox.y ),
            //                            (int)( boundingBox.width - data.cornerRadius.topLeft - data.cornerRadius.topRight ),
            //                            (int)data.width.top, data.color, scissorBox );
            // }
            // // Bottom border
            // if( data.width.bottom > 0 )
            // {
            //     Console_DrawRectangle( (int)( boundingBox.x + data.cornerRadius.bottomLeft ),
            //                            (int)( boundingBox.y + boundingBox.height - data.width.bottom ),
            //                            (int)( boundingBox.width - data.cornerRadius.bottomLeft - data.cornerRadius.bottomRight ),
            //                            (int)data.width.bottom, data.color, scissorBox );
            // }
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
