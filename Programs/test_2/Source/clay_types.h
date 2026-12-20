#pragma once

#include "clay_macros.h"
#include <array>
#include <cstdint>

// Clay_Arena is a memory arena structure that is used by clay to manage its internal allocations.
// Rather than creating it by hand, it's easier to use Clay_CreateArenaWithCapacityAndMemory()
typedef struct Clay_Arena
{
    uintptr_t   nextAllocation;
    size_t capacity;
    char       *memory;
} Clay_Arena;

typedef struct Clay_BoundingBox
{
    float x, y, width, height;
} Clay_BoundingBox;

typedef struct Clay_Dimensions
{
    float width, height;
} Clay_Dimensions;

typedef struct Clay_Vector2
{
    float x, y;
} Clay_Vector2;

// Internally clay conventionally represents colors as 0-255, but interpretation is up to the renderer.
typedef struct Clay_Color
{
    float r, g, b, a;
} Clay_Color;

// Note: Clay_String is not guaranteed to be null terminated. It may be if created from a literal C string,
// but it is also used to represent slices.
typedef struct Clay_String
{
    // Set this boolean to true if the char* data underlying this string will live for the entire lifetime of the program.
    // This will automatically be set for strings created with CLAY_STRING, as the macro requires a string literal.
    bool    isStaticallyAllocated;
    int32_t length;
    // The underlying character memory. Note: this will not be copied and will not extend the lifetime of the underlying memory.
    const char *chars;
} Clay_String;

// Clay_StringSlice is used to represent non owning string slices, and includes
// a baseChars field which points to the string this slice is derived from.
typedef struct Clay_StringSlice
{
    int32_t     length;
    const char *chars;
    const char *baseChars; // The source string / char* that this slice was derived from
} Clay_StringSlice;

typedef struct
{
    Clay_String baseMessage;
    Clay_String dynamicMessage;
} Clay__Warning;

typedef struct
{
    int32_t        capacity;
    int32_t        length;
    Clay__Warning *internalArray;
} Clay__WarningArray;

Clay__WarningArray Clay__WarningArray_Allocate_Arena( int32_t capacity, Clay_Arena *arena );
Clay__Warning     *Clay__WarningArray_Add( Clay__WarningArray *array, Clay__Warning item );
void              *Clay__Array_Allocate_Arena( int32_t capacity, uint32_t itemSize, Clay_Arena *arena );
bool               Clay__Array_RangeCheck( int32_t index, int32_t length );
bool               Clay__Array_AddCapacityCheck( int32_t length, int32_t capacity );

typedef struct
{
    int32_t capacity;
    int32_t length;
    bool   *internalArray;
} Clay__boolArray;
typedef struct
{
    int32_t length;
    bool   *internalArray;
} Clay__boolArraySlice;

bool            bool_DEFAULT = {};
Clay__boolArray Clay__boolArray_Allocate_Arena( int32_t capacity, Clay_Arena *arena );
bool           *Clay__boolArray_Get( Clay__boolArray *array, int32_t index );
bool            Clay__boolArray_GetValue( Clay__boolArray *array, int32_t index );
bool           *Clay__boolArray_GetCheckCapacity( Clay__boolArray *array, int32_t index );
bool           *Clay__boolArray_Add( Clay__boolArray *array, bool item );
bool           *Clay__boolArraySlice_Get( Clay__boolArraySlice *slice, int32_t index );
bool            Clay__boolArray_RemoveSwapback( Clay__boolArray *array, int32_t index );
bool           *Clay__boolArray_Set( Clay__boolArray *array, int32_t index, bool value );
bool           *Clay__boolArray_Set_DontTouchLength( Clay__boolArray *array, int32_t index, bool value );

typedef struct
{
    int32_t  capacity;
    int32_t  length;
    int32_t *internalArray;
} Clay__int32_tArray;
typedef struct
{
    int32_t  length;
    int32_t *internalArray;
} Clay__int32_tArraySlice;

int32_t            int32_t_DEFAULT = {};
Clay__int32_tArray Clay__int32_tArray_Allocate_Arena( int32_t capacity, Clay_Arena *arena );
int32_t           *Clay__int32_tArray_Get( Clay__int32_tArray *array, int32_t index );
int32_t            Clay__int32_tArray_GetValue( Clay__int32_tArray *array, int32_t index );
int32_t           *Clay__int32_tArray_GetCheckCapacity( Clay__int32_tArray *array, int32_t index );
int32_t           *Clay__int32_tArray_Add( Clay__int32_tArray *array, int32_t item );
int32_t           *Clay__int32_tArraySlice_Get( Clay__int32_tArraySlice *slice, int32_t index );
int32_t            Clay__int32_tArray_RemoveSwapback( Clay__int32_tArray *array, int32_t index );
int32_t           *Clay__int32_tArray_Set( Clay__int32_tArray *array, int32_t index, int32_t value );
int32_t           *Clay__int32_tArray_Set_DontTouchLength( Clay__int32_tArray *array, int32_t index, int32_t value );

typedef struct
{
    int32_t capacity;
    int32_t length;
    char   *internalArray;
} Clay__charArray;
typedef struct
{
    int32_t length;
    char   *internalArray;
} Clay__charArraySlice;

char            char_DEFAULT = {};
Clay__charArray Clay__charArray_Allocate_Arena( int32_t capacity, Clay_Arena *arena );
char           *Clay__charArray_Get( Clay__charArray *array, int32_t index );
char            Clay__charArray_GetValue( Clay__charArray *array, int32_t index );
char           *Clay__charArray_GetCheckCapacity( Clay__charArray *array, int32_t index );
char           *Clay__charArray_Add( Clay__charArray *array, char item );
char           *Clay__charArraySlice_Get( Clay__charArraySlice *slice, int32_t index );
char            Clay__charArray_RemoveSwapback( Clay__charArray *array, int32_t index );
char           *Clay__charArray_Set( Clay__charArray *array, int32_t index, char value );
char           *Clay__charArray_Set_DontTouchLength( Clay__charArray *array, int32_t index, char value );

// Primarily created via the CLAY_ID(), CLAY_IDI(), CLAY_ID_LOCAL() and CLAY_IDI_LOCAL() macros.
// Represents a hashed string ID used for identifying and finding specific clay UI elements, required
// by functions such as Clay_PointerOver() and Clay_GetElementData().
typedef struct Clay_ElementId
{
    uint32_t    id;     // The resulting hash generated from the other fields.
    uint32_t    offset; // A numerical offset applied after computing the hash from stringId.
    uint32_t    baseId; // A base hash value to start from, for example the parent element ID is used when calculating CLAY_ID_LOCAL().
    Clay_String stringId; // The string id to hash.
} Clay_ElementId;

// A sized array of Clay_ElementId.
typedef struct
{
    int32_t         capacity;
    int32_t         length;
    Clay_ElementId *internalArray;
} Clay_ElementIdArray;
typedef struct
{
    int32_t         length;
    Clay_ElementId *internalArray;
} Clay_ElementIdArraySlice;
Clay_ElementId      Clay_ElementId_DEFAULT = {};
Clay_ElementIdArray Clay_ElementIdArray_Allocate_Arena( int32_t capacity, Clay_Arena *arena );
Clay_ElementId     *Clay_ElementIdArray_Get( Clay_ElementIdArray *array, int32_t index );
Clay_ElementId      Clay_ElementIdArray_GetValue( Clay_ElementIdArray *array, int32_t index );
Clay_ElementId     *Clay_ElementIdArray_GetCheckCapacity( Clay_ElementIdArray *array, int32_t index );
Clay_ElementId     *Clay_ElementIdArray_Add( Clay_ElementIdArray *array, Clay_ElementId item );
Clay_ElementId     *Clay_ElementIdArraySlice_Get( Clay_ElementIdArraySlice *slice, int32_t index );
Clay_ElementId      Clay_ElementIdArray_RemoveSwapback( Clay_ElementIdArray *array, int32_t index );
Clay_ElementId     *Clay_ElementIdArray_Set( Clay_ElementIdArray *array, int32_t index, Clay_ElementId value );
Clay_ElementId     *Clay_ElementIdArray_Set_DontTouchLength( Clay_ElementIdArray *array, int32_t index, Clay_ElementId value );

typedef struct
{
    int32_t      capacity;
    int32_t      length;
    Clay_String *internalArray;
} Clay__StringArray;
typedef struct
{
    int32_t      length;
    Clay_String *internalArray;
} Clay__StringArraySlice;
Clay_String       Clay_String_DEFAULT = {};
Clay__StringArray Clay__StringArray_Allocate_Arena( int32_t capacity, Clay_Arena *arena );
Clay_String      *Clay__StringArray_Get( Clay__StringArray *array, int32_t index );
Clay_String       Clay__StringArray_GetValue( Clay__StringArray *array, int32_t index );
Clay_String      *Clay__StringArray_GetCheckCapacity( Clay__StringArray *array, int32_t index );
Clay_String      *Clay__StringArray_Add( Clay__StringArray *array, Clay_String item );
Clay_String      *Clay__StringArraySlice_Get( Clay__StringArraySlice *slice, int32_t index );
Clay_String       Clay__StringArray_RemoveSwapback( Clay__StringArray *array, int32_t index );
Clay_String      *Clay__StringArray_Set( Clay__StringArray *array, int32_t index, Clay_String value );
Clay_String      *Clay__StringArray_Set_DontTouchLength( Clay__StringArray *array, int32_t index, Clay_String value );

// Used by renderers to determine specific handling for each render command.
typedef enum : std::uint8_t
{
    // This command type should be skipped.
    CLAY_RENDER_COMMAND_TYPE_NONE,
    // The renderer should draw a solid color rectangle.
    CLAY_RENDER_COMMAND_TYPE_RECTANGLE,
    // The renderer should draw a colored border inset into the bounding box.
    CLAY_RENDER_COMMAND_TYPE_BORDER,
    // The renderer should draw text.
    CLAY_RENDER_COMMAND_TYPE_TEXT,
    // The renderer should draw an image.
    CLAY_RENDER_COMMAND_TYPE_IMAGE,
    // The renderer should begin clipping all future draw commands, only rendering content that falls within the provided
    // boundingBox.
    CLAY_RENDER_COMMAND_TYPE_SCISSOR_START,
    // The renderer should finish any previously active clipping, and begin rendering elements in full again.
    CLAY_RENDER_COMMAND_TYPE_SCISSOR_END,
    // The renderer should begin performing a "color overlay" on all subsequent render commands until disabled again.
    CLAY_RENDER_COMMAND_TYPE_OVERLAY_COLOR_START,
    // The renderer should disable any previously active "color overlay" and render elements with their standard colors again.
    CLAY_RENDER_COMMAND_TYPE_OVERLAY_COLOR_END,
    // The renderer should provide a custom implementation for handling this render command based on its .customData
    CLAY_RENDER_COMMAND_TYPE_CUSTOM,
} Clay_RenderCommandType;

typedef struct Clay_TextRenderData
{
    // A string slice containing the text to be rendered.
    // Note: this is not guaranteed to be null terminated.
    Clay_StringSlice stringContents;
    // Conventionally represented as 0-255 for each channel, but interpretation is up to the renderer.
    Clay_Color textColor;
    // An integer representing the font to use to render this text, transparently passed through from the text declaration.
    uint16_t fontId;
    uint16_t fontSize;
    // Specifies the extra whitespace gap in pixels between each character.
    uint16_t letterSpacing;
    // The height of the bounding box for this line of text.
    uint16_t lineHeight;
} Clay_TextRenderData;

// Controls the "radius", or corner rounding of elements, including rectangles, borders and images.
// The rounding is determined by drawing a circle inset into the element corner by (radius, radius) pixels.
typedef struct Clay_CornerRadius
{
    float topLeft;
    float topRight;
    float bottomLeft;
    float bottomRight;
} Clay_CornerRadius;

// Render command data when commandType == CLAY_RENDER_COMMAND_TYPE_RECTANGLE
typedef struct Clay_RectangleRenderData
{
    // The solid background color to fill this rectangle with. Conventionally represented as 0-255 for each channel, but
    // interpretation is up to the renderer.
    Clay_Color backgroundColor;
    // Controls the "radius", or corner rounding of elements, including rectangles, borders and images.
    // The rounding is determined by drawing a circle inset into the element corner by (radius, radius) pixels.
    Clay_CornerRadius cornerRadius;
} Clay_RectangleRenderData;

// Render command data when commandType == CLAY_RENDER_COMMAND_TYPE_IMAGE
typedef struct Clay_ImageRenderData
{
    // The tint color for this image. Note that the default value is 0,0,0,0 and should likely be interpreted
    // as "untinted".
    // Conventionally represented as 0-255 for each channel, but interpretation is up to the renderer.
    Clay_Color backgroundColor;
    // Controls the "radius", or corner rounding of this image.
    // The rounding is determined by drawing a circle inset into the element corner by (radius, radius) pixels.
    Clay_CornerRadius cornerRadius;
    // A pointer transparently passed through from the original element definition, typically used to represent image data.
    void *imageData;
} Clay_ImageRenderData;

// Render command data when commandType == CLAY_RENDER_COMMAND_TYPE_CUSTOM
typedef struct Clay_CustomRenderData
{
    // Passed through from .backgroundColor in the original element declaration.
    // Conventionally represented as 0-255 for each channel, but interpretation is up to the renderer.
    Clay_Color backgroundColor;
    // Controls the "radius", or corner rounding of this custom element.
    // The rounding is determined by drawing a circle inset into the element corner by (radius, radius) pixels.
    Clay_CornerRadius cornerRadius;
    // A pointer transparently passed through from the original element definition.
    void *customData;
} Clay_CustomRenderData;

// Render command data when commandType == CLAY_RENDER_COMMAND_TYPE_SCISSOR_START || commandType ==
// CLAY_RENDER_COMMAND_TYPE_SCISSOR_END
typedef struct Clay_ClipRenderData
{
    bool horizontal;
    bool vertical;
} Clay_ClipRenderData;

// Render command data when commandType == CLAY_RENDER_COMMAND_TYPE_OVERLAY_COLOR_START || commandType ==
// CLAY_RENDER_COMMAND_TYPE_OVERLAY_COLOR_END
typedef struct Clay_OverlayColorRenderData
{
    Clay_Color color;
} Clay_OverlayColorRenderData;

// Controls the widths of individual element borders.
typedef struct Clay_BorderWidth
{
    uint16_t left;
    uint16_t right;
    uint16_t top;
    uint16_t bottom;
    // Creates borders between each child element, depending on the .layoutDirection.
    // e.g. for LEFT_TO_RIGHT, borders will be vertical lines, and for TOP_TO_BOTTOM borders will be horizontal lines.
    // .betweenChildren borders will result in individual RECTANGLE render commands being generated.
    uint16_t betweenChildren;
} Clay_BorderWidth;

// Render command data when commandType == CLAY_RENDER_COMMAND_TYPE_BORDER
typedef struct Clay_BorderRenderData
{
    // Controls a shared color for all this element's borders.
    // Conventionally represented as 0-255 for each channel, but interpretation is up to the renderer.
    Clay_Color color;
    // Specifies the "radius", or corner rounding of this border element.
    // The rounding is determined by drawing a circle inset into the element corner by (radius, radius) pixels.
    Clay_CornerRadius cornerRadius;
    // Controls individual border side widths.
    Clay_BorderWidth width;
} Clay_BorderRenderData;

// A struct union containing data specific to this command's .commandType
typedef union Clay_RenderData
{
    // Render command data when commandType == CLAY_RENDER_COMMAND_TYPE_RECTANGLE
    Clay_RectangleRenderData rectangle;
    // Render command data when commandType == CLAY_RENDER_COMMAND_TYPE_TEXT
    Clay_TextRenderData text;
    // Render command data when commandType == CLAY_RENDER_COMMAND_TYPE_IMAGE
    Clay_ImageRenderData image;
    // Render command data when commandType == CLAY_RENDER_COMMAND_TYPE_CUSTOM
    Clay_CustomRenderData custom;
    // Render command data when commandType == CLAY_RENDER_COMMAND_TYPE_BORDER
    Clay_BorderRenderData border;
    // Render command data when commandType == CLAY_RENDER_COMMAND_TYPE_SCISSOR_START|END
    Clay_ClipRenderData clip;
    // Render command data when commandType == CLAY_RENDER_COMMAND_TYPE_OVERLAY_COLOR_START|END
    Clay_OverlayColorRenderData overlayColor;
} Clay_RenderData;

typedef struct Clay_RenderCommand
{
    // A rectangular box that fully encloses this UI element, with the position relative to the root of the layout.
    Clay_BoundingBox boundingBox;
    // A struct union containing data specific to this command's commandType.
    Clay_RenderData renderData;
    // A pointer transparently passed through from the original element declaration.
    void *userData;
    // The id of this element, transparently passed through from the original element declaration.
    uint32_t id;
    // The z order required for drawing this command correctly.
    // Note: the render command array is already sorted in ascending order, and will produce correct results if drawn in naive
    // order. This field is intended for use in batching renderers for improved performance.
    int16_t zIndex;
    // Specifies how to handle rendering of this command.
    // CLAY_RENDER_COMMAND_TYPE_RECTANGLE - The renderer should draw a solid color rectangle.
    // CLAY_RENDER_COMMAND_TYPE_BORDER - The renderer should draw a colored border inset into the bounding box.
    // CLAY_RENDER_COMMAND_TYPE_TEXT - The renderer should draw text.
    // CLAY_RENDER_COMMAND_TYPE_IMAGE - The renderer should draw an image.
    // CLAY_RENDER_COMMAND_TYPE_SCISSOR_START - The renderer should begin clipping all future draw commands, only rendering content
    // that falls within the provided boundingBox. CLAY_RENDER_COMMAND_TYPE_SCISSOR_END - The renderer should finish any previously
    // active clipping, and begin rendering elements in full again. CLAY_RENDER_COMMAND_TYPE_CUSTOM - The renderer should provide a
    // custom implementation for handling this render command based on its .customData
    Clay_RenderCommandType commandType;
} Clay_RenderCommand;

// A sized array of render commands.
typedef struct Clay_RenderCommandArray
{
    // The underlying max capacity of the array, not necessarily all initialized.
    int32_t capacity;
    // The number of initialized elements in this array. Used for loops and iteration.
    int32_t length;
    // A pointer to the first element in the internal array.
    Clay_RenderCommand *internalArray;
} Clay_RenderCommandArray;

typedef struct
{
    int32_t             length;
    Clay_RenderCommand *internalArray;
} Clay_RenderCommandArraySlice;
Clay_RenderCommand      Clay_RenderCommand_DEFAULT = {};
Clay_RenderCommandArray Clay_RenderCommandArray_Allocate_Arena( int32_t capacity, Clay_Arena *arena );
Clay_RenderCommand     *Clay_RenderCommandArray_Get( Clay_RenderCommandArray *array, int32_t index );
Clay_RenderCommand      Clay_RenderCommandArray_GetValue( Clay_RenderCommandArray *array, int32_t index );
Clay_RenderCommand     *Clay_RenderCommandArray_GetCheckCapacity( Clay_RenderCommandArray *array, int32_t index );
Clay_RenderCommand     *Clay_RenderCommandArray_Add( Clay_RenderCommandArray *array, Clay_RenderCommand item );
Clay_RenderCommand     *Clay_RenderCommandArraySlice_Get( Clay_RenderCommandArraySlice *slice, int32_t index );
Clay_RenderCommand      Clay_RenderCommandArray_RemoveSwapback( Clay_RenderCommandArray *array, int32_t index );
Clay_RenderCommand     *Clay_RenderCommandArray_Set( Clay_RenderCommandArray *array, int32_t index, Clay_RenderCommand value );
Clay_RenderCommand     *Clay_RenderCommandArray_Set_DontTouchLength( Clay_RenderCommandArray *array, int32_t index,
                                                                     Clay_RenderCommand value );

typedef struct
{
    Clay_Dimensions dimensions;
    Clay_String     line;
} Clay__WrappedTextLine;

typedef struct
{
    int32_t                capacity;
    int32_t                length;
    Clay__WrappedTextLine *internalArray;
} Clay__WrappedTextLineArray;
typedef struct
{
    int32_t                length;
    Clay__WrappedTextLine *internalArray;
} Clay__WrappedTextLineArraySlice;
Clay__WrappedTextLine      Clay__WrappedTextLine_DEFAULT = {};
Clay__WrappedTextLineArray Clay__WrappedTextLineArray_Allocate_Arena( int32_t capacity, Clay_Arena *arena );
Clay__WrappedTextLine     *Clay__WrappedTextLineArray_Get( Clay__WrappedTextLineArray *array, int32_t index );
Clay__WrappedTextLine      Clay__WrappedTextLineArray_GetValue( Clay__WrappedTextLineArray *array, int32_t index );
Clay__WrappedTextLine     *Clay__WrappedTextLineArray_GetCheckCapacity( Clay__WrappedTextLineArray *array, int32_t index );
Clay__WrappedTextLine     *Clay__WrappedTextLineArray_Add( Clay__WrappedTextLineArray *array, Clay__WrappedTextLine item );
Clay__WrappedTextLine     *Clay__WrappedTextLineArraySlice_Get( Clay__WrappedTextLineArraySlice *slice, int32_t index );
Clay__WrappedTextLine      Clay__WrappedTextLineArray_RemoveSwapback( Clay__WrappedTextLineArray *array, int32_t index );
Clay__WrappedTextLine *Clay__WrappedTextLineArray_Set( Clay__WrappedTextLineArray *array, int32_t index, Clay__WrappedTextLine value );
Clay__WrappedTextLine *Clay__WrappedTextLineArray_Set_DontTouchLength( Clay__WrappedTextLineArray *array, int32_t index,
                                                                       Clay__WrappedTextLine value );

// Controls the minimum and maximum size in pixels that this element is allowed to grow or shrink to,
// overriding sizing types such as FIT or GROW.
typedef struct Clay_SizingMinMax
{
    float min; // The smallest final size of the element on this axis will be this value in pixels.
    float max; // The largest final size of the element on this axis will be this value in pixels.
} Clay_SizingMinMax;

// Controls how the element takes up space inside its parent container.
typedef enum : std::uint8_t
{
    // (default) Wraps tightly to the size of the element's contents.
    CLAY__SIZING_TYPE_FIT,
    // Expands along this axis to fill available space in the parent element, sharing it with other GROW elements.
    CLAY__SIZING_TYPE_GROW,
    // Expects 0-1 range. Clamps the axis size to a percent of the parent container's axis size minus padding and child gaps.
    CLAY__SIZING_TYPE_PERCENT,
    // Clamps the axis size to an exact size in pixels.
    CLAY__SIZING_TYPE_FIXED,
} Clay__SizingType;

// Controls the sizing of this element along one axis inside its parent container.
typedef struct Clay_SizingAxis
{
    union
    {
        Clay_SizingMinMax minMax; // Controls the minimum and maximum size in pixels that this element is allowed to grow or shrink
                                  // to, overriding sizing types such as FIT or GROW.
        float percent; // Expects 0-1 range. Clamps the axis size to a percent of the parent container's axis size minus padding
                       // and child gaps.
    } size;
    Clay__SizingType type; // Controls how the element takes up space inside its parent container.
} Clay_SizingAxis;

// Controls the sizing of this element along one axis inside its parent container.
typedef struct Clay_Sizing
{
    Clay_SizingAxis width;  // Controls the width sizing of the element, along the x axis.
    Clay_SizingAxis height; // Controls the height sizing of the element, along the y axis.
} Clay_Sizing;

// Controls "padding" in pixels, which is a gap between the bounding box of this element and where its children
// will be placed.
typedef struct Clay_Padding
{
    std::uint16_t left;
    std::uint16_t right;
    std::uint16_t top;
    std::uint16_t bottom;
} Clay_Padding;

CLAY__WRAPPER_STRUCT( Clay_Padding );

// Controls the direction in which child elements will be automatically laid out.
typedef enum : std::uint8_t
{
    // (Default) Lays out child elements from left to right with increasing x.
    CLAY_LEFT_TO_RIGHT,
    // Lays out child elements from top to bottom with increasing y.
    CLAY_TOP_TO_BOTTOM,
} Clay_LayoutDirection;

// Controls the alignment along the x axis (horizontal) of child elements.
typedef enum : std::uint8_t
{
    // (Default) Aligns child elements to the left hand side of this element, offset by padding.width.left
    CLAY_ALIGN_X_LEFT,
    // Aligns child elements to the right hand side of this element, offset by padding.width.right
    CLAY_ALIGN_X_RIGHT,
    // Aligns child elements horizontally to the center of this element
    CLAY_ALIGN_X_CENTER,
} Clay_LayoutAlignmentX;

// Controls the alignment along the y axis (vertical) of child elements.
typedef enum : std::uint8_t
{
    // (Default) Aligns child elements to the top of this element, offset by padding.width.top
    CLAY_ALIGN_Y_TOP,
    // Aligns child elements to the bottom of this element, offset by padding.width.bottom
    CLAY_ALIGN_Y_BOTTOM,
    // Aligns child elements vertically to the center of this element
    CLAY_ALIGN_Y_CENTER,
} Clay_LayoutAlignmentY;

// Controls how child elements are aligned on each axis.
typedef struct Clay_ChildAlignment
{
    Clay_LayoutAlignmentX x; // Controls alignment of children along the x axis.
    Clay_LayoutAlignmentY y; // Controls alignment of children along the y axis.
} Clay_ChildAlignment;

struct Clay_LayoutConfig
{
    Clay_Sizing
        sizing; // Controls the sizing of this element inside it's parent container, including FIT, GROW, PERCENT and FIXED sizing.
    Clay_Padding padding; // Controls "padding" in pixels, which is a gap between the bounding box of this element and where its
                          // children will be placed.
    uint16_t childGap;    // Controls the gap in pixels between child elements along the layout axis (horizontal gap for
                          // LEFT_TO_RIGHT, vertical gap for TOP_TO_BOTTOM).
    Clay_ChildAlignment  childAlignment;  // Controls how child elements are aligned on each axis.
    Clay_LayoutDirection layoutDirection; // Controls the direction in which child elements will be automatically laid out.
};
CLAY__WRAPPER_STRUCT( Clay_LayoutConfig );

// Controls various settings related to aspect ratio scaling element.
typedef struct Clay_AspectRatioElementConfig
{
    float aspectRatio; // A float representing the target "Aspect ratio" for an element, which is its final width divided by its
                       // final height.
} Clay_AspectRatioElementConfig;
CLAY__WRAPPER_STRUCT( Clay_AspectRatioElementConfig );

// Controls various settings related to image elements.
typedef struct Clay_ImageElementConfig
{
    void *imageData; // A transparent pointer used to pass image data through to the renderer.
} Clay_ImageElementConfig;

CLAY__WRAPPER_STRUCT( Clay_ImageElementConfig );

// Controls where a floating element is offset relative to its parent element.
// Note: see https://github.com/user-attachments/assets/b8c6dfaa-c1b1-41a4-be55-013473e4a6ce for a visual explanation.
typedef enum : std::uint8_t
{
    CLAY_ATTACH_POINT_LEFT_TOP,
    CLAY_ATTACH_POINT_LEFT_CENTER,
    CLAY_ATTACH_POINT_LEFT_BOTTOM,
    CLAY_ATTACH_POINT_CENTER_TOP,
    CLAY_ATTACH_POINT_CENTER_CENTER,
    CLAY_ATTACH_POINT_CENTER_BOTTOM,
    CLAY_ATTACH_POINT_RIGHT_TOP,
    CLAY_ATTACH_POINT_RIGHT_CENTER,
    CLAY_ATTACH_POINT_RIGHT_BOTTOM,
} Clay_FloatingAttachPointType;

// Controls where a floating element is offset relative to its parent element.
typedef struct Clay_FloatingAttachPoints
{
    Clay_FloatingAttachPointType element; // Controls the origin point on a floating element that attaches to its parent.
    Clay_FloatingAttachPointType parent;  // Controls the origin point on the parent element that the floating element attaches to.
} Clay_FloatingAttachPoints;

// Controls how mouse pointer events like hover and click are captured or passed through to elements underneath a floating element.
typedef enum : std::uint8_t
{
    // (default) "Capture" the pointer event and don't allow events like hover and click to pass through to elements underneath.
    CLAY_POINTER_CAPTURE_MODE_CAPTURE,
    //    CLAY_POINTER_CAPTURE_MODE_PARENT, TODO pass pointer through to attached parent
    // Transparently pass through pointer events like hover and click to elements underneath the floating element.
    CLAY_POINTER_CAPTURE_MODE_PASSTHROUGH,
} Clay_PointerCaptureMode;

// Controls which element a floating element is "attached" to (i.e. relative offset from).
typedef enum : std::uint8_t
{
    // (default) Disables floating for this element.
    CLAY_ATTACH_TO_NONE,
    // Attaches this floating element to its parent, positioned based on the .attachPoints and .offset fields.
    CLAY_ATTACH_TO_PARENT,
    // Attaches this floating element to an element with a specific ID, specified with the .parentId field. positioned based on the
    // .attachPoints and .offset fields.
    CLAY_ATTACH_TO_ELEMENT_WITH_ID,
    // Attaches this floating element to the root of the layout, which combined with the .offset field provides functionality
    // similar to "absolute positioning".
    CLAY_ATTACH_TO_ROOT,
} Clay_FloatingAttachToElement;

// Controls whether or not a floating element is clipped to the same clipping rectangle as the element it's attached to.
typedef enum : std::uint8_t
{ // (default) - The floating element does not inherit clipping.
    CLAY_CLIP_TO_NONE,
    // The floating element is clipped to the same clipping rectangle as the element it's attached to.
    CLAY_CLIP_TO_ATTACHED_PARENT
} Clay_FloatingClipToElement;

// Controls various settings related to "floating" elements, which are elements that "float" above other elements, potentially
// overlapping their boundaries, and not affecting the layout of sibling or parent elements.
typedef struct Clay_FloatingElementConfig
{
    // Offsets this floating element by the provided x,y coordinates from its attachPoints.
    Clay_Vector2 offset;
    // Expands the boundaries of the outer floating element without affecting its children.
    Clay_Dimensions expand;
    // When used in conjunction with .attachTo = CLAY_ATTACH_TO_ELEMENT_WITH_ID, attaches this floating element to the element in
    // the hierarchy with the provided ID. Hint: attach the ID to the other element with .id = CLAY_ID("yourId"), and specify the
    // id the same way, with .parentId = CLAY_ID("yourId").id
    uint32_t parentId;
    // Controls the z index of this floating element and all its children. Floating elements are sorted in ascending z order before
    // output. zIndex is also passed to the renderer for all elements contained within this floating element.
    int16_t zIndex;
    // Controls how mouse pointer events like hover and click are captured or passed through to elements underneath / behind a
    // floating element. Enum is of the form CLAY_ATTACH_POINT_foo_bar. See Clay_FloatingAttachPoints for more details. Note: see
    // <img src="https://github.com/user-attachments/assets/b8c6dfaa-c1b1-41a4-be55-013473e4a6ce /> and <img
    // src="https://github.com/user-attachments/assets/ebe75e0d-1904-46b0-982d-418f929d1516 /> for a visual explanation.
    Clay_FloatingAttachPoints attachPoints;
    // Controls how mouse pointer events like hover and click are captured or passed through to elements underneath a floating
    // element. CLAY_POINTER_CAPTURE_MODE_CAPTURE (default) - "Capture" the pointer event and don't allow events like hover and
    // click to pass through to elements underneath. CLAY_POINTER_CAPTURE_MODE_PASSTHROUGH - Transparently pass through pointer
    // events like hover and click to elements underneath the floating element.
    Clay_PointerCaptureMode pointerCaptureMode;
    // Controls which element a floating element is "attached" to (i.e. relative offset from).
    // CLAY_ATTACH_TO_NONE (default) - Disables floating for this element.
    // CLAY_ATTACH_TO_PARENT - Attaches this floating element to its parent, positioned based on the .attachPoints and .offset
    // fields. CLAY_ATTACH_TO_ELEMENT_WITH_ID - Attaches this floating element to an element with a specific ID, specified with the
    // .parentId field. positioned based on the .attachPoints and .offset fields. CLAY_ATTACH_TO_ROOT - Attaches this floating
    // element to the root of the layout, which combined with the .offset field provides functionality similar to "absolute
    // positioning".
    Clay_FloatingAttachToElement attachTo;
    // Controls whether or not a floating element is clipped to the same clipping rectangle as the element it's attached to.
    // CLAY_CLIP_TO_NONE (default) - The floating element does not inherit clipping.
    // CLAY_CLIP_TO_ATTACHED_PARENT - The floating element is clipped to the same clipping rectangle as the element it's attached
    // to.
    Clay_FloatingClipToElement clipTo;
} Clay_FloatingElementConfig;
CLAY__WRAPPER_STRUCT( Clay_FloatingElementConfig );

// Controls various settings related to custom elements.
typedef struct Clay_CustomElementConfig
{
    // A transparent pointer through which you can pass custom data to the renderer.
    // Generates CUSTOM render commands.
    void *customData;
} Clay_CustomElementConfig;
CLAY__WRAPPER_STRUCT( Clay_CustomElementConfig );

// Controls the axis on which an element switches to "scrolling", which clips the contents and allows scrolling in that direction.
typedef struct Clay_ClipElementConfig
{
    bool         horizontal;  // Clip overflowing elements on the X axis.
    bool         vertical;    // Clip overflowing elements on the Y axis.
    Clay_Vector2 childOffset; // Offsets the x,y positions of all child elements. Used primarily for scrolling containers.
} Clay_ClipElementConfig;
CLAY__WRAPPER_STRUCT( Clay_ClipElementConfig );

// Controls settings related to element borders.
typedef struct Clay_BorderElementConfig
{
    Clay_Color color; // Controls the color of all borders with width > 0. Conventionally represented as 0-255, but interpretation
                      // is up to the renderer.
    Clay_BorderWidth width; // Controls the widths of individual borders. At least one of these should be > 0 for a BORDER render
                            // command to be generated.
} Clay_BorderElementConfig;
CLAY__WRAPPER_STRUCT( Clay_BorderElementConfig );

typedef struct
{
    Clay_BoundingBox boundingBox;
    Clay_Color       backgroundColor;
    Clay_Color       overlayColor;
    Clay_Color       borderColor;
    Clay_BorderWidth borderWidth;
} Clay_TransitionData;

typedef enum
{
    CLAY_TRANSITION_STATE_IDLE,
    CLAY_TRANSITION_STATE_ENTERING,
    CLAY_TRANSITION_STATE_TRANSITIONING,
    CLAY_TRANSITION_STATE_EXITING,
} Clay_TransitionState;

typedef enum
{
    CLAY_TRANSITION_PROPERTY_NONE             = 0,
    CLAY_TRANSITION_PROPERTY_X                = 1,
    CLAY_TRANSITION_PROPERTY_Y                = 2,
    CLAY_TRANSITION_PROPERTY_POSITION         = CLAY_TRANSITION_PROPERTY_X | CLAY_TRANSITION_PROPERTY_Y,
    CLAY_TRANSITION_PROPERTY_WIDTH            = 4,
    CLAY_TRANSITION_PROPERTY_HEIGHT           = 8,
    CLAY_TRANSITION_PROPERTY_DIMENSIONS       = CLAY_TRANSITION_PROPERTY_WIDTH | CLAY_TRANSITION_PROPERTY_HEIGHT,
    CLAY_TRANSITION_PROPERTY_BOUNDING_BOX     = CLAY_TRANSITION_PROPERTY_POSITION | CLAY_TRANSITION_PROPERTY_DIMENSIONS,
    CLAY_TRANSITION_PROPERTY_BACKGROUND_COLOR = 16,
    CLAY_TRANSITION_PROPERTY_OVERLAY_COLOR    = 32,
    CLAY_TRANSITION_PROPERTY_CORNER_RADIUS    = 64,
    CLAY_TRANSITION_PROPERTY_BORDER_COLOR     = 128,
    CLAY_TRANSITION_PROPERTY_BORDER_WIDTH     = 256,
    CLAY_TRANSITION_PROPERTY_BORDER           = CLAY_TRANSITION_PROPERTY_BORDER_COLOR | CLAY_TRANSITION_PROPERTY_BORDER_WIDTH
} Clay_TransitionProperty;

typedef struct
{
    Clay_TransitionState    transitionState;
    Clay_TransitionData     initial;
    Clay_TransitionData    *current;
    Clay_TransitionData     target;
    float                   elapsedTime;
    float                   duration;
    Clay_TransitionProperty properties;
} Clay_TransitionCallbackArguments;

typedef enum : std::uint8_t
{
    CLAY_TRANSITION_ENTER_SKIP_ON_FIRST_PARENT_FRAME,
    CLAY_TRANSITION_ENTER_TRIGGER_ON_FIRST_PARENT_FRAME,
} Clay_TransitionEnterTriggerType;

typedef enum : std::uint8_t
{
    CLAY_TRANSITION_EXIT_SKIP_WHEN_PARENT_EXITS,
    CLAY_TRANSITION_EXIT_TRIGGER_WHEN_PARENT_EXITS,
} Clay_TransitionExitTriggerType;

typedef enum : std::uint8_t
{
    CLAY_TRANSITION_DISABLE_INTERACTIONS_WHILE_TRANSITIONING_POSITION,
    CLAY_TRANSITION_ALLOW_INTERACTIONS_WHILE_TRANSITIONING_POSITION,
} Clay_TransitionInteractionHandlingType;

typedef enum : std::uint8_t
{
    CLAY_EXIT_TRANSITION_ORDERING_UNDERNEATH_SIBLINGS,
    CLAY_EXIT_TRANSITION_ORDERING_NATURAL_ORDER,
    CLAY_EXIT_TRANSITION_ORDERING_ABOVE_SIBLINGS,
} Clay_ExitTransitionSiblingOrdering;

// Controls settings related to transitions
typedef struct Clay_TransitionElementConfig
{
    bool ( *handler )( Clay_TransitionCallbackArguments arguments );
    float                                  duration;
    Clay_TransitionProperty                properties;
    Clay_TransitionInteractionHandlingType interactionHandling;
    struct
    {
        Clay_TransitionData ( *setInitialState )( Clay_TransitionData targetState, Clay_TransitionProperty properties );
        Clay_TransitionEnterTriggerType trigger;
    } enter;
    struct
    {
        Clay_TransitionData ( *setFinalState )( Clay_TransitionData initialState, Clay_TransitionProperty properties );
        Clay_TransitionExitTriggerType     trigger;
        Clay_ExitTransitionSiblingOrdering siblingOrdering;
    } exit;
} Clay_TransitionElementConfig;

CLAY__WRAPPER_STRUCT( Clay_TransitionElementConfig );

typedef struct Clay_ElementDeclaration
{
    // Controls various settings that affect the size and position of an element, as well as the sizes and positions of any child
    // elements.
    Clay_LayoutConfig layout;

    // Controls the background color of the resulting element. By convention specified as 0-255, but interpretation is up to the
    // renderer. If no other config is specified, .backgroundColor will generate a RECTANGLE render command, otherwise it will be
    // passed as a property to IMAGE or CUSTOM render commands.
    Clay_Color backgroundColor;

    // Perform an image editing style "Color Overlay" on this element and all its children, equivalent to
    // glsl mix(elementColor, overlayColor.rgb, overlayColor.a)
    Clay_Color overlayColor;

    // Controls the "radius", or corner rounding of elements, including rectangles, borders and images.
    Clay_CornerRadius cornerRadius;

    // Controls settings related to aspect ratio scaling.
    Clay_AspectRatioElementConfig aspectRatio;

    // Controls settings related to image elements.
    Clay_ImageElementConfig image;

    // Controls whether and how an element "floats", which means it layers over the top of other elements in z order, and doesn't
    // affect the position and size of siblings or parent elements. Note: in order to activate floating, .floating.attachTo must be
    // set to something other than the default value.
    Clay_FloatingElementConfig floating;

    // Used to create CUSTOM render commands, usually to render element types not supported by Clay.
    Clay_CustomElementConfig custom;

    // Controls whether an element should clip its contents, as well as providing child x,y offset configuration for scrolling.
    Clay_ClipElementConfig clip;

    // Controls settings related to element borders, and will generate BORDER render commands.
    Clay_BorderElementConfig     border;
    Clay_TransitionElementConfig transition;

    // A pointer that will be transparently passed through to resulting render commands.
    void *userData;
} Clay_ElementDeclaration;
CLAY__WRAPPER_STRUCT( Clay_ElementDeclaration );

// Controls how text "wraps", that is how it is broken into multiple lines when there is insufficient horizontal space.
typedef enum : std::uint8_t
{
    // (default) breaks on whitespace characters.
    CLAY_TEXT_WRAP_WORDS,
    // Don't break on space characters, only on newlines.
    CLAY_TEXT_WRAP_NEWLINES,
    // Disable text wrapping entirely.
    CLAY_TEXT_WRAP_NONE,
} Clay_TextElementConfigWrapMode;

// Controls how wrapped lines of text are horizontally aligned within the outer text bounding box.
typedef enum : std::uint8_t
{
    // (default) Horizontally aligns wrapped lines of text to the left hand side of their bounding box.
    CLAY_TEXT_ALIGN_LEFT,
    // Horizontally aligns wrapped lines of text to the center of their bounding box.
    CLAY_TEXT_ALIGN_CENTER,
    // Horizontally aligns wrapped lines of text to the right hand side of their bounding box.
    CLAY_TEXT_ALIGN_RIGHT,
} Clay_TextAlignment;

// Controls various functionality related to text elements.
typedef struct Clay_TextElementConfig
{
    // A pointer that will be transparently passed through to the resulting render command.
    void *userData;
    // The RGBA color of the font to render, conventionally specified as 0-255.
    Clay_Color textColor;
    // An integer transparently passed to Clay_MeasureText to identify the font to use.
    // The debug view will pass fontId = 0 for its internal text.
    uint16_t fontId;
    // Controls the size of the font. Handled by the function provided to Clay_MeasureText.
    uint16_t fontSize;
    // Controls extra horizontal spacing between characters. Handled by the function provided to Clay_MeasureText.
    uint16_t letterSpacing;
    // Controls additional vertical space between wrapped lines of text.
    uint16_t lineHeight;
    // Controls how text "wraps", that is how it is broken into multiple lines when there is insufficient horizontal space.
    // CLAY_TEXT_WRAP_WORDS (default) breaks on whitespace characters.
    // CLAY_TEXT_WRAP_NEWLINES doesn't break on space characters, only on newlines.
    // CLAY_TEXT_WRAP_NONE disables wrapping entirely.
    Clay_TextElementConfigWrapMode wrapMode;
    // Controls how wrapped lines of text are horizontally aligned within the outer text bounding box.
    // CLAY_TEXT_ALIGN_LEFT (default) - Horizontally aligns wrapped lines of text to the left hand side of their bounding box.
    // CLAY_TEXT_ALIGN_CENTER - Horizontally aligns wrapped lines of text to the center of their bounding box.
    // CLAY_TEXT_ALIGN_RIGHT - Horizontally aligns wrapped lines of text to the right hand side of their bounding box.
    Clay_TextAlignment textAlignment;
} Clay_TextElementConfig;

CLAY__WRAPPER_STRUCT( Clay_TextElementConfig );

typedef struct
{
    int32_t *elements;
    uint16_t length;
} Clay__LayoutElementChildren;

typedef struct
{
    Clay_String                     text;
    Clay_Dimensions                 preferredDimensions;
    Clay__WrappedTextLineArraySlice wrappedLines;
} Clay__TextElementData;

typedef struct Clay_LayoutElement
{
    Clay__LayoutElementChildren children;
    Clay_Dimensions             dimensions;
    Clay_Dimensions             minDimensions;
    union
    {
        Clay_ElementDeclaration config;
        struct
        {
            Clay_TextElementConfig textConfig;
            Clay__TextElementData  textElementData;
        };
    };
    uint32_t id;
    uint16_t floatingChildrenCount;
    bool     isTextElement;
    // True if the element is currently in an exit transition, and is "synthetic"
    // i.e. data was retained from previous frames
    bool exiting;
} Clay_LayoutElement;
typedef struct
{
    int32_t             capacity;
    int32_t             length;
    Clay_LayoutElement *internalArray;
} Clay_LayoutElementArray;
typedef struct
{
    int32_t             length;
    Clay_LayoutElement *internalArray;
} Clay_LayoutElementArraySlice;
Clay_LayoutElement      Clay_LayoutElement_DEFAULT = {};
Clay_LayoutElementArray Clay_LayoutElementArray_Allocate_Arena( int32_t capacity, Clay_Arena *arena );
Clay_LayoutElement     *Clay_LayoutElementArray_Get( Clay_LayoutElementArray *array, int32_t index );
Clay_LayoutElement      Clay_LayoutElementArray_GetValue( Clay_LayoutElementArray *array, int32_t index );
Clay_LayoutElement     *Clay_LayoutElementArray_GetCheckCapacity( Clay_LayoutElementArray *array, int32_t index );
Clay_LayoutElement     *Clay_LayoutElementArray_Add( Clay_LayoutElementArray *array, Clay_LayoutElement item );
Clay_LayoutElement     *Clay_LayoutElementArraySlice_Get( Clay_LayoutElementArraySlice *slice, int32_t index );
Clay_LayoutElement      Clay_LayoutElementArray_RemoveSwapback( Clay_LayoutElementArray *array, int32_t index );
Clay_LayoutElement     *Clay_LayoutElementArray_Set( Clay_LayoutElementArray *array, int32_t index, Clay_LayoutElement value );
Clay_LayoutElement     *Clay_LayoutElementArray_Set_DontTouchLength( Clay_LayoutElementArray *array, int32_t index,
                                                                     Clay_LayoutElement value );

typedef struct
{
    Clay_LayoutElement *layoutElement;
    Clay_Vector2        position;
    Clay_Vector2        nextChildOffset;
    bool                parentMovedThisFramed; // Used to relativise transitions
} Clay__LayoutElementTreeNode;
typedef struct
{
    int32_t                      capacity;
    int32_t                      length;
    Clay__LayoutElementTreeNode *internalArray;
} Clay__LayoutElementTreeNodeArray;
typedef struct
{
    int32_t                      length;
    Clay__LayoutElementTreeNode *internalArray;
} Clay__LayoutElementTreeNodeArraySlice;
Clay__LayoutElementTreeNode      Clay__LayoutElementTreeNode_DEFAULT = {};
Clay__LayoutElementTreeNodeArray Clay__LayoutElementTreeNodeArray_Allocate_Arena( int32_t capacity, Clay_Arena *arena );
Clay__LayoutElementTreeNode     *Clay__LayoutElementTreeNodeArray_Get( Clay__LayoutElementTreeNodeArray *array, int32_t index );
Clay__LayoutElementTreeNode      Clay__LayoutElementTreeNodeArray_GetValue( Clay__LayoutElementTreeNodeArray *array, int32_t index );
Clay__LayoutElementTreeNode     *Clay__LayoutElementTreeNodeArray_GetCheckCapacity( Clay__LayoutElementTreeNodeArray *array,
                                                                                    int32_t                           index );
Clay__LayoutElementTreeNode     *Clay__LayoutElementTreeNodeArray_Add( Clay__LayoutElementTreeNodeArray *array,
                                                                       Clay__LayoutElementTreeNode       item );
Clay__LayoutElementTreeNode *Clay__LayoutElementTreeNodeArraySlice_Get( Clay__LayoutElementTreeNodeArraySlice *slice, int32_t index );
Clay__LayoutElementTreeNode  Clay__LayoutElementTreeNodeArray_RemoveSwapback( Clay__LayoutElementTreeNodeArray *array, int32_t index );
Clay__LayoutElementTreeNode *Clay__LayoutElementTreeNodeArray_Set( Clay__LayoutElementTreeNodeArray *array, int32_t index,
                                                                   Clay__LayoutElementTreeNode value );
Clay__LayoutElementTreeNode *Clay__LayoutElementTreeNodeArray_Set_DontTouchLength( Clay__LayoutElementTreeNodeArray *array,
                                                                                   int32_t index, Clay__LayoutElementTreeNode value );

typedef struct
{
    int32_t      layoutElementIndex;
    uint32_t     parentId;      // This can be zero in the case of the root layout tree
    uint32_t     clipElementId; // This can be zero if there is no clip element
    int16_t      zIndex;
    Clay_Vector2 pointerOffset; // Only used when scroll containers are managed externally
} Clay__LayoutElementTreeRoot;
typedef struct
{
    int32_t                      capacity;
    int32_t                      length;
    Clay__LayoutElementTreeRoot *internalArray;
} Clay__LayoutElementTreeRootArray;
typedef struct
{
    int32_t                      length;
    Clay__LayoutElementTreeRoot *internalArray;
} Clay__LayoutElementTreeRootArraySlice;
Clay__LayoutElementTreeRoot      Clay__LayoutElementTreeRoot_DEFAULT = {};
Clay__LayoutElementTreeRootArray Clay__LayoutElementTreeRootArray_Allocate_Arena( int32_t capacity, Clay_Arena *arena );
Clay__LayoutElementTreeRoot     *Clay__LayoutElementTreeRootArray_Get( Clay__LayoutElementTreeRootArray *array, int32_t index );
Clay__LayoutElementTreeRoot      Clay__LayoutElementTreeRootArray_GetValue( Clay__LayoutElementTreeRootArray *array, int32_t index );
Clay__LayoutElementTreeRoot     *Clay__LayoutElementTreeRootArray_GetCheckCapacity( Clay__LayoutElementTreeRootArray *array,
                                                                                    int32_t                           index );
Clay__LayoutElementTreeRoot     *Clay__LayoutElementTreeRootArray_Add( Clay__LayoutElementTreeRootArray *array,
                                                                       Clay__LayoutElementTreeRoot       item );
Clay__LayoutElementTreeRoot *Clay__LayoutElementTreeRootArraySlice_Get( Clay__LayoutElementTreeRootArraySlice *slice, int32_t index );
Clay__LayoutElementTreeRoot  Clay__LayoutElementTreeRootArray_RemoveSwapback( Clay__LayoutElementTreeRootArray *array, int32_t index );
Clay__LayoutElementTreeRoot *Clay__LayoutElementTreeRootArray_Set( Clay__LayoutElementTreeRootArray *array, int32_t index,
                                                                   Clay__LayoutElementTreeRoot value );
Clay__LayoutElementTreeRoot *Clay__LayoutElementTreeRootArray_Set_DontTouchLength( Clay__LayoutElementTreeRootArray *array,
                                                                                   int32_t index, Clay__LayoutElementTreeRoot value );

// Represents the type of error clay encountered while computing layout.
typedef enum : std::uint8_t
{
    // A text measurement function wasn't provided using Clay_SetMeasureTextFunction(), or the provided function was null.
    CLAY_ERROR_TYPE_TEXT_MEASUREMENT_FUNCTION_NOT_PROVIDED,
    // Clay attempted to allocate its internal data structures but ran out of space.
    // The arena passed to Clay_Initialize was created with a capacity smaller than that required by Clay_MinMemorySize().
    CLAY_ERROR_TYPE_ARENA_CAPACITY_EXCEEDED,
    // Clay ran out of capacity in its internal array for storing elements. This limit can be increased with
    // Clay_SetMaxElementCount().
    CLAY_ERROR_TYPE_ELEMENTS_CAPACITY_EXCEEDED,
    // Clay ran out of capacity in its internal array for storing elements. This limit can be increased with
    // Clay_SetMaxMeasureTextCacheWordCount().
    CLAY_ERROR_TYPE_TEXT_MEASUREMENT_CAPACITY_EXCEEDED,
    // Two elements were declared with exactly the same ID within one layout.
    CLAY_ERROR_TYPE_DUPLICATE_ID,
    // A floating element was declared using CLAY_ATTACH_TO_ELEMENT_ID and either an invalid .parentId was provided or no element
    // with the provided .parentId was found.
    CLAY_ERROR_TYPE_FLOATING_CONTAINER_PARENT_NOT_FOUND,
    // An element was declared that using CLAY_SIZING_PERCENT but the percentage value was over 1. Percentage values are expected
    // to be in the 0-1 range.
    CLAY_ERROR_TYPE_PERCENTAGE_OVER_1,
    // Clay encountered an internal error. It would be wonderful if you could report this so we can fix it!
    CLAY_ERROR_TYPE_INTERNAL_ERROR,
    // Clay__OpenElement was called more times than Clay__CloseElement, so there were still remaining open elements when the layout
    // ended.
    CLAY_ERROR_TYPE_UNBALANCED_OPEN_CLOSE,
    CLAY_ERROR_TYPE_HASH_MAP_CAPACITY_EXCEEDED
} Clay_ErrorType;

// Data to identify the error that clay has encountered.
typedef struct Clay_ErrorData
{
    // Represents the type of error clay encountered while computing layout.
    // CLAY_ERROR_TYPE_TEXT_MEASUREMENT_FUNCTION_NOT_PROVIDED - A text measurement function wasn't provided using
    // Clay_SetMeasureTextFunction(), or the provided function was null. CLAY_ERROR_TYPE_ARENA_CAPACITY_EXCEEDED - Clay attempted
    // to allocate its internal data structures but ran out of space. The arena passed to Clay_Initialize was created with a
    // capacity smaller than that required by Clay_MinMemorySize(). CLAY_ERROR_TYPE_ELEMENTS_CAPACITY_EXCEEDED - Clay ran out of
    // capacity in its internal array for storing elements. This limit can be increased with Clay_SetMaxElementCount().
    // CLAY_ERROR_TYPE_TEXT_MEASUREMENT_CAPACITY_EXCEEDED - Clay ran out of capacity in its internal array for storing elements.
    // This limit can be increased with Clay_SetMaxMeasureTextCacheWordCount(). CLAY_ERROR_TYPE_DUPLICATE_ID - Two elements were
    // declared with exactly the same ID within one layout. CLAY_ERROR_TYPE_FLOATING_CONTAINER_PARENT_NOT_FOUND - A floating
    // element was declared using CLAY_ATTACH_TO_ELEMENT_ID and either an invalid .parentId was provided or no element with the
    // provided .parentId was found. CLAY_ERROR_TYPE_PERCENTAGE_OVER_1 - An element was declared that using CLAY_SIZING_PERCENT but
    // the percentage value was over 1. Percentage values are expected to be in the 0-1 range. CLAY_ERROR_TYPE_INTERNAL_ERROR -
    // Clay encountered an internal error. It would be wonderful if you could report this so we can fix it!
    // CLAY_ERROR_TYPE_UNBALANCED_OPEN_CLOSE - Clay__OpenElement was called more times than Clay__CloseElement, so there were still
    // remaining open elements when the layout ended. CLAY_ERROR_TYPE_HASH_MAP_CAPACITY_EXCEEDED - Clay ran out of capacity in its
    // internal hash map for storing element IDs -> elements. This limit can be increased with Clay_SetMaxElementCount().
    Clay_ErrorType errorType;
    // A string containing human-readable error text that explains the error in more detail.
    Clay_String errorText;
    // A transparent pointer passed through from when the error handler was first provided.
    void *userData;
} Clay_ErrorData;

// A wrapper struct around Clay's error handler function.
typedef struct
{
    // A user provided function to call when Clay encounters an error during layout.
    void ( *errorHandlerFunction )( Clay_ErrorData errorText );
    // A pointer that will be transparently passed through to the error handler when it is called.
    void *userData;
} Clay_ErrorHandler;

typedef struct
{
    bool maxElementsExceeded;
    bool maxRenderCommandsExceeded;
    bool maxTextMeasureCacheExceeded;
    bool textMeasurementFunctionNotSet;
    bool hashMapCapacityExceeded;
} Clay_BooleanWarnings;

// Represents the current state of interaction with clay this frame.
typedef enum : std::uint8_t
{
    // A left mouse click, or touch occurred this frame.
    CLAY_POINTER_DATA_PRESSED_THIS_FRAME,
    // The left mouse button click or touch happened at some point in the past, and is still currently held down this frame.
    CLAY_POINTER_DATA_PRESSED,
    // The left mouse button click or touch was released this frame.
    CLAY_POINTER_DATA_RELEASED_THIS_FRAME,
    // The left mouse button click or touch is not currently down / was released at some point in the past.
    CLAY_POINTER_DATA_RELEASED,
} Clay_PointerDataInteractionState;

// Information on the current state of pointer interactions this frame.
typedef struct Clay_PointerData
{
    // The position of the mouse / touch / pointer relative to the root of the layout.
    Clay_Vector2 position;
    // Represents the current state of interaction with clay this frame.
    // CLAY_POINTER_DATA_PRESSED_THIS_FRAME - A left mouse click, or touch occurred this frame.
    // CLAY_POINTER_DATA_PRESSED - The left mouse button click or touch happened at some point in the past, and is still currently
    // held down this frame. CLAY_POINTER_DATA_RELEASED_THIS_FRAME - The left mouse button click or touch was released this frame.
    // CLAY_POINTER_DATA_RELEASED - The left mouse button click or touch is not currently down / was released at some point in the
    // past.
    Clay_PointerDataInteractionState state;
} Clay_PointerData;

typedef struct
{ // todo get this struct into a single cache line
    Clay_BoundingBox    boundingBox;
    Clay_ElementId      elementId;
    Clay_LayoutElement *layoutElement;
    void ( *onHoverFunction )( Clay_ElementId elementId, Clay_PointerData pointerInfo, void *userData );
    void    *hoverFunctionUserData;
    int32_t  nextIndex;
    uint32_t generation;
    bool     appearedThisFrame;
    struct
    {
        bool collision;
        bool collapsed;
    } debugData;
} Clay_LayoutElementHashMapItem;
typedef struct
{
    int32_t                        capacity;
    int32_t                        length;
    Clay_LayoutElementHashMapItem *internalArray;
} Clay__LayoutElementHashMapItemArray;
typedef struct
{
    int32_t                        length;
    Clay_LayoutElementHashMapItem *internalArray;
} Clay__LayoutElementHashMapItemArraySlice;
Clay_LayoutElementHashMapItem       Clay_LayoutElementHashMapItem_DEFAULT = {};
Clay__LayoutElementHashMapItemArray Clay__LayoutElementHashMapItemArray_Allocate_Arena( int32_t capacity, Clay_Arena *arena );
Clay_LayoutElementHashMapItem *Clay__LayoutElementHashMapItemArray_Get( Clay__LayoutElementHashMapItemArray *array, int32_t index );
Clay_LayoutElementHashMapItem  Clay__LayoutElementHashMapItemArray_GetValue( Clay__LayoutElementHashMapItemArray *array,
                                                                             int32_t                              index );
Clay_LayoutElementHashMapItem *Clay__LayoutElementHashMapItemArray_GetCheckCapacity( Clay__LayoutElementHashMapItemArray *array,
                                                                                     int32_t                              index );
Clay_LayoutElementHashMapItem *Clay__LayoutElementHashMapItemArray_Add( Clay__LayoutElementHashMapItemArray *array,
                                                                        Clay_LayoutElementHashMapItem        item );
Clay_LayoutElementHashMapItem *Clay__LayoutElementHashMapItemArraySlice_Get( Clay__LayoutElementHashMapItemArraySlice *slice,
                                                                             int32_t                                   index );
Clay_LayoutElementHashMapItem  Clay__LayoutElementHashMapItemArray_RemoveSwapback( Clay__LayoutElementHashMapItemArray *array,
                                                                                   int32_t                              index );
Clay_LayoutElementHashMapItem *Clay__LayoutElementHashMapItemArray_Set( Clay__LayoutElementHashMapItemArray *array, int32_t index,
                                                                        Clay_LayoutElementHashMapItem value );
Clay_LayoutElementHashMapItem *Clay__LayoutElementHashMapItemArray_Set_DontTouchLength( Clay__LayoutElementHashMapItemArray *array,
                                                                                        int32_t                              index,
                                                                                        Clay_LayoutElementHashMapItem        value );

typedef struct
{
    int32_t startOffset;
    int32_t length;
    float   width;
    int32_t next;
} Clay__MeasuredWord;
typedef struct
{
    int32_t             capacity;
    int32_t             length;
    Clay__MeasuredWord *internalArray;
} Clay__MeasuredWordArray;
typedef struct
{
    int32_t             length;
    Clay__MeasuredWord *internalArray;
} Clay__MeasuredWordArraySlice;
Clay__MeasuredWord      Clay__MeasuredWord_DEFAULT = {};
Clay__MeasuredWordArray Clay__MeasuredWordArray_Allocate_Arena( int32_t capacity, Clay_Arena *arena );
Clay__MeasuredWord     *Clay__MeasuredWordArray_Get( Clay__MeasuredWordArray *array, int32_t index );
Clay__MeasuredWord      Clay__MeasuredWordArray_GetValue( Clay__MeasuredWordArray *array, int32_t index );
Clay__MeasuredWord     *Clay__MeasuredWordArray_GetCheckCapacity( Clay__MeasuredWordArray *array, int32_t index );
Clay__MeasuredWord     *Clay__MeasuredWordArray_Add( Clay__MeasuredWordArray *array, Clay__MeasuredWord item );
Clay__MeasuredWord     *Clay__MeasuredWordArraySlice_Get( Clay__MeasuredWordArraySlice *slice, int32_t index );
Clay__MeasuredWord      Clay__MeasuredWordArray_RemoveSwapback( Clay__MeasuredWordArray *array, int32_t index );
Clay__MeasuredWord     *Clay__MeasuredWordArray_Set( Clay__MeasuredWordArray *array, int32_t index, Clay__MeasuredWord value );
Clay__MeasuredWord     *Clay__MeasuredWordArray_Set_DontTouchLength( Clay__MeasuredWordArray *array, int32_t index,
                                                                     Clay__MeasuredWord value );

typedef struct
{
    Clay_Dimensions unwrappedDimensions;
    int32_t         measuredWordsStartIndex;
    float           minWidth;
    bool            containsNewlines;
    // Hash map data
    uint32_t id;
    int32_t  nextIndex;
    uint32_t generation;
} Clay__MeasureTextCacheItem;
typedef struct
{
    int32_t                     capacity;
    int32_t                     length;
    Clay__MeasureTextCacheItem *internalArray;
} Clay__MeasureTextCacheItemArray;
typedef struct
{
    int32_t                     length;
    Clay__MeasureTextCacheItem *internalArray;
} Clay__MeasureTextCacheItemArraySlice;
Clay__MeasureTextCacheItem      Clay__MeasureTextCacheItem_DEFAULT = {};
Clay__MeasureTextCacheItemArray Clay__MeasureTextCacheItemArray_Allocate_Arena( int32_t capacity, Clay_Arena *arena );
Clay__MeasureTextCacheItem     *Clay__MeasureTextCacheItemArray_Get( Clay__MeasureTextCacheItemArray *array, int32_t index );
Clay__MeasureTextCacheItem      Clay__MeasureTextCacheItemArray_GetValue( Clay__MeasureTextCacheItemArray *array, int32_t index );
Clay__MeasureTextCacheItem *Clay__MeasureTextCacheItemArray_GetCheckCapacity( Clay__MeasureTextCacheItemArray *array, int32_t index );
Clay__MeasureTextCacheItem *Clay__MeasureTextCacheItemArray_Add( Clay__MeasureTextCacheItemArray *array,
                                                                 Clay__MeasureTextCacheItem       item );
Clay__MeasureTextCacheItem *Clay__MeasureTextCacheItemArraySlice_Get( Clay__MeasureTextCacheItemArraySlice *slice, int32_t index );
Clay__MeasureTextCacheItem  Clay__MeasureTextCacheItemArray_RemoveSwapback( Clay__MeasureTextCacheItemArray *array, int32_t index );
Clay__MeasureTextCacheItem *Clay__MeasureTextCacheItemArray_Set( Clay__MeasureTextCacheItemArray *array, int32_t index,
                                                                 Clay__MeasureTextCacheItem value );
Clay__MeasureTextCacheItem *Clay__MeasureTextCacheItemArray_Set_DontTouchLength( Clay__MeasureTextCacheItemArray *array, int32_t index,
                                                                                 Clay__MeasureTextCacheItem value );

typedef struct
{
    Clay_LayoutElement *layoutElement;
    Clay_BoundingBox    boundingBox;
    Clay_Dimensions     contentSize;
    Clay_Vector2        scrollOrigin;
    Clay_Vector2        pointerOrigin;
    Clay_Vector2        scrollMomentum;
    Clay_Vector2        scrollPosition;
    Clay_Vector2        previousDelta;
    float               momentumTime;
    uint32_t            elementId;
    bool                openThisFrame;
    bool                pointerScrollActive;
} Clay__ScrollContainerDataInternal;
typedef struct
{
    int32_t                            capacity;
    int32_t                            length;
    Clay__ScrollContainerDataInternal *internalArray;
} Clay__ScrollContainerDataInternalArray;
typedef struct
{
    int32_t                            length;
    Clay__ScrollContainerDataInternal *internalArray;
} Clay__ScrollContainerDataInternalArraySlice;
Clay__ScrollContainerDataInternal      Clay__ScrollContainerDataInternal_DEFAULT = {};
Clay__ScrollContainerDataInternalArray Clay__ScrollContainerDataInternalArray_Allocate_Arena( int32_t capacity, Clay_Arena *arena );
Clay__ScrollContainerDataInternal     *Clay__ScrollContainerDataInternalArray_Get( Clay__ScrollContainerDataInternalArray *array,
                                                                                   int32_t                                 index );
Clay__ScrollContainerDataInternal      Clay__ScrollContainerDataInternalArray_GetValue( Clay__ScrollContainerDataInternalArray *array,
                                                                                        int32_t                                 index );
Clay__ScrollContainerDataInternal *
Clay__ScrollContainerDataInternalArray_GetCheckCapacity( Clay__ScrollContainerDataInternalArray *array, int32_t index );
Clay__ScrollContainerDataInternal *Clay__ScrollContainerDataInternalArray_Add( Clay__ScrollContainerDataInternalArray *array,
                                                                               Clay__ScrollContainerDataInternal       item );
Clay__ScrollContainerDataInternal *Clay__ScrollContainerDataInternalArraySlice_Get( Clay__ScrollContainerDataInternalArraySlice *slice,
                                                                                    int32_t index );
Clay__ScrollContainerDataInternal Clay__ScrollContainerDataInternalArray_RemoveSwapback( Clay__ScrollContainerDataInternalArray *array,
                                                                                         int32_t index );
Clay__ScrollContainerDataInternal *Clay__ScrollContainerDataInternalArray_Set( Clay__ScrollContainerDataInternalArray *array,
                                                                               int32_t                                 index,
                                                                               Clay__ScrollContainerDataInternal       value );
Clay__ScrollContainerDataInternal *
Clay__ScrollContainerDataInternalArray_Set_DontTouchLength( Clay__ScrollContainerDataInternalArray *array, int32_t index,
                                                            Clay__ScrollContainerDataInternal value );

// Data representing the current internal state of a transition element.
typedef struct Clay__TransitionDataInternal
{
    Clay_TransitionData     initialState;
    Clay_TransitionData     currentState;
    Clay_TransitionData     targetState;
    Clay_LayoutElement     *elementThisFrame;
    Clay_Vector2            oldParentRelativePosition;
    uint32_t                elementId;
    uint32_t                parentId;
    uint32_t                siblingIndex;
    float                   elapsedTime;
    Clay_TransitionState    state;
    bool                    transitionOut;
    bool                    reparented;
    Clay_TransitionProperty activeProperties;
} Clay__TransitionDataInternal;
typedef struct
{
    int32_t                       capacity;
    int32_t                       length;
    Clay__TransitionDataInternal *internalArray;
} Clay__TransitionDataInternalArray;
typedef struct
{
    int32_t                       length;
    Clay__TransitionDataInternal *internalArray;
} Clay__TransitionDataInternalArraySlice;
Clay__TransitionDataInternal      Clay__TransitionDataInternal_DEFAULT = {};
Clay__TransitionDataInternalArray Clay__TransitionDataInternalArray_Allocate_Arena( int32_t capacity, Clay_Arena *arena );
Clay__TransitionDataInternal     *Clay__TransitionDataInternalArray_Get( Clay__TransitionDataInternalArray *array, int32_t index );
Clay__TransitionDataInternal  Clay__TransitionDataInternalArray_GetValue( Clay__TransitionDataInternalArray *array, int32_t index );
Clay__TransitionDataInternal *Clay__TransitionDataInternalArray_GetCheckCapacity( Clay__TransitionDataInternalArray *array,
                                                                                  int32_t                            index );
Clay__TransitionDataInternal *Clay__TransitionDataInternalArray_Add( Clay__TransitionDataInternalArray *array,
                                                                     Clay__TransitionDataInternal       item );
Clay__TransitionDataInternal *Clay__TransitionDataInternalArraySlice_Get( Clay__TransitionDataInternalArraySlice *slice,
                                                                          int32_t                                 index );
Clay__TransitionDataInternal  Clay__TransitionDataInternalArray_RemoveSwapback( Clay__TransitionDataInternalArray *array,
                                                                                int32_t                            index );
Clay__TransitionDataInternal *Clay__TransitionDataInternalArray_Set( Clay__TransitionDataInternalArray *array, int32_t index,
                                                                     Clay__TransitionDataInternal value );
Clay__TransitionDataInternal *Clay__TransitionDataInternalArray_Set_DontTouchLength( Clay__TransitionDataInternalArray *array,
                                                                                     int32_t                            index,
                                                                                     Clay__TransitionDataInternal       value );

// Data representing the current internal state of a scrolling element.
typedef struct Clay_ScrollContainerData
{
    // Note: This is a pointer to the real internal scroll position, mutating it may cause a change in final layout.
    // Intended for use with external functionality that modifies scroll position, such as scroll bars or auto scrolling.
    Clay_Vector2 *scrollPosition;
    // The bounding box of the scroll element.
    Clay_Dimensions scrollContainerDimensions;
    // The outer dimensions of the inner scroll container content, including the padding of the parent scroll container.
    Clay_Dimensions contentDimensions;
    // The config that was originally passed to the clip element.
    Clay_ClipElementConfig config;
    // Indicates whether an actual scroll container matched the provided ID or if the default struct was returned.
    bool found;
} Clay_ScrollContainerData;

// Bounding box and other data for a specific UI element.
typedef struct Clay_ElementData
{
    // The rectangle that encloses this UI element, with the position relative to the root of the layout.
    Clay_BoundingBox boundingBox;
    // Indicates whether an actual Element matched the provided ID or if the default struct was returned.
    bool found;
} Clay_ElementData;

auto tokyo_bg       = Clay_Color{ 0x1a, 0x1b, 0x26, 0xFF }; // #1a1b26 -- night bg
auto tokyo_bg_storm = Clay_Color{ 0x24, 0x28, 0x3b, 0xFF }; // #24283b -- storm bg
auto tokyo_fg       = Clay_Color{ 0xc0, 0xca, 0xf5, 0xFF }; // #c0caf5 -- varaibles
auto tokyo_fg_dark  = Clay_Color{ 0xa9, 0xb1, 0xd6, 0xFF }; // #a9b1d6
auto tokyo_comment  = Clay_Color{ 0x56, 0x5f, 0x89, 0xFF }; // #565f89
auto tokyo_blue     = Clay_Color{ 0x7a, 0xa2, 0xf7, 0xFF }; // #7aa2f7
auto tokyo_cyan     = Clay_Color{ 0x7d, 0xcf, 0xff, 0xFF }; // #7dcfff
auto tokyo_green    = Clay_Color{ 0x9e, 0xce, 0x6a, 0xFF }; // #9ece6a
auto tokyo_magenta  = Clay_Color{ 0xbb, 0x9a, 0xf7, 0xFF }; // #bb9af7
auto tokyo_purple   = Clay_Color{ 0x9d, 0x7c, 0xd8, 0xFF }; // #9d7cd8
auto tokyo_orange   = Clay_Color{ 0xff, 0x9e, 0x64, 0xFF }; // #ff9e64
auto tokyo_yellow   = Clay_Color{ 0xe0, 0xaf, 0x68, 0xFF }; // #e0af68
auto tokyo_red      = Clay_Color{ 0xf7, 0x76, 0x8e, 0xFF }; // #f7768e
auto tokyo_teal     = Clay_Color{ 0x1a, 0xbc, 0x9c, 0xFF }; // #1abc9c

namespace Clay
{
    struct Style
    {
        enum class Color : uint32_t
        {
            BACKGROUND_PRIMARY,
            BACKGROUND_SECONDARY,
            TEXT,
            TEXT_DISABLED,
            BUTTON,
            BUTTON_HOVERED,
            BUTTON_ACTIVE,
            BUTTON_DISABLED,
            COUNT
        };

        std::array<Clay_Color, static_cast<std::size_t>( Color::COUNT )> Colors;

        void InitDark()
        {
            Colors[(std::size_t)Color::BACKGROUND_PRIMARY]   = tokyo_bg;
            Colors[(std::size_t)Color::BACKGROUND_SECONDARY] = tokyo_bg_storm;
            Colors[(std::size_t)Color::TEXT]                 = tokyo_fg;
            Colors[(std::size_t)Color::TEXT_DISABLED]        = tokyo_fg_dark;
            Colors[(std::size_t)Color::BUTTON]               = tokyo_comment;
            Colors[(std::size_t)Color::BUTTON_HOVERED]       = tokyo_purple;
            Colors[(std::size_t)Color::BUTTON_DISABLED]      = tokyo_comment;
            Colors[(std::size_t)Color::BUTTON_DISABLED].a    = 0xFA;
        }
    };
} // namespace Clay

struct Clay_Context
{
    int32_t              maxElementCount;
    int32_t              maxMeasureTextCacheWordCount;
    int32_t              exitingElementsLength;
    int32_t              exitingElementsChildrenLength;
    bool                 warningsEnabled;
    bool                 rootResizedLastFrame;
    Clay_ErrorHandler    errorHandler;
    Clay_BooleanWarnings booleanWarnings;
    Clay__WarningArray   warnings;

    Clay_PointerData pointerInfo;
    Clay_Dimensions  layoutDimensions;
    Clay_ElementId   dynamicElementIndexBaseHash;
    uint32_t         dynamicElementIndex;
    bool             debugModeEnabled;
    bool             disableCulling;
    bool             externalScrollHandlingEnabled;
    uint32_t         debugSelectedElementId;
    uint32_t         generation;
    uintptr_t        arenaResetOffset;
    void            *measureTextUserData;
    void            *queryScrollOffsetUserData;
    Clay_Arena       internalArena;

    // Layout Elements / Render Commands
    Clay_LayoutElementArray layoutElements;
    Clay_RenderCommandArray renderCommands;
    Clay__int32_tArray      openLayoutElementStack;
    Clay__int32_tArray      layoutElementChildren;
    Clay__int32_tArray      layoutElementChildrenBuffer;
    Clay__int32_tArray      reusableElementIndexBuffer;
    Clay__int32_tArray      layoutElementClipElementIds;

    // Misc Data Structures
    Clay__StringArray                      layoutElementIdStrings;
    Clay__WrappedTextLineArray             wrappedTextLines;
    Clay__LayoutElementTreeNodeArray       layoutElementTreeNodeArray1;
    Clay__LayoutElementTreeRootArray       layoutElementTreeRoots;
    Clay__LayoutElementHashMapItemArray    layoutElementsHashMapInternal;
    Clay__int32_tArray                     layoutElementsHashMap;
    Clay__int32_tArray                     layoutElementsHashMapFreeList;
    Clay__MeasureTextCacheItemArray        measureTextHashMapInternal;
    Clay__int32_tArray                     measureTextHashMapInternalFreeList;
    Clay__int32_tArray                     measureTextHashMap;
    Clay__MeasuredWordArray                measuredWords;
    Clay__int32_tArray                     measuredWordsFreeList;
    Clay__int32_tArray                     openClipElementStack;
    Clay_ElementIdArray                    pointerOverIds;
    Clay__ScrollContainerDataInternalArray scrollContainerDatas;
    Clay__TransitionDataInternalArray      transitionDatas;
    Clay__boolArray                        treeNodeVisited;
    Clay__charArray                        dynamicStringData;

    Clay::Style Style;
};
