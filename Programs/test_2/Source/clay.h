
// VERSION: 0.14

/*
    NOTE: In order to use this library you must define
    the following mcro in exactly one file, _before_ including clay.h:

    #define CLAY_IMPLEMENTATION
    #include "clay.h"

    See the examples folder for details.
*/
#ifndef CLAY_HEADER
#define CLAY_HEADER

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "clay_macros.h"
#include "clay_types.h"

// SIMD includes on supported platforms
#if !defined( CLAY_DISABLE_SIMD ) && ( defined( __x86_64__ ) || defined( _M_X64 ) || defined( _M_AMD64 ) )
#    include <emmintrin.h>
#elif !defined( CLAY_DISABLE_SIMD ) && defined( __aarch64__ )
#    include <arm_neon.h>
#endif

// -----------------------------------------
// HEADER DECLARATIONS ---------------------
// -----------------------------------------

#if !( ( defined( __cplusplus ) && __cplusplus >= 202002L ) ||                                                   \
       ( defined( __STDC__ ) && __STDC__ == 1 && defined( __STDC_VERSION__ ) && __STDC_VERSION__ >= 199901L ) || \
       defined( _MSC_VER ) || defined( __OBJC__ ) )
#    error "Clay requires C99, C++20, or MSVC"
#endif

#ifdef CLAY_WASM
#    define CLAY_WASM_EXPORT( name ) __attribute__( ( export_name( name ) ) )
#else
#    define CLAY_WASM_EXPORT( null )
#endif

#ifdef CLAY_DLL
#    define CLAY_DLL_EXPORT __declspec( dllexport ) __stdcall
#else
#    define CLAY_DLL_EXPORT
#endif

// Public Macro API ------------------------

#define CLAY__MAX( x, y ) ( ( ( x ) > ( y ) ) ? ( x ) : ( y ) )
#define CLAY__MIN( x, y ) ( ( ( x ) < ( y ) ) ? ( x ) : ( y ) )

#define CLAY_TEXT_CONFIG( ... ) __VA_ARGS__

#define CLAY_BORDER_OUTSIDE( widthValue ) { widthValue, widthValue, widthValue, widthValue, 0 }

#define CLAY_BORDER_ALL( widthValue ) { widthValue, widthValue, widthValue, widthValue, widthValue }

#define CLAY_CORNER_RADIUS( radius ) ( CLAY__INIT( Clay_CornerRadius ){ radius, radius, radius, radius } )

#define CLAY_PADDING_ALL( padding ) CLAY__CONFIG_WRAPPER( Clay_Padding, { padding, padding, padding, padding } )

#define CLAY_SIZING_FIT( ... ) \
    ( CLAY__INIT( Clay_SizingAxis ){ .size = { .minMax = { __VA_ARGS__ } }, .type = CLAY__SIZING_TYPE_FIT } )

#define CLAY_SIZING_GROW( ... ) \
    ( CLAY__INIT( Clay_SizingAxis ){ .size = { .minMax = { __VA_ARGS__ } }, .type = CLAY__SIZING_TYPE_GROW } )

#define CLAY_SIZING_FIXED( fixedSize ) \
    ( CLAY__INIT( Clay_SizingAxis ){ .size = { .minMax = { fixedSize, fixedSize } }, .type = CLAY__SIZING_TYPE_FIXED } )

#define CLAY_SIZING_PERCENT( percentOfParent ) \
    ( CLAY__INIT( Clay_SizingAxis ){ .size = { .percent = ( percentOfParent ) }, .type = CLAY__SIZING_TYPE_PERCENT } )

// Note: If a compile error led you here, you might be trying to use CLAY_ID with something other than a string literal. To construct
// an ID with a dynamic string, use CLAY_SID instead.
#define CLAY_ID( label ) CLAY_SID( CLAY_STRING( label ) )

#define CLAY_SID( label ) Clay__HashString( label, 0 )

// Note: If a compile error led you here, you might be trying to use CLAY_IDI with something other than a string literal. To construct
// an ID with a dynamic string, use CLAY_SIDI instead.
#define CLAY_IDI( label, index ) CLAY_SIDI( CLAY_STRING( label ), index )

#define CLAY_SIDI( label, index ) Clay__HashStringWithOffset( label, index, 0 )

// Note: If a compile error led you here, you might be trying to use CLAY_ID_LOCAL with something other than a string literal. To
// construct an ID with a dynamic string, use CLAY_SID_LOCAL instead.
#define CLAY_ID_LOCAL( label ) CLAY_SID_LOCAL( CLAY_STRING( label ) )

#define CLAY_SID_LOCAL( label ) Clay__HashString( label, Clay_GetOpenElementId() )

// Note: If a compile error led you here, you might be trying to use CLAY_IDI_LOCAL with something other than a string literal. To
// construct an ID with a dynamic string, use CLAY_SIDI_LOCAL instead.
#define CLAY_IDI_LOCAL( label, index ) CLAY_SIDI_LOCAL( CLAY_STRING( label ), index )

#define CLAY_SIDI_LOCAL( label, index ) Clay__HashStringWithOffset( label, index, Clay_GetOpenElementId() )

#define CLAY__STRING_LENGTH( s ) ( ( sizeof( s ) / sizeof( ( s )[0] ) ) - sizeof( ( s )[0] ) )

#define CLAY__ENSURE_STRING_LITERAL( x ) ( "" x "" )

// Note: If an error led you here, it's because CLAY_STRING can only be used with string literals, i.e. CLAY_STRING("SomeString") and
// not CLAY_STRING(yourString)
#define CLAY_STRING( string )                                                                                           \
    ( CLAY__INIT( Clay_String ){ .isStaticallyAllocated = true,                                                         \
                                 .length                = CLAY__STRING_LENGTH( CLAY__ENSURE_STRING_LITERAL( string ) ), \
                                 .chars                 = ( string ) } )

#define CLAY_STRING_CONST( string ) \
    { .isStaticallyAllocated = true, .length = CLAY__STRING_LENGTH( CLAY__ENSURE_STRING_LITERAL( string ) ), .chars = ( string ) }

static uint8_t CLAY__ELEMENT_DEFINITION_LATCH;

// GCC marks the above CLAY__ELEMENT_DEFINITION_LATCH as an unused variable for files that include clay.h but don't declare any layout
// This is to suppress that warning
static inline void Clay__SuppressUnusedLatchDefinitionVariableWarning( void )
{
    (void)CLAY__ELEMENT_DEFINITION_LATCH;
}

// Publicly visible layout element macros -----------------------------------------------------

/* This macro looks scary on the surface, but is actually quite simple.
  It turns a macro call like this:

  CLAY({
    .id = CLAY_ID("Container"),
    .backgroundColor = { 255, 200, 200, 255 }
  }) {
      ...children declared here
  }

  Into calls like this:

  Clay__OpenElement();
  Clay__ConfigureOpenElement((Clay_ElementDeclaration) {
    .id = CLAY_ID("Container"),
    .backgroundColor = { 255, 200, 200, 255 }
  });
  ...children declared here
  Clay__CloseElement();

  The for loop will only ever run a single iteration, putting Clay__CloseElement() in the increment of the loop
  means that it will run after the body - where the children are declared. It just exists to make sure you don't forget
  to call Clay_CloseElement().
*/
#define CLAY_AUTO_ID( ... )                                                                                                          \
    for( CLAY__ELEMENT_DEFINITION_LATCH =                                                                                            \
             ( Clay__OpenElement(), Clay__ConfigureOpenElement( CLAY__CONFIG_WRAPPER( Clay_ElementDeclaration, __VA_ARGS__ ) ), 0 ); \
         CLAY__ELEMENT_DEFINITION_LATCH < 1; CLAY__ELEMENT_DEFINITION_LATCH = 1, Clay__CloseElement() )

#define CLAY( id, ... )                                                                                         \
    for( CLAY__ELEMENT_DEFINITION_LATCH =                                                                       \
             ( Clay__OpenElementWithId( id ),                                                                   \
               Clay__ConfigureOpenElement( CLAY__CONFIG_WRAPPER( Clay_ElementDeclaration, __VA_ARGS__ ) ), 0 ); \
         CLAY__ELEMENT_DEFINITION_LATCH < 1; CLAY__ELEMENT_DEFINITION_LATCH = 1, Clay__CloseElement() )

#define CLAY__CONFIG_WRAPPER( type, ... ) ( CLAY__INIT( CLAY__WRAPPER_TYPE( type ) ){ __VA_ARGS__ } ).wrapped

#define CLAY_TEXT( text, ... ) Clay__OpenTextElement( text, CLAY__CONFIG_WRAPPER( Clay_TextElementConfig, __VA_ARGS__ ) )

#ifdef __cplusplus

#    define CLAY__INIT( type ) type

#    define CLAY_PACKED_ENUM enum : uint8_t

#    define CLAY__DEFAULT_STRUCT \
        {                        \
        }

#else

#    define CLAY__INIT( type ) ( type )

#    if defined( _MSC_VER ) && !defined( __clang__ )
#        define CLAY_PACKED_ENUM __pragma( pack( push, 1 ) ) enum __pragma( pack( pop ) )
#    else
#        define CLAY_PACKED_ENUM enum __attribute__( ( __packed__ ) )
#    endif

#    if __STDC_VERSION__ >= 202311L
#        define CLAY__DEFAULT_STRUCT \
            {                        \
            }
#    else
#        define CLAY__DEFAULT_STRUCT { 0 }
#    endif

#endif // __cplusplus

#ifdef __cplusplus
extern "C"
{
#endif

    // Utility Structs -------------------------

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

    typedef struct Clay_Context Clay_Context;

    // Clay_Arena is a memory arena structure that is used by clay to manage its internal allocations.
    // Rather than creating it by hand, it's easier to use Clay_CreateArenaWithCapacityAndMemory()
    typedef struct Clay_Arena
    {
        uintptr_t nextAllocation;
        size_t    capacity;
        char     *memory;
    } Clay_Arena;

    // Primarily created via the CLAY_ID(), CLAY_IDI(), CLAY_ID_LOCAL() and CLAY_IDI_LOCAL() macros.
    // Represents a hashed string ID used for identifying and finding specific clay UI elements, required
    // by functions such as Clay_PointerOver() and Clay_GetElementData().
    typedef struct Clay_ElementId
    {
        uint32_t id;     // The resulting hash generated from the other fields.
        uint32_t offset; // A numerical offset applied after computing the hash from stringId.
        uint32_t
            baseId; // A base hash value to start from, for example the parent element ID is used when calculating CLAY_ID_LOCAL().
        Clay_String stringId; // The string id to hash.
    } Clay_ElementId;

    // A sized array of Clay_ElementId.
    typedef struct
    {
        int32_t         capacity;
        int32_t         length;
        Clay_ElementId *internalArray;
    } Clay_ElementIdArray;

    extern Clay_LayoutConfig CLAY_LAYOUT_DEFAULT;

    // Controls how text "wraps", that is how it is broken into multiple lines when there is insufficient horizontal space.
    typedef CLAY_PACKED_ENUM{
        // (default) breaks on whitespace characters.
        CLAY_TEXT_WRAP_WORDS,
        // Don't break on space characters, only on newlines.
        CLAY_TEXT_WRAP_NEWLINES,
        // Disable text wrapping entirely.
        CLAY_TEXT_WRAP_NONE,
    } Clay_TextElementConfigWrapMode;

    // Controls how wrapped lines of text are horizontally aligned within the outer text bounding box.
    typedef CLAY_PACKED_ENUM{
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

    // Aspect Ratio --------------------------------

    // Render Command Data -----------------------------

    // Render command data when commandType == CLAY_RENDER_COMMAND_TYPE_TEXT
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

    // Miscellaneous Structs & Enums ---------------------------------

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

    // Used by renderers to determine specific handling for each render command.
    typedef CLAY_PACKED_ENUM{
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

    // Represents the current state of interaction with clay this frame.
    typedef CLAY_PACKED_ENUM{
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

    // Represents the type of error clay encountered while computing layout.
    typedef CLAY_PACKED_ENUM{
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
        CLAY_ERROR_TYPE_UNBALANCED_OPEN_CLOSE, CLAY_ERROR_TYPE_HASH_MAP_CAPACITY_EXCEEDED } Clay_ErrorType;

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

    // Function Forward Declarations ---------------------------------

    // Public API functions ------------------------------------------

    // Returns the size, in bytes, of the minimum amount of memory Clay requires to operate at its current settings.
    CLAY_DLL_EXPORT uint32_t Clay_MinMemorySize( void );
    // Creates an arena for clay to use for its internal allocations, given a certain capacity in bytes and a pointer to an allocation
    // of at least that size. Intended to be used with Clay_MinMemorySize in the following way: uint32_t minMemoryRequired =
    // Clay_MinMemorySize(); Clay_Arena clayMemory = Clay_CreateArenaWithCapacityAndMemory(minMemoryRequired,
    // malloc(minMemoryRequired));
    CLAY_DLL_EXPORT Clay_Arena Clay_CreateArenaWithCapacityAndMemory( size_t capacity, void *memory );
    // Sets the state of the "pointer" (i.e. the mouse or touch) in Clay's internal data. Used for detecting and responding to mouse
    // events in the debug view, as well as for Clay_Hovered() and scroll element handling.
    CLAY_DLL_EXPORT void Clay_SetPointerState( Clay_Vector2 position, bool pointerDown );
    // Returns the state of the "pointer" (i.e. the mouse or touch) which was set via Clay_SetPointerState().
    CLAY_DLL_EXPORT Clay_PointerData Clay_GetPointerState( void );
    // Initialize Clay's internal arena and setup required data before layout can begin. Only needs to be called once.
    // - arena can be created using Clay_CreateArenaWithCapacityAndMemory()
    // - layoutDimensions are the initial bounding dimensions of the layout (i.e. the screen width and height for a full screen layout)
    // - errorHandler is used by Clay to inform you if something has gone wrong in configuration or layout.
    CLAY_DLL_EXPORT Clay_Context *Clay_Initialize( Clay_Arena arena, Clay_Dimensions layoutDimensions,
                                                   Clay_ErrorHandler errorHandler );
    // Returns the Context that clay is currently using. Used when using multiple instances of clay simultaneously.
    CLAY_DLL_EXPORT Clay_Context *Clay_GetCurrentContext( void );
    // Sets the context that clay will use to compute the layout.
    // Used to restore a context saved from Clay_GetCurrentContext when using multiple instances of clay simultaneously.
    CLAY_DLL_EXPORT void Clay_SetCurrentContext( Clay_Context *context );
    // Updates the state of Clay's internal scroll data, updating scroll content positions if scrollDelta is non zero, and progressing
    // momentum scrolling.
    // - enableDragScrolling when set to true will enable mobile device like "touch drag" scroll of scroll containers, including
    // momentum scrolling after the touch has ended.
    // - scrollDelta is the amount to scroll this frame on each axis in pixels.
    // - deltaTime is the time in seconds since the last "frame" (scroll update)
    CLAY_DLL_EXPORT void Clay_UpdateScrollContainers( bool enableDragScrolling, Clay_Vector2 scrollDelta, float deltaTime );
    // Returns the internally stored scroll offset for the currently open element.
    // Generally intended for use with clip elements to create scrolling containers.
    CLAY_DLL_EXPORT Clay_Vector2 Clay_GetScrollOffset( void );
    // Updates the layout dimensions in response to the window or outer container being resized.
    CLAY_DLL_EXPORT void Clay_SetLayoutDimensions( Clay_Dimensions dimensions );
    // Returns the current dimensions set by Clay_SetLayoutDimensions.
    CLAY_DLL_EXPORT Clay_Dimensions Clay_GetLayoutDimensions( void );
    // Called before starting any layout declarations.
    CLAY_DLL_EXPORT void Clay_BeginLayout( void );
    // Called when all layout declarations are finished.
    // Computes the layout and generates and returns the array of render commands to draw.
    CLAY_DLL_EXPORT Clay_RenderCommandArray Clay_EndLayout( float deltaTime );
    // Gets the ID of the currently open element, useful for retrieving IDs generated by CLAY_AUTO_ID()
    CLAY_DLL_EXPORT uint32_t Clay_GetOpenElementId( void );
    // Calculates a hash ID from the given idString.
    // Generally only used for dynamic strings when CLAY_ID("stringLiteral") can't be used.
    CLAY_DLL_EXPORT Clay_ElementId Clay_GetElementId( Clay_String idString );
    // Calculates a hash ID from the given idString and index.
    // - index is used to avoid constructing dynamic ID strings in loops.
    // Generally only used for dynamic strings when CLAY_IDI("stringLiteral", index) can't be used.
    CLAY_DLL_EXPORT Clay_ElementId Clay_GetElementIdWithIndex( Clay_String idString, uint32_t index );
    // Returns layout data such as the final calculated bounding box for an element with a given ID.
    // The returned Clay_ElementData contains a `found` bool that will be true if an element with the provided ID was found.
    // This ID can be calculated either with CLAY_ID() for string literal IDs, or Clay_GetElementId for dynamic strings.
    CLAY_DLL_EXPORT Clay_ElementData Clay_GetElementData( Clay_ElementId id );
    // Returns true if the pointer position provided by Clay_SetPointerState is within the current element's bounding box.
    // Works during element declaration, e.g. CLAY({ .backgroundColor = Clay_Hovered() ? BLUE : RED });
    CLAY_DLL_EXPORT bool Clay_Hovered( void );
    // Bind a callback that will be called when the pointer position provided by Clay_SetPointerState is within the current element's
    // bounding box.
    // - onHoverFunction is a function pointer to a user defined function.
    // - userData is a pointer that will be transparently passed through when the onHoverFunction is called.
    CLAY_DLL_EXPORT void Clay_OnHover( void ( *onHoverFunction )( Clay_ElementId elementId, Clay_PointerData pointerData,
                                                                  void *userData ),
                                       void *userData );
    // An imperative function that returns true if the pointer position provided by Clay_SetPointerState is within the element with the
    // provided ID's bounding box. This ID can be calculated either with CLAY_ID() for string literal IDs, or Clay_GetElementId for
    // dynamic strings.
    CLAY_DLL_EXPORT bool Clay_PointerOver( Clay_ElementId elementId );
    // Returns the array of element IDs that the pointer is currently over.
    CLAY_DLL_EXPORT Clay_ElementIdArray Clay_GetPointerOverIds( void );
    // Returns data representing the state of the scrolling element with the provided ID.
    // The returned Clay_ScrollContainerData contains a `found` bool that will be true if a scroll element was found with the provided
    // ID. An imperative function that returns true if the pointer position provided by Clay_SetPointerState is within the element with
    // the provided ID's bounding box. This ID can be calculated either with CLAY_ID() for string literal IDs, or Clay_GetElementId for
    // dynamic strings.
    CLAY_DLL_EXPORT Clay_ScrollContainerData Clay_GetScrollContainerData( Clay_ElementId id );
    // Binds a callback function that Clay will call to determine the dimensions of a given string slice.
    // - measureTextFunction is a user provided function that adheres to the interface Clay_Dimensions (Clay_StringSlice text,
    // Clay_TextElementConfig *config, void *userData);
    // - userData is a pointer that will be transparently passed through when the measureTextFunction is called.
    CLAY_DLL_EXPORT void Clay_SetMeasureTextFunction( Clay_Dimensions ( *measureTextFunction )( Clay_StringSlice        text,
                                                                                                Clay_TextElementConfig *config,
                                                                                                void                   *userData ),
                                                      void *userData );
    // Experimental - Used in cases where Clay needs to integrate with a system that manages its own scrolling containers externally.
    // Please reach out if you plan to use this function, as it may be subject to change.
    CLAY_DLL_EXPORT void Clay_SetQueryScrollOffsetFunction( Clay_Vector2 ( *queryScrollOffsetFunction )( uint32_t elementId,
                                                                                                         void    *userData ),
                                                            void *userData );
    // A bounds-checked "get" function for the Clay_RenderCommandArray returned from Clay_EndLayout().
    CLAY_DLL_EXPORT Clay_RenderCommand *Clay_RenderCommandArray_Get( Clay_RenderCommandArray *array, int32_t index );
    // Enables and disables Clay's internal debug tools.
    // This state is retained and does not need to be set each frame.
    CLAY_DLL_EXPORT void Clay_SetDebugModeEnabled( bool enabled );
    // Returns true if Clay's internal debug tools are currently enabled.
    CLAY_DLL_EXPORT bool Clay_IsDebugModeEnabled( void );
    // Enables and disables visibility culling. By default, Clay will not generate render commands for elements whose bounding box is
    // entirely outside the screen.
    CLAY_DLL_EXPORT void Clay_SetCullingEnabled( bool enabled );
    // Returns the maximum number of UI elements supported by Clay's current configuration.
    CLAY_DLL_EXPORT int32_t Clay_GetMaxElementCount( void );
    // Modifies the maximum number of UI elements supported by Clay's current configuration.
    // This may require reallocating additional memory, and re-calling Clay_Initialize();
    CLAY_DLL_EXPORT void Clay_SetMaxElementCount( int32_t maxElementCount );
    // Returns the maximum number of measured "words" (whitespace seperated runs of characters) that Clay can store in its internal
    // text measurement cache.
    CLAY_DLL_EXPORT int32_t Clay_GetMaxMeasureTextCacheWordCount( void );
    // Modifies the maximum number of measured "words" (whitespace seperated runs of characters) that Clay can store in its internal
    // text measurement cache. This may require reallocating additional memory, and re-calling Clay_Initialize();
    CLAY_DLL_EXPORT void Clay_SetMaxMeasureTextCacheWordCount( int32_t maxMeasureTextCacheWordCount );
    // Resets Clay's internal text measurement cache. Useful if font mappings have changed or fonts have been reloaded.
    CLAY_DLL_EXPORT void Clay_ResetMeasureTextCache( void );
    // A built in transition function that uses the "Ease Out" curve
    CLAY_DLL_EXPORT bool Clay_EaseOut( Clay_TransitionCallbackArguments arguments );

    // Internal API functions required by macros ----------------------

    CLAY_DLL_EXPORT void           Clay__OpenElement( void );
    CLAY_DLL_EXPORT void           Clay__OpenElementWithId( Clay_ElementId elementId );
    CLAY_DLL_EXPORT void           Clay__ConfigureOpenElement( const Clay_ElementDeclaration config );
    CLAY_DLL_EXPORT void           Clay__ConfigureOpenElementPtr( const Clay_ElementDeclaration *config );
    CLAY_DLL_EXPORT void           Clay__CloseElement( void );
    CLAY_DLL_EXPORT Clay_ElementId Clay__HashString( Clay_String key, uint32_t seed );
    CLAY_DLL_EXPORT Clay_ElementId Clay__HashStringWithOffset( Clay_String key, uint32_t offset, uint32_t seed );
    CLAY_DLL_EXPORT void           Clay__OpenTextElement( Clay_String text, Clay_TextElementConfig textConfig );

    extern Clay_Color Clay__debugViewHighlightColor;
    extern uint32_t   Clay__debugViewWidth;

#ifdef __cplusplus
}
#endif

#endif // CLAY_HEADER

/*
LICENSE
zlib/libpng license

Copyright (c) 2024 Nic Barker

This software is provided 'as-is', without any express or implied warranty.
In no event will the authors be held liable for any damages arising from the
use of this software.

Permission is granted to anyone to use this software for any purpose,
including commercial applications, and to alter it and redistribute it
freely, subject to the following restrictions:

    1. The origin of this software must not be misrepresented; you must not
    claim that you wrote the original software. If you use this software in a
    product, an acknowledgment in the product documentation would be
    appreciated but is not required.

    2. Altered source versions must be plainly marked as such, and must not
    be misrepresented as being the original software.

    3. This notice may not be removed or altered from any source
    distribution.
*/
