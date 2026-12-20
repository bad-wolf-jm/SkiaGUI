#include "clay_cpp.h"
#include "clay.h"

extern Clay_Vector2 ( *Clay__QueryScrollOffset )( uint32_t elementId, void *userData );
namespace Clay
{
    void OpenElement( void )
    {
        Clay_Context *context = Clay_GetCurrentContext();
        if( context->layoutElements.length == context->layoutElements.capacity - 1 || context->booleanWarnings.maxElementsExceeded )
        {
            context->booleanWarnings.maxElementsExceeded = true;
            return;
        }
        Clay_LayoutElement  layoutElement     = CLAY__DEFAULT_STRUCT;
        Clay_LayoutElement *openLayoutElement = Clay_LayoutElementArray_Add( &context->layoutElements, layoutElement );
        Clay__int32_tArray_Add( &context->openLayoutElementStack, context->layoutElements.length - 1 );
        // Generate an ID
        Clay_LayoutElement *parentElement = Clay_LayoutElementArray_Get(
            &context->layoutElements,
            Clay__int32_tArray_GetValue( &context->openLayoutElementStack, context->openLayoutElementStack.length - 2 ) );
        uint32_t       offset    = parentElement->children.length + parentElement->floatingChildrenCount;
        Clay_ElementId elementId = Clay__HashNumber( offset, parentElement->id );
        openLayoutElement->id    = elementId.id;
        Clay__AddHashMapItem( elementId, openLayoutElement );
        Clay__StringArray_Add( &context->layoutElementIdStrings, elementId.stringId );
        if( context->openClipElementStack.length > 0 )
        {
            Clay__int32_tArray_Set(
                &context->layoutElementClipElementIds, context->layoutElements.length - 1,
                Clay__int32_tArray_GetValue( &context->openClipElementStack, (int)context->openClipElementStack.length - 1 ) );
        }
        else
        {
            Clay__int32_tArray_Set( &context->layoutElementClipElementIds, context->layoutElements.length - 1, 0 );
        }
    }

    void OpenElementWithId( Clay_ElementId elementId )
    {
        Clay_Context *context = Clay_GetCurrentContext();
        if( context->layoutElements.length == context->layoutElements.capacity - 1 || context->booleanWarnings.maxElementsExceeded )
        {
            context->booleanWarnings.maxElementsExceeded = true;
            return;
        }
        Clay_LayoutElement layoutElement      = CLAY__DEFAULT_STRUCT;
        layoutElement.id                      = elementId.id;
        Clay_LayoutElement *openLayoutElement = Clay_LayoutElementArray_Add( &context->layoutElements, layoutElement );
        Clay__int32_tArray_Add( &context->openLayoutElementStack, context->layoutElements.length - 1 );
        Clay__AddHashMapItem( elementId, openLayoutElement );
        Clay__StringArray_Add( &context->layoutElementIdStrings, elementId.stringId );
        if( context->openClipElementStack.length > 0 )
        {
            Clay__int32_tArray_Set(
                &context->layoutElementClipElementIds, context->layoutElements.length - 1,
                Clay__int32_tArray_GetValue( &context->openClipElementStack, (int)context->openClipElementStack.length - 1 ) );
        }
        else
        {
            Clay__int32_tArray_Set( &context->layoutElementClipElementIds, context->layoutElements.length - 1, 0 );
        }
    }

    void OpenTextElement( Clay_String text, Clay_TextElementConfig textConfig )
    {
        Clay_Context *context = Clay_GetCurrentContext();
        if( context->layoutElements.length == context->layoutElements.capacity - 1 || context->booleanWarnings.maxElementsExceeded )
        {
            context->booleanWarnings.maxElementsExceeded = true;
            return;
        }
        Clay_LayoutElement *parentElement = Clay__GetOpenLayoutElement();

        Clay_LayoutElement  layoutElement = { .textConfig = textConfig, .isTextElement = true };
        Clay_LayoutElement *textElement   = Clay_LayoutElementArray_Add( &context->layoutElements, layoutElement );
        if( context->openClipElementStack.length > 0 )
        {
            Clay__int32_tArray_Set(
                &context->layoutElementClipElementIds, context->layoutElements.length - 1,
                Clay__int32_tArray_GetValue( &context->openClipElementStack, (int)context->openClipElementStack.length - 1 ) );
        }
        else
        {
            Clay__int32_tArray_Set( &context->layoutElementClipElementIds, context->layoutElements.length - 1, 0 );
        }

        Clay__int32_tArray_Add( &context->layoutElementChildrenBuffer, context->layoutElements.length - 1 );
        Clay__MeasureTextCacheItem *textMeasured = Clay__MeasureTextCached( &text, &textConfig );
        Clay_ElementId              elementId =
            Clay__HashNumber( parentElement->children.length + parentElement->floatingChildrenCount, parentElement->id );
        textElement->id = elementId.id;
        Clay__AddHashMapItem( elementId, textElement );
        Clay__StringArray_Add( &context->layoutElementIdStrings, elementId.stringId );
        Clay_Dimensions textDimensions = { .width  = textMeasured->unwrappedDimensions.width,
                                           .height = textConfig.lineHeight > 0 ? (float)textConfig.lineHeight
                                                                               : textMeasured->unwrappedDimensions.height };
        textElement->dimensions        = textDimensions;
        textElement->minDimensions = CLAY__INIT( Clay_Dimensions ){ .width = textMeasured->minWidth, .height = textDimensions.height };
        textElement->textElementData =
            CLAY__INIT( Clay__TextElementData ){ .text = text, .preferredDimensions = textMeasured->unwrappedDimensions };
        parentElement->children.length++;
    }

    void ConfigureOpenElementPtr( const Clay_ElementDeclaration *declaration )
    {
        Clay_Context       *context           = Clay_GetCurrentContext();
        Clay_LayoutElement *openLayoutElement = Clay__GetOpenLayoutElement();
        openLayoutElement->config             = *declaration;
        if( ( declaration->layout.sizing.width.type == CLAY__SIZING_TYPE_PERCENT &&
              declaration->layout.sizing.width.size.percent > 1 ) ||
            ( declaration->layout.sizing.height.type == CLAY__SIZING_TYPE_PERCENT &&
              declaration->layout.sizing.height.size.percent > 1 ) )
        {
            context->errorHandler.errorHandlerFunction( CLAY__INIT( Clay_ErrorData ){
                .errorType = CLAY_ERROR_TYPE_PERCENTAGE_OVER_1,
                .errorText =
                    CLAY_STRING( "An element was configured with CLAY_SIZING_PERCENT, but the provided percentage value was over "
                                 "1.0. Clay expects a value between 0 and 1, i.e. 20% is 0.2." ),
                .userData = context->errorHandler.userData } );
        }

        if( declaration->floating.attachTo != CLAY_ATTACH_TO_NONE )
        {
            Clay_FloatingElementConfig *floatingConfig = &openLayoutElement->config.floating;
            // This looks dodgy but because of the auto generated root element the depth of the tree will always be at least 2 here
            Clay_LayoutElement *hierarchicalParent = Clay_LayoutElementArray_Get(
                &context->layoutElements,
                Clay__int32_tArray_GetValue( &context->openLayoutElementStack, context->openLayoutElementStack.length - 2 ) );
            if( hierarchicalParent )
            {
                uint32_t clipElementId = 0;
                if( declaration->floating.attachTo == CLAY_ATTACH_TO_PARENT )
                {
                    // Attach to the element's direct hierarchical parent
                    floatingConfig->parentId = hierarchicalParent->id;
                    if( context->openClipElementStack.length > 0 )
                    {
                        clipElementId = Clay__int32_tArray_GetValue( &context->openClipElementStack,
                                                                     (int)context->openClipElementStack.length - 1 );
                    }
                }
                else if( declaration->floating.attachTo == CLAY_ATTACH_TO_ELEMENT_WITH_ID )
                {
                    Clay_LayoutElementHashMapItem *parentItem = Clay__GetHashMapItem( floatingConfig->parentId );
                    if( parentItem == &Clay_LayoutElementHashMapItem_DEFAULT )
                    {
                        context->errorHandler.errorHandlerFunction( CLAY__INIT( Clay_ErrorData ){
                            .errorType = CLAY_ERROR_TYPE_FLOATING_CONTAINER_PARENT_NOT_FOUND,
                            .errorText = CLAY_STRING(
                                "A floating element was declared with a parentId, but no element with that ID was found." ),
                            .userData = context->errorHandler.userData } );
                    }
                    else
                    {
                        clipElementId = Clay__int32_tArray_GetValue(
                            &context->layoutElementClipElementIds,
                            (int32_t)( parentItem->layoutElement - context->layoutElements.internalArray ) );
                    }
                }
                else if( declaration->floating.attachTo == CLAY_ATTACH_TO_ROOT )
                {
                    floatingConfig->parentId = Clay__HashString( CLAY_STRING( "Clay__RootContainer" ), 0 ).id;
                }
                if( declaration->floating.clipTo == CLAY_CLIP_TO_NONE )
                {
                    clipElementId = 0;
                }
                int32_t currentElementIndex =
                    Clay__int32_tArray_GetValue( &context->openLayoutElementStack, context->openLayoutElementStack.length - 1 );
                Clay__int32_tArray_Set( &context->layoutElementClipElementIds, currentElementIndex, clipElementId );
                Clay__int32_tArray_Add( &context->openClipElementStack, clipElementId );
                Clay__LayoutElementTreeRootArray_Add(
                    &context->layoutElementTreeRoots,
                    CLAY__INIT( Clay__LayoutElementTreeRoot ){
                        .layoutElementIndex = Clay__int32_tArray_GetValue( &context->openLayoutElementStack,
                                                                           context->openLayoutElementStack.length - 1 ),
                        .parentId           = floatingConfig->parentId,
                        .clipElementId      = clipElementId,
                        .zIndex             = floatingConfig->zIndex,
                    } );
            }
        }

        if( declaration->clip.horizontal || declaration->clip.vertical )
        {
            Clay__int32_tArray_Add( &context->openClipElementStack, (int)openLayoutElement->id );
            // Retrieve or create cached data to track scroll position across frames
            Clay__ScrollContainerDataInternal *scrollOffset = CLAY__NULL;
            for( int32_t i = 0; i < context->scrollContainerDatas.length; i++ )
            {
                Clay__ScrollContainerDataInternal *mapping =
                    Clay__ScrollContainerDataInternalArray_Get( &context->scrollContainerDatas, i );
                if( openLayoutElement->id == mapping->elementId )
                {
                    scrollOffset                = mapping;
                    scrollOffset->layoutElement = openLayoutElement;
                    scrollOffset->openThisFrame = true;
                }
            }
            if( !scrollOffset )
            {
                scrollOffset = Clay__ScrollContainerDataInternalArray_Add(
                    &context->scrollContainerDatas,
                    CLAY__INIT( Clay__ScrollContainerDataInternal ){ .layoutElement = openLayoutElement,
                                                                     .scrollOrigin  = { -1, -1 },
                                                                     .elementId     = openLayoutElement->id,
                                                                     .openThisFrame = true } );
            }
            if( context->externalScrollHandlingEnabled )
            {
                scrollOffset->scrollPosition = Clay__QueryScrollOffset( scrollOffset->elementId, context->queryScrollOffsetUserData );
            }
        }
        // Setup data to track transitions across frames
        if( declaration->transition.handler )
        {
            Clay__TransitionDataInternal *transitionData = CLAY__NULL;
            Clay_LayoutElement           *parentElement  = Clay__GetParentElement();
            for( int32_t i = 0; i < context->transitionDatas.length; i++ )
            {
                Clay__TransitionDataInternal *existingData = Clay__TransitionDataInternalArray_Get( &context->transitionDatas, i );
                if( openLayoutElement->id == existingData->elementId )
                {
                    if( existingData->state == CLAY_TRANSITION_STATE_EXITING )
                    {
                        existingData->state                        = CLAY_TRANSITION_STATE_IDLE;
                        Clay_LayoutElementHashMapItem *hashMapItem = Clay__GetHashMapItem( openLayoutElement->id );
                        hashMapItem->appearedThisFrame             = false;
                    }
                    transitionData                   = existingData;
                    transitionData->elementThisFrame = openLayoutElement;
                    if( transitionData->parentId != parentElement->id )
                    {
                        transitionData->reparented = true;
                    }
                    transitionData->parentId      = parentElement->id;
                    transitionData->siblingIndex  = parentElement->children.length;
                    transitionData->transitionOut = !!declaration->transition.exit.setFinalState;
                }
            }
            if( !transitionData )
            {
                transitionData = Clay__TransitionDataInternalArray_Add(
                    &context->transitionDatas,
                    CLAY__INIT( Clay__TransitionDataInternal ){ .elementThisFrame = openLayoutElement,
                                                                .elementId        = openLayoutElement->id,
                                                                .parentId         = parentElement->id,
                                                                .siblingIndex     = parentElement->children.length,
                                                                .transitionOut    = !!declaration->transition.exit.setFinalState } );
            }
        }
    }

    void ConfigureOpenElement( const Clay_ElementDeclaration declaration )
    {
        ConfigureOpenElementPtr( &declaration );
    }

    void CloseElement( void )
    {
        Clay_Context *context = Clay_GetCurrentContext();
        if( context->booleanWarnings.maxElementsExceeded )
        {
            return;
        }
        Clay_LayoutElement *openLayoutElement        = Clay__GetOpenLayoutElement();
        Clay_LayoutConfig  *layoutConfig             = &openLayoutElement->config.layout;
        bool                elementHasClipHorizontal = openLayoutElement->config.clip.horizontal;
        bool                elementHasClipVertical   = openLayoutElement->config.clip.vertical;
        if( elementHasClipHorizontal || elementHasClipVertical || openLayoutElement->config.floating.attachTo != CLAY_ATTACH_TO_NONE )
        {
            context->openClipElementStack.length--;
        }

        float leftRightPadding = (float)( layoutConfig->padding.left + layoutConfig->padding.right );
        float topBottomPadding = (float)( layoutConfig->padding.top + layoutConfig->padding.bottom );

        // Attach children to the current open element
        openLayoutElement->children.elements = &context->layoutElementChildren.internalArray[context->layoutElementChildren.length];
        if( layoutConfig->layoutDirection == CLAY_LEFT_TO_RIGHT )
        {
            openLayoutElement->dimensions.width    = leftRightPadding;
            openLayoutElement->minDimensions.width = leftRightPadding;
            for( int32_t i = 0; i < openLayoutElement->children.length; i++ )
            {
                int32_t             childIndex = Clay__int32_tArray_GetValue( &context->layoutElementChildrenBuffer,
                                                                              (int)context->layoutElementChildrenBuffer.length -
                                                                                  openLayoutElement->children.length + i );
                Clay_LayoutElement *child      = Clay_LayoutElementArray_Get( &context->layoutElements, childIndex );
                openLayoutElement->dimensions.width += child->dimensions.width;
                openLayoutElement->dimensions.height =
                    CLAY__MAX( openLayoutElement->dimensions.height, child->dimensions.height + topBottomPadding );
                // Minimum size of child elements doesn't matter to clip containers as they can shrink and hide their contents
                if( !elementHasClipHorizontal )
                {
                    openLayoutElement->minDimensions.width += child->minDimensions.width;
                }
                if( !elementHasClipVertical )
                {
                    openLayoutElement->minDimensions.height =
                        CLAY__MAX( openLayoutElement->minDimensions.height, child->minDimensions.height + topBottomPadding );
                }
                Clay__int32_tArray_Add( &context->layoutElementChildren, childIndex );
            }
            float childGap = (float)( CLAY__MAX( openLayoutElement->children.length - 1, 0 ) * layoutConfig->childGap );
            openLayoutElement->dimensions.width += childGap;
            if( !elementHasClipHorizontal )
            {
                openLayoutElement->minDimensions.width += childGap;
            }
        }
        else if( layoutConfig->layoutDirection == CLAY_TOP_TO_BOTTOM )
        {
            openLayoutElement->dimensions.height    = topBottomPadding;
            openLayoutElement->minDimensions.height = topBottomPadding;
            for( int32_t i = 0; i < openLayoutElement->children.length; i++ )
            {
                int32_t             childIndex = Clay__int32_tArray_GetValue( &context->layoutElementChildrenBuffer,
                                                                              (int)context->layoutElementChildrenBuffer.length -
                                                                                  openLayoutElement->children.length + i );
                Clay_LayoutElement *child      = Clay_LayoutElementArray_Get( &context->layoutElements, childIndex );
                openLayoutElement->dimensions.height += child->dimensions.height;
                openLayoutElement->dimensions.width =
                    CLAY__MAX( openLayoutElement->dimensions.width, child->dimensions.width + leftRightPadding );
                // Minimum size of child elements doesn't matter to clip containers as they can shrink and hide their contents
                if( !elementHasClipVertical )
                {
                    openLayoutElement->minDimensions.height += child->minDimensions.height;
                }
                if( !elementHasClipHorizontal )
                {
                    openLayoutElement->minDimensions.width =
                        CLAY__MAX( openLayoutElement->minDimensions.width, child->minDimensions.width + leftRightPadding );
                }
                Clay__int32_tArray_Add( &context->layoutElementChildren, childIndex );
            }
            float childGap = (float)( CLAY__MAX( openLayoutElement->children.length - 1, 0 ) * layoutConfig->childGap );
            openLayoutElement->dimensions.height += childGap;
            if( !elementHasClipVertical )
            {
                openLayoutElement->minDimensions.height += childGap;
            }
        }

        context->layoutElementChildrenBuffer.length -= openLayoutElement->children.length;

        // Clamp element min and max width to the values configured in the layout
        if( layoutConfig->sizing.width.type != CLAY__SIZING_TYPE_PERCENT )
        {
            if( layoutConfig->sizing.width.size.minMax.max <= 0 )
            { // Set the max size if the user didn't specify, makes calculations easier
                layoutConfig->sizing.width.size.minMax.max = CLAY__MAXFLOAT;
            }
            openLayoutElement->dimensions.width =
                CLAY__MIN( CLAY__MAX( openLayoutElement->dimensions.width, layoutConfig->sizing.width.size.minMax.min ),
                           layoutConfig->sizing.width.size.minMax.max );
            openLayoutElement->minDimensions.width =
                CLAY__MIN( CLAY__MAX( openLayoutElement->minDimensions.width, layoutConfig->sizing.width.size.minMax.min ),
                           layoutConfig->sizing.width.size.minMax.max );
        }
        else
        {
            openLayoutElement->dimensions.width = 0;
        }

        // Clamp element min and max height to the values configured in the layout
        if( layoutConfig->sizing.height.type != CLAY__SIZING_TYPE_PERCENT )
        {
            if( layoutConfig->sizing.height.size.minMax.max <= 0 )
            { // Set the max size if the user didn't specify, makes calculations easier
                layoutConfig->sizing.height.size.minMax.max = CLAY__MAXFLOAT;
            }
            openLayoutElement->dimensions.height =
                CLAY__MIN( CLAY__MAX( openLayoutElement->dimensions.height, layoutConfig->sizing.height.size.minMax.min ),
                           layoutConfig->sizing.height.size.minMax.max );
            openLayoutElement->minDimensions.height =
                CLAY__MIN( CLAY__MAX( openLayoutElement->minDimensions.height, layoutConfig->sizing.height.size.minMax.min ),
                           layoutConfig->sizing.height.size.minMax.max );
        }
        else
        {
            openLayoutElement->dimensions.height = 0;
        }

        Clay__UpdateAspectRatioBox( openLayoutElement );

        bool elementIsFloating = openLayoutElement->config.floating.attachTo != CLAY_ATTACH_TO_NONE;

        // Close the currently open element
        int32_t closingElementIndex =
            Clay__int32_tArray_RemoveSwapback( &context->openLayoutElementStack, (int)context->openLayoutElementStack.length - 1 );

        // Get the currently open parent
        openLayoutElement = Clay__GetOpenLayoutElement();

        if( context->openLayoutElementStack.length > 1 )
        {
            if( elementIsFloating )
            {
                openLayoutElement->floatingChildrenCount++;
                return;
            }
            openLayoutElement->children.length++;
            Clay__int32_tArray_Add( &context->layoutElementChildrenBuffer, closingElementIndex );
        }
    }
} // namespace Clay
