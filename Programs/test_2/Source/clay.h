#ifndef CLAY_HEADER_H
#define CLAY_HEADER_H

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

// Public Macro API ------------------------

#define CLAY__MAX( x, y )                 ( ( ( x ) > ( y ) ) ? ( x ) : ( y ) )
#define CLAY__MIN( x, y )                 ( ( ( x ) < ( y ) ) ? ( x ) : ( y ) )
#define CLAY_TEXT_CONFIG( ... )           __VA_ARGS__
#define CLAY_BORDER_OUTSIDE( widthValue ) { widthValue, widthValue, widthValue, widthValue, 0 }
#define CLAY_BORDER_ALL( widthValue )     { widthValue, widthValue, widthValue, widthValue, widthValue }
#define CLAY_CORNER_RADIUS( radius )      ( CLAY__INIT( Clay_CornerRadius ){ radius, radius, radius, radius } )
#define CLAY_PADDING_ALL( padding )       CLAY__CONFIG_WRAPPER( Clay_Padding, { padding, padding, padding, padding } )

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

#    define CLAY__DEFAULT_STRUCT \
        {                        \
        }

#else

#    define CLAY__INIT( type ) ( type )

#    if defined( _MSC_VER ) && !defined( __clang__ )
#        define enum : std::uint8_t  __pragma( pack( push, 1 ) ) enum __pragma( pack( pop ) )
#    else
#        define enum : std::uint8_t  enum __attribute__( ( __packed__ ) )
#    endif

#    if __STDC_VERSION__ >= 202311L
#        define CLAY__DEFAULT_STRUCT \
            {                        \
            }
#    else
#        define CLAY__DEFAULT_STRUCT { 0 }
#    endif

#endif // __cplusplus

// Utility Structs -------------------------

typedef struct Clay_Context Clay_Context;

extern Clay_LayoutConfig CLAY_LAYOUT_DEFAULT;

// Aspect Ratio --------------------------------

// Render Command Data -----------------------------

// Render command data when commandType == CLAY_RENDER_COMMAND_TYPE_TEXT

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

// Function Forward Declarations ---------------------------------

// Public API functions ------------------------------------------

// Returns the size, in bytes, of the minimum amount of memory Clay requires to operate at its current settings.
uint32_t Clay_MinMemorySize( void );
// Creates an arena for clay to use for its internal allocations, given a certain capacity in bytes and a pointer to an allocation
// of at least that size. Intended to be used with Clay_MinMemorySize in the following way: uint32_t minMemoryRequired =
// Clay_MinMemorySize(); Clay_Arena clayMemory = Clay_CreateArenaWithCapacityAndMemory(minMemoryRequired,
// malloc(minMemoryRequired));
Clay_Arena Clay_CreateArenaWithCapacityAndMemory( size_t capacity, void *memory );
// Sets the state of the "pointer" (i.e. the mouse or touch) in Clay's internal data. Used for detecting and responding to mouse
// events in the debug view, as well as for Clay_Hovered() and scroll element handling.
void Clay_SetPointerState( Clay_Vector2 position, bool pointerDown );
// Returns the state of the "pointer" (i.e. the mouse or touch) which was set via Clay_SetPointerState().
Clay_PointerData Clay_GetPointerState( void );
// Initialize Clay's internal arena and setup required data before layout can begin. Only needs to be called once.
// - arena can be created using Clay_CreateArenaWithCapacityAndMemory()
// - layoutDimensions are the initial bounding dimensions of the layout (i.e. the screen width and height for a full screen layout)
// - errorHandler is used by Clay to inform you if something has gone wrong in configuration or layout.
Clay_Context *Clay_Initialize( Clay_Arena arena, Clay_Dimensions layoutDimensions, Clay_ErrorHandler errorHandler );
// Returns the Context that clay is currently using. Used when using multiple instances of clay simultaneously.
Clay_Context *Clay_GetCurrentContext( void );
// Sets the context that clay will use to compute the layout.
// Used to restore a context saved from Clay_GetCurrentContext when using multiple instances of clay simultaneously.
void Clay_SetCurrentContext( Clay_Context *context );
// Updates the state of Clay's internal scroll data, updating scroll content positions if scrollDelta is non zero, and progressing
// momentum scrolling.
// - enableDragScrolling when set to true will enable mobile device like "touch drag" scroll of scroll containers, including
// momentum scrolling after the touch has ended.
// - scrollDelta is the amount to scroll this frame on each axis in pixels.
// - deltaTime is the time in seconds since the last "frame" (scroll update)
void Clay_UpdateScrollContainers( bool enableDragScrolling, Clay_Vector2 scrollDelta, float deltaTime );
// Returns the internally stored scroll offset for the currently open element.
// Generally intended for use with clip elements to create scrolling containers.
Clay_Vector2 Clay_GetScrollOffset( void );
// Updates the layout dimensions in response to the window or outer container being resized.
void Clay_SetLayoutDimensions( Clay_Dimensions dimensions );
// Returns the current dimensions set by Clay_SetLayoutDimensions.
Clay_Dimensions Clay_GetLayoutDimensions( void );
// Called before starting any layout declarations.
void Clay_BeginLayout( void );
// Called when all layout declarations are finished.
// Computes the layout and generates and returns the array of render commands to draw.
Clay_RenderCommandArray Clay_EndLayout( float deltaTime );
// Gets the ID of the currently open element, useful for retrieving IDs generated by CLAY_AUTO_ID()
uint32_t Clay_GetOpenElementId( void );
// Calculates a hash ID from the given idString.
// Generally only used for dynamic strings when CLAY_ID("stringLiteral") can't be used.
Clay_ElementId Clay_GetElementId( Clay_String idString );
// Calculates a hash ID from the given idString and index.
// - index is used to avoid constructing dynamic ID strings in loops.
// Generally only used for dynamic strings when CLAY_IDI("stringLiteral", index) can't be used.
Clay_ElementId Clay_GetElementIdWithIndex( Clay_String idString, uint32_t index );
// Returns layout data such as the final calculated bounding box for an element with a given ID.
// The returned Clay_ElementData contains a `found` bool that will be true if an element with the provided ID was found.
// This ID can be calculated either with CLAY_ID() for string literal IDs, or Clay_GetElementId for dynamic strings.
Clay_ElementData Clay_GetElementData( Clay_ElementId id );
// Returns true if the pointer position provided by Clay_SetPointerState is within the current element's bounding box.
// Works during element declaration, e.g. CLAY({ .backgroundColor = Clay_Hovered() ? BLUE : RED });
bool Clay_Hovered( void );
// Bind a callback that will be called when the pointer position provided by Clay_SetPointerState is within the current element's
// bounding box.
// - onHoverFunction is a function pointer to a user defined function.
// - userData is a pointer that will be transparently passed through when the onHoverFunction is called.
void Clay_OnHover( void ( *onHoverFunction )( Clay_ElementId elementId, Clay_PointerData pointerData, void *userData ),
                   void *userData );
// An imperative function that returns true if the pointer position provided by Clay_SetPointerState is within the element with the
// provided ID's bounding box. This ID can be calculated either with CLAY_ID() for string literal IDs, or Clay_GetElementId for
// dynamic strings.
bool Clay_PointerOver( Clay_ElementId elementId );
// Returns the array of element IDs that the pointer is currently over.
Clay_ElementIdArray Clay_GetPointerOverIds( void );
// Returns data representing the state of the scrolling element with the provided ID.
// The returned Clay_ScrollContainerData contains a `found` bool that will be true if a scroll element was found with the provided
// ID. An imperative function that returns true if the pointer position provided by Clay_SetPointerState is within the element with
// the provided ID's bounding box. This ID can be calculated either with CLAY_ID() for string literal IDs, or Clay_GetElementId for
// dynamic strings.
Clay_ScrollContainerData Clay_GetScrollContainerData( Clay_ElementId id );
// Binds a callback function that Clay will call to determine the dimensions of a given string slice.
// - measureTextFunction is a user provided function that adheres to the interface Clay_Dimensions (Clay_StringSlice text,
// Clay_TextElementConfig *config, void *userData);
// - userData is a pointer that will be transparently passed through when the measureTextFunction is called.
void Clay_SetMeasureTextFunction( Clay_Dimensions ( *measureTextFunction )( Clay_StringSlice text, Clay_TextElementConfig *config,
                                                                            void *userData ),
                                  void *userData );
// Experimental - Used in cases where Clay needs to integrate with a system that manages its own scrolling containers externally.
// Please reach out if you plan to use this function, as it may be subject to change.
void Clay_SetQueryScrollOffsetFunction( Clay_Vector2 ( *queryScrollOffsetFunction )( uint32_t elementId, void *userData ),
                                        void *userData );
// A bounds-checked "get" function for the Clay_RenderCommandArray returned from Clay_EndLayout().
Clay_RenderCommand *Clay_RenderCommandArray_Get( Clay_RenderCommandArray *array, int32_t index );
// Enables and disables Clay's internal debug tools.
// This state is retained and does not need to be set each frame.
void Clay_SetDebugModeEnabled( bool enabled );
// Returns true if Clay's internal debug tools are currently enabled.
bool Clay_IsDebugModeEnabled( void );
// Enables and disables visibility culling. By default, Clay will not generate render commands for elements whose bounding box is
// entirely outside the screen.
void Clay_SetCullingEnabled( bool enabled );
// Returns the maximum number of UI elements supported by Clay's current configuration.
int32_t Clay_GetMaxElementCount( void );
// Modifies the maximum number of UI elements supported by Clay's current configuration.
// This may require reallocating additional memory, and re-calling Clay_Initialize();
void Clay_SetMaxElementCount( int32_t maxElementCount );
// Returns the maximum number of measured "words" (whitespace seperated runs of characters) that Clay can store in its internal
// text measurement cache.
int32_t Clay_GetMaxMeasureTextCacheWordCount( void );
// Modifies the maximum number of measured "words" (whitespace seperated runs of characters) that Clay can store in its internal
// text measurement cache. This may require reallocating additional memory, and re-calling Clay_Initialize();
void Clay_SetMaxMeasureTextCacheWordCount( int32_t maxMeasureTextCacheWordCount );
// Resets Clay's internal text measurement cache. Useful if font mappings have changed or fonts have been reloaded.
void Clay_ResetMeasureTextCache( void );
// A built in transition function that uses the "Ease Out" curve
bool Clay_EaseOut( Clay_TransitionCallbackArguments arguments );

// Internal API functions required by macros ----------------------

void           Clay__OpenElement( void );
void           Clay__OpenElementWithId( Clay_ElementId elementId );
void           Clay__ConfigureOpenElement( const Clay_ElementDeclaration config );
void           Clay__ConfigureOpenElementPtr( const Clay_ElementDeclaration *config );
void           Clay__CloseElement( void );
Clay_ElementId Clay__HashString( Clay_String key, uint32_t seed );
Clay_ElementId Clay__HashStringWithOffset( Clay_String key, uint32_t offset, uint32_t seed );
void           Clay__OpenTextElement( Clay_String text, Clay_TextElementConfig textConfig );

extern Clay_Color Clay__debugViewHighlightColor;
extern uint32_t   Clay__debugViewWidth;

#endif // CLAY_HEADER
