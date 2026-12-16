#pragma once

#include "clay_macros.h"
#include <cstdint>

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

// Controls the minimum and maximum size in pixels that this element is allowed to grow or shrink to,
// overriding sizing types such as FIT or GROW.
typedef struct Clay_SizingMinMax
{
    float min; // The smallest final size of the element on this axis will be this value in pixels.
    float max; // The largest final size of the element on this axis will be this value in pixels.
} Clay_SizingMinMax;

// Controls how the element takes up space inside its parent container.
typedef CLAY_PACKED_ENUM{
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
typedef CLAY_PACKED_ENUM{
    // (Default) Lays out child elements from left to right with increasing x.
    CLAY_LEFT_TO_RIGHT,
    // Lays out child elements from top to bottom with increasing y.
    CLAY_TOP_TO_BOTTOM,
} Clay_LayoutDirection;

// Controls the alignment along the x axis (horizontal) of child elements.
typedef CLAY_PACKED_ENUM{
    // (Default) Aligns child elements to the left hand side of this element, offset by padding.width.left
    CLAY_ALIGN_X_LEFT,
    // Aligns child elements to the right hand side of this element, offset by padding.width.right
    CLAY_ALIGN_X_RIGHT,
    // Aligns child elements horizontally to the center of this element
    CLAY_ALIGN_X_CENTER,
} Clay_LayoutAlignmentX;

// Controls the alignment along the y axis (vertical) of child elements.
typedef CLAY_PACKED_ENUM{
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
typedef struct Clay_LayoutConfig
{
    Clay_Sizing
        sizing; // Controls the sizing of this element inside it's parent container, including FIT, GROW, PERCENT and FIXED sizing.
    Clay_Padding        padding; // Controls "padding" in pixels, which is a gap between the bounding box of this element and where its
                                 // children will be placed.
    uint16_t            childGap;       // Controls the gap in pixels between child elements along the layout axis (horizontal gap for
                                        // LEFT_TO_RIGHT, vertical gap for TOP_TO_BOTTOM).
    Clay_ChildAlignment childAlignment; // Controls how child elements are aligned on each axis.
    Clay_LayoutDirection layoutDirection; // Controls the direction in which child elements will be automatically laid out.
} Clay_LayoutConfig;
CLAY__WRAPPER_STRUCT( Clay_LayoutConfig );

// Internally clay conventionally represents colors as 0-255, but interpretation is up to the renderer.
typedef struct Clay_Color
{
    float r, g, b, a;
} Clay_Color;

// Controls the "radius", or corner rounding of elements, including rectangles, borders and images.
// The rounding is determined by drawing a circle inset into the element corner by (radius, radius) pixels.
typedef struct Clay_CornerRadius
{
    float topLeft;
    float topRight;
    float bottomLeft;
    float bottomRight;
} Clay_CornerRadius;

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
typedef CLAY_PACKED_ENUM{
    CLAY_ATTACH_POINT_LEFT_TOP,   CLAY_ATTACH_POINT_LEFT_CENTER,   CLAY_ATTACH_POINT_LEFT_BOTTOM,
    CLAY_ATTACH_POINT_CENTER_TOP, CLAY_ATTACH_POINT_CENTER_CENTER, CLAY_ATTACH_POINT_CENTER_BOTTOM,
    CLAY_ATTACH_POINT_RIGHT_TOP,  CLAY_ATTACH_POINT_RIGHT_CENTER,  CLAY_ATTACH_POINT_RIGHT_BOTTOM,
} Clay_FloatingAttachPointType;

// Controls where a floating element is offset relative to its parent element.
typedef struct Clay_FloatingAttachPoints
{
    Clay_FloatingAttachPointType element; // Controls the origin point on a floating element that attaches to its parent.
    Clay_FloatingAttachPointType parent;  // Controls the origin point on the parent element that the floating element attaches to.
} Clay_FloatingAttachPoints;

// Controls how mouse pointer events like hover and click are captured or passed through to elements underneath a floating element.
typedef CLAY_PACKED_ENUM{
    // (default) "Capture" the pointer event and don't allow events like hover and click to pass through to elements underneath.
    CLAY_POINTER_CAPTURE_MODE_CAPTURE,
    //    CLAY_POINTER_CAPTURE_MODE_PARENT, TODO pass pointer through to attached parent
    // Transparently pass through pointer events like hover and click to elements underneath the floating element.
    CLAY_POINTER_CAPTURE_MODE_PASSTHROUGH,
} Clay_PointerCaptureMode;

// Controls which element a floating element is "attached" to (i.e. relative offset from).
typedef CLAY_PACKED_ENUM{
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
typedef CLAY_PACKED_ENUM{ // (default) - The floating element does not inherit clipping.
                          CLAY_CLIP_TO_NONE,
                          // The floating element is clipped to the same clipping rectangle as the element it's attached to.
                          CLAY_CLIP_TO_ATTACHED_PARENT } Clay_FloatingClipToElement;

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

typedef CLAY_PACKED_ENUM{
    CLAY_TRANSITION_ENTER_SKIP_ON_FIRST_PARENT_FRAME,
    CLAY_TRANSITION_ENTER_TRIGGER_ON_FIRST_PARENT_FRAME,
} Clay_TransitionEnterTriggerType;

typedef CLAY_PACKED_ENUM{
    CLAY_TRANSITION_EXIT_SKIP_WHEN_PARENT_EXITS,
    CLAY_TRANSITION_EXIT_TRIGGER_WHEN_PARENT_EXITS,
} Clay_TransitionExitTriggerType;

typedef CLAY_PACKED_ENUM{
    CLAY_TRANSITION_DISABLE_INTERACTIONS_WHILE_TRANSITIONING_POSITION,
    CLAY_TRANSITION_ALLOW_INTERACTIONS_WHILE_TRANSITIONING_POSITION,
} Clay_TransitionInteractionHandlingType;

typedef CLAY_PACKED_ENUM{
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
