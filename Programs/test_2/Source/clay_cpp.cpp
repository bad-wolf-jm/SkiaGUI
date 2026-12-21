#include "clay_cpp.h"
#include "clay.h"
#include "clay_context.h"

extern Clay_Vector2 ( *Clay__QueryScrollOffset )( uint32_t elementId, void *userData );
namespace Clay
{
    void BeginLayout( void )
    {
        Clay_Context *context = Clay::GetCurrentContext();
        Clay__InitializeEphemeralMemory( context );
        context->generation++;
        context->dynamicElementIndex = 0;

        // Set up the root container that covers the entire window
        Clay_Dimensions rootDimensions = { context->layoutDimensions.width, context->layoutDimensions.height };
        if( context->debugModeEnabled )
        {
            rootDimensions.width -= (float)Clay__debugViewWidth;
        }

        context->booleanWarnings = CLAY__INIT( Clay_BooleanWarnings ) CLAY__DEFAULT_STRUCT;
        OpenElementWithId( CLAY_ID( "Clay__RootContainer" ) );
        Clay__ConfigureOpenElement( CLAY__INIT( Clay_ElementDeclaration ){
            .layout = { .sizing = { CLAY_SIZING_FIXED( ( rootDimensions.width ) ), CLAY_SIZING_FIXED( rootDimensions.height ) } } } );
        Clay__int32_tArray_Add( &context->openLayoutElementStack, 0 );
        Clay__LayoutElementTreeRootArray_Add( &context->layoutElementTreeRoots,
                                              CLAY__INIT( Clay__LayoutElementTreeRoot ){ .layoutElementIndex = 0 } );
    }

    void OpenElement( void )
    {
        Clay_Context *context = Clay::GetCurrentContext();
        if( context->layoutElements.length == context->layoutElements.capacity - 1 || context->booleanWarnings.maxElementsExceeded )
        {
            context->booleanWarnings.maxElementsExceeded = true;
            return;
        }
        Clay_LayoutElement  layoutElement     = CLAY__DEFAULT_STRUCT;
        Clay_LayoutElement *openLayoutElement = Clay_LayoutElementArray_Add( &context->layoutElements, layoutElement );
        Clay__int32_tArray_Add( &context->openLayoutElementStack, context->layoutElements.length - 1 );

        Clay_LayoutElement *parentElement = Clay_LayoutElementArray_Get(
            &context->layoutElements,
            Clay__int32_tArray_GetValue( &context->openLayoutElementStack, context->openLayoutElementStack.length - 2 ) );
        uint32_t offset = parentElement->children.length + parentElement->floatingChildrenCount;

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
        Clay_Context *context = Clay::GetCurrentContext();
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
        Clay_Context *context = Clay::GetCurrentContext();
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
        Clay_Context       *context           = Clay::GetCurrentContext();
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
        Clay_Context *context = Clay::GetCurrentContext();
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

    Clay_RenderCommandArray EndLayout( float deltaTime )
    {
        Clay_Context *context = Clay::GetCurrentContext();
        Clay__CloseElement();

        if( context->openLayoutElementStack.length > 1 )
        {
            context->errorHandler.errorHandlerFunction( CLAY__INIT( Clay_ErrorData ){
                .errorType = CLAY_ERROR_TYPE_UNBALANCED_OPEN_CLOSE,
                .errorText =
                    CLAY_STRING( "There were still open layout elements when EndLayout was called. This results from an unequal "
                                 "number of calls to Clay__OpenElement and Clay__CloseElement." ),
                .userData = context->errorHandler.userData } );
        }

        // Prune non exiting transitions
        for( int i = 0; i < context->transitionDatas.length; ++i )
        {
            Clay__TransitionDataInternal  *data        = Clay__TransitionDataInternalArray_Get( &context->transitionDatas, i );
            Clay_LayoutElementHashMapItem *hashMapItem = Clay__GetHashMapItem( data->elementId );
            // Transition element exited and doesn't have an exit handler defined
            // Or, the user deleted the transition handler from one frame to the next
            if( !data->transitionOut &&
                ( hashMapItem->generation <= context->generation || !hashMapItem->layoutElement->config.transition.handler ) )
            {
                Clay__TransitionDataInternalArray_RemoveSwapback( &context->transitionDatas, i );
                i--;
                continue;
            }
        }

        Clay__int32_tArray elementIdsToRemoveTransitions = context->reusableElementIndexBuffer;
        elementIdsToRemoveTransitions.length             = 0;

        for( int i = 0; i < context->transitionDatas.length; ++i )
        {
            Clay__TransitionDataInternal  *data        = Clay__TransitionDataInternalArray_Get( &context->transitionDatas, i );
            Clay_LayoutElementHashMapItem *hashMapItem = Clay__GetHashMapItem( data->elementId );
            // This might seems strange - can't we just look up the element itself, and check the config to see whether it has an exit
            // transition defined? That would work fine if the element actually had an exit transition in the first place. If it
            // doesn't have an exit transition defined, the element will have simply disappeared completely at this point, and there
            // will be no element through which to access the config.
            if( data->transitionOut )
            {
                Clay_TransitionElementConfig *config = &data->elementThisFrame->config.transition;
                // Element wasn't found this frame - either delete transition data or transition out
                if( hashMapItem->generation <= context->generation )
                {
                    Clay_LayoutElementHashMapItem *parentHashMapItem = Clay__GetHashMapItem( data->parentId );
                    // Don't exit transition if the parent has also exited and SKIP_WHEN_PARENT_EXITS is used
                    if( config->exit.trigger == CLAY_TRANSITION_EXIT_TRIGGER_WHEN_PARENT_EXITS || !parentHashMapItem ||
                        parentHashMapItem->generation > context->generation )
                    {
                        // This if only runs one single time when the element first starts exiting
                        if( data->state != CLAY_TRANSITION_STATE_EXITING )
                        {
                            if( parentHashMapItem->generation <= context->generation )
                            {
                                data->elementThisFrame->config.floating.attachTo = CLAY_ATTACH_TO_ROOT;
                                data->elementThisFrame->config.floating.offset =
                                    CLAY__INIT( Clay_Vector2 ){ hashMapItem->boundingBox.x, hashMapItem->boundingBox.y };
                                data->elementThisFrame->config.floating.parentId =
                                    Clay__HashString( CLAY_STRING( "Clay__RootContainer" ), 0 ).id;
                            }
                            hashMapItem->appearedThisFrame  = false;
                            data->elementThisFrame->exiting = true;
                            data->elementThisFrame->config.layout.sizing.width =
                                CLAY_SIZING_FIXED( data->elementThisFrame->dimensions.width );
                            data->elementThisFrame->config.layout.sizing.height =
                                CLAY_SIZING_FIXED( data->elementThisFrame->dimensions.height );
                            data->state            = CLAY_TRANSITION_STATE_EXITING;
                            data->activeProperties = config->properties;
                            data->elapsedTime      = 0;
                            data->targetState      = config->exit.setFinalState( data->targetState, config->properties );
                        }

                        // Below this line runs every frame while element is exiting -----------

                        // Clone the entire subtree back into the main UI layout tree
                        Clay__int32_tArray bfsBuffer = context->openLayoutElementStack;
                        bfsBuffer.length             = 0;
                        data->elementThisFrame      = Clay_LayoutElementArray_Add( &context->layoutElements, *data->elementThisFrame );
                        int32_t exitingElementIndex = data->elementThisFrame - context->layoutElements.internalArray;
                        Clay__StringArray_Add(
                            &context->layoutElementIdStrings,
                            *Clay__StringArray_GetCheckCapacity( &context->layoutElementIdStrings, exitingElementIndex ) );
                        Clay__int32_tArray_Add(
                            &context->layoutElementClipElementIds,
                            *Clay__int32_tArray_GetCheckCapacity( &context->layoutElementClipElementIds, exitingElementIndex ) );
                        Clay__int32_tArray_Add( &bfsBuffer, exitingElementIndex );
                        int32_t bufferIndex = 0;
                        while( bufferIndex < bfsBuffer.length )
                        {
                            Clay_LayoutElement *layoutElement = Clay_LayoutElementArray_GetCheckCapacity(
                                &context->layoutElements, Clay__int32_tArray_GetValue( &bfsBuffer, bufferIndex ) );
                            Clay_LayoutElementHashMapItem *bfsMapItem = Clay__GetHashMapItem( layoutElement->id );
                            // Children of exiting elements may have been moved elsewhere in the layout, this prevents a duplicate ID
                            // error if they still exist.
                            if( bfsMapItem->generation <= context->generation )
                            {
                                Clay__AddHashMapItem( CLAY__INIT( Clay_ElementId ){ layoutElement->id }, layoutElement );
                                int32_t  firstChildSlot    = context->layoutElementChildren.length;
                                uint16_t newChildrenLength = layoutElement->children.length;
                                for( int j = 0; j < layoutElement->children.length; ++j )
                                {
                                    Clay_LayoutElement *childElement = Clay_LayoutElementArray_GetCheckCapacity(
                                        &context->layoutElements, layoutElement->children.elements[j] );
                                    Clay_LayoutElementHashMapItem *childMapItem = Clay__GetHashMapItem( childElement->id );
                                    if( childMapItem->generation <= context->generation )
                                    {
                                        // Remove any nested transitions inside exiting trees
                                        if( !childElement->isTextElement && childElement->config.transition.handler )
                                        {
                                            Clay__int32_tArray_Add( &elementIdsToRemoveTransitions, childElement->id );
                                        }
                                        int32_t             childElementIndex = childElement - context->layoutElements.internalArray;
                                        Clay_LayoutElement *newChildElement =
                                            Clay_LayoutElementArray_Add( &context->layoutElements, *childElement );
                                        Clay__StringArray_Add( &context->layoutElementIdStrings,
                                                               *Clay__StringArray_GetCheckCapacity( &context->layoutElementIdStrings,
                                                                                                    childElementIndex ) );
                                        Clay__int32_tArray_Add( &context->layoutElementClipElementIds,
                                                                *Clay__int32_tArray_GetCheckCapacity(
                                                                    &context->layoutElementClipElementIds, childElementIndex ) );
                                        Clay__int32_tArray_Add( &bfsBuffer, context->layoutElements.length - 1 );
                                        if( newChildElement->isTextElement )
                                        {
                                            newChildElement->textElementData.wrappedLines.length = 0;
                                        }
                                        Clay__int32_tArray_Add( &context->layoutElementChildren, context->layoutElements.length - 1 );
                                    }
                                    else
                                    {
                                        newChildrenLength--;
                                    }
                                }
                                layoutElement->children = CLAY__INIT( Clay__LayoutElementChildren ){
                                    .elements = &context->layoutElementChildren.internalArray[firstChildSlot],
                                    .length   = newChildrenLength,
                                };
                            }
                            bufferIndex++;
                        }
                        hashMapItem->layoutElement = data->elementThisFrame;

                        // Reattach the inserted subtree to its previous parent if it still exists
                        // and the exiting element is not floating
                        Clay_FloatingElementConfig *floatingConfig = &hashMapItem->layoutElement->config.floating;
                        if( parentHashMapItem->generation > context->generation && floatingConfig->attachTo == CLAY_ATTACH_TO_NONE )
                        {
                            Clay_LayoutElement *parentElement         = parentHashMapItem->layoutElement;
                            int32_t             newChildrenStartIndex = context->layoutElementChildren.length;
                            bool                found                 = false;
                            if( config->exit.siblingOrdering == CLAY_EXIT_TRANSITION_ORDERING_UNDERNEATH_SIBLINGS )
                            {
                                Clay__int32_tArray_Add( &context->layoutElementChildren, exitingElementIndex );
                                found = true;
                            }
                            for( int j = 0; j < parentElement->children.length; ++j )
                            {
                                if( config->exit.siblingOrdering == CLAY_EXIT_TRANSITION_ORDERING_NATURAL_ORDER &&
                                    j == data->siblingIndex )
                                {
                                    Clay__int32_tArray_Add( &context->layoutElementChildren, exitingElementIndex );
                                    found = true;
                                }
                                Clay__int32_tArray_Add( &context->layoutElementChildren, parentElement->children.elements[j] );
                            }
                            if( !found )
                            {
                                Clay__int32_tArray_Add( &context->layoutElementChildren, exitingElementIndex );
                            }
                            parentElement->children.length++;
                            parentElement->children.elements = &context->layoutElementChildren.internalArray[newChildrenStartIndex];
                            // Otherwise, create the tree root for the floating element (needs to be created every frame)
                        }
                        else
                        {
                            Clay__LayoutElementTreeRootArray_Add(
                                &context->layoutElementTreeRoots,
                                CLAY__INIT( Clay__LayoutElementTreeRoot ){
                                    .layoutElementIndex = (int32_t)( data->elementThisFrame - context->layoutElements.internalArray ),
                                    .parentId           = floatingConfig->parentId,
                                    .zIndex             = floatingConfig->zIndex,
                                } );
                        }
                        // Parent exited, just delete child without exit transition
                    }
                    else
                    {
                        Clay__TransitionDataInternalArray_RemoveSwapback( &context->transitionDatas, i );
                        i--;
                        continue;
                    }
                }
            }
        }

        for( int i = 0; i < elementIdsToRemoveTransitions.length; ++i )
        {
            for( int j = 0; j < context->transitionDatas.length; ++j )
            {
                if( Clay__TransitionDataInternalArray_Get( &context->transitionDatas, j )->elementId ==
                    Clay__int32_tArray_GetValue( &elementIdsToRemoveTransitions, i ) )
                {
                    Clay__TransitionDataInternalArray_RemoveSwapback( &context->transitionDatas, j );
                    break;
                }
            }
        }

        if( context->booleanWarnings.maxElementsExceeded )
        {
            Clay_String message;
            message = CLAY_STRING( "Clay Error: Layout elements exceeded Clay__maxElementCount" );
            Clay__AddRenderCommand( CLAY__INIT( Clay_RenderCommand ){
                .boundingBox = { context->layoutDimensions.width / 2 - 59 * 4, context->layoutDimensions.height / 2, 0, 0 },
                .renderData  = { .text = { .stringContents = CLAY__INIT( Clay_StringSlice ){ .length    = message.length,
                                                                                             .chars     = message.chars,
                                                                                             .baseChars = message.chars },
                                           .textColor      = { 255, 0, 0, 255 },
                                           .fontSize       = 16 } },
                .commandType = CLAY_RENDER_COMMAND_TYPE_TEXT } );
        }
        else
        {
            if( context->transitionDatas.length > 0 )
            {
                Clay__CalculateFinalLayout( deltaTime, false, false );

                for( int i = 0; i < context->transitionDatas.length; ++i )
                {
                    Clay__TransitionDataInternal *transitionData =
                        Clay__TransitionDataInternalArray_Get( &context->transitionDatas, i );
                    Clay_LayoutElement            *currentElement = transitionData->elementThisFrame;
                    Clay_LayoutElementHashMapItem *mapItem        = Clay__GetHashMapItem( transitionData->elementId );
                    Clay_LayoutElementHashMapItem *parentMapItem  = Clay__GetHashMapItem( transitionData->parentId );
                    Clay_TransitionData            targetState    = transitionData->targetState;
                    if( transitionData->state != CLAY_TRANSITION_STATE_EXITING )
                    {
                        targetState = CLAY__INIT( Clay_TransitionData ){
                            mapItem->boundingBox,
                            currentElement->config.backgroundColor,
                            currentElement->config.overlayColor,
                            currentElement->config.border.color,
                            currentElement->config.border.width,
                        };
                    }
                    Clay_TransitionData oldTargetState = transitionData->targetState;
                    transitionData->targetState        = targetState;
                    if( mapItem->appearedThisFrame )
                    {
                        if( currentElement->config.transition.enter.setInitialState &&
                            !( parentMapItem->appearedThisFrame &&
                               currentElement->config.transition.enter.trigger == CLAY_TRANSITION_ENTER_SKIP_ON_FIRST_PARENT_FRAME ) )
                        {
                            transitionData->state        = CLAY_TRANSITION_STATE_ENTERING;
                            transitionData->initialState = currentElement->config.transition.enter.setInitialState(
                                transitionData->targetState, currentElement->config.transition.properties );
                            transitionData->currentState     = transitionData->initialState;
                            transitionData->activeProperties = currentElement->config.transition.properties;
                            Clay_ApplyTransitionedPropertiesToElement( currentElement, currentElement->config.transition.properties,
                                                                       transitionData->initialState, &mapItem->boundingBox,
                                                                       transitionData->reparented );
                        }
                        else
                        {
                            transitionData->initialState     = targetState;
                            transitionData->currentState     = targetState;
                            transitionData->activeProperties = CLAY_TRANSITION_PROPERTY_NONE;
                        }
                    }
                    else
                    {
                        if( transitionData->state != CLAY_TRANSITION_STATE_EXITING )
                        {
                            Clay_Vector2 parentScrollOffset  = parentMapItem->layoutElement->config.clip.childOffset;
                            Clay_Vector2 newRelativePosition = {
                                mapItem->boundingBox.x - parentMapItem->boundingBox.x - parentScrollOffset.x,
                                mapItem->boundingBox.y - parentMapItem->boundingBox.y - parentScrollOffset.y,
                            };
                            Clay_Vector2 oldRelativePosition            = transitionData->oldParentRelativePosition;
                            transitionData->oldParentRelativePosition   = newRelativePosition;
                            Clay_TransitionProperty properties          = currentElement->config.transition.properties;
                            int32_t                 newActiveProperties = CLAY_TRANSITION_PROPERTY_NONE;
                            if( properties & CLAY_TRANSITION_PROPERTY_X )
                            {
                                // Don't trigger a transition if...
                                if(
                                    // The element's absolute position didn't change
                                    !Clay__FloatEqual( oldTargetState.boundingBox.x, targetState.boundingBox.x )
                                    // The element is still in the same parent container, and it's parent-relative position didn't
                                    // change (parent moved)
                                    && ( !( Clay__FloatEqual( oldRelativePosition.x, newRelativePosition.x ) ) ||
                                         transitionData->reparented )
                                    // The position changed was triggered by the outer window resizing
                                    && !context->rootResizedLastFrame )
                                {
                                    newActiveProperties |= CLAY_TRANSITION_PROPERTY_X;
                                }
                            }
                            if( properties & CLAY_TRANSITION_PROPERTY_Y )
                            {
                                // See extended comments above in PROPERTY_X for explanation
                                if( !Clay__FloatEqual( oldTargetState.boundingBox.y, targetState.boundingBox.y ) &&
                                    ( !( Clay__FloatEqual( oldRelativePosition.y, newRelativePosition.y ) ) ||
                                      transitionData->reparented ) &&
                                    !context->rootResizedLastFrame )
                                {
                                    newActiveProperties |= CLAY_TRANSITION_PROPERTY_Y;
                                }
                            }
                            if( properties & CLAY_TRANSITION_PROPERTY_WIDTH )
                            {
                                if( !Clay__FloatEqual( oldTargetState.boundingBox.width, targetState.boundingBox.width ) &&
                                    !context->rootResizedLastFrame )
                                {
                                    newActiveProperties |= CLAY_TRANSITION_PROPERTY_WIDTH;
                                }
                            }
                            if( properties & CLAY_TRANSITION_PROPERTY_HEIGHT )
                            {
                                if( !Clay__FloatEqual( oldTargetState.boundingBox.height, targetState.boundingBox.height ) &&
                                    !context->rootResizedLastFrame )
                                {
                                    newActiveProperties |= CLAY_TRANSITION_PROPERTY_HEIGHT;
                                }
                            }
                            if( properties & CLAY_TRANSITION_PROPERTY_BACKGROUND_COLOR )
                            {
                                if( !Clay__MemCmp( (char *)&oldTargetState.backgroundColor, (char *)&targetState.backgroundColor,
                                                   sizeof( Clay_Color ) ) )
                                {
                                    newActiveProperties |= CLAY_TRANSITION_PROPERTY_BACKGROUND_COLOR;
                                }
                            }
                            if( properties & CLAY_TRANSITION_PROPERTY_OVERLAY_COLOR )
                            {
                                if( !Clay__MemCmp( (char *)&oldTargetState.overlayColor, (char *)&targetState.overlayColor,
                                                   sizeof( Clay_Color ) ) )
                                {
                                    newActiveProperties |= CLAY_TRANSITION_PROPERTY_OVERLAY_COLOR;
                                }
                            }
                            if( properties & CLAY_TRANSITION_PROPERTY_BORDER_COLOR )
                            {
                                if( !Clay__MemCmp( (char *)&oldTargetState.borderColor, (char *)&targetState.borderColor,
                                                   sizeof( Clay_Color ) ) )
                                {
                                    newActiveProperties |= CLAY_TRANSITION_PROPERTY_BORDER_COLOR;
                                }
                            }
                            if( properties & CLAY_TRANSITION_PROPERTY_BORDER_WIDTH )
                            {
                                if( !Clay__MemCmp( (char *)&oldTargetState.borderWidth, (char *)&targetState.borderWidth,
                                                   sizeof( Clay_BorderWidth ) ) )
                                {
                                    newActiveProperties |= CLAY_TRANSITION_PROPERTY_BORDER_WIDTH;
                                }
                            }

                            if( newActiveProperties != 0 )
                            {
                                transitionData->elapsedTime  = 0;
                                transitionData->initialState = transitionData->currentState;
                                transitionData->state        = CLAY_TRANSITION_STATE_TRANSITIONING;
                                transitionData->activeProperties =
                                    (Clay_TransitionProperty)( transitionData->activeProperties | newActiveProperties );
                            }
                        }

                        if( transitionData->state == CLAY_TRANSITION_STATE_IDLE )
                        {
                            transitionData->initialState     = targetState;
                            transitionData->currentState     = targetState;
                            transitionData->targetState      = targetState;
                            transitionData->activeProperties = CLAY_TRANSITION_PROPERTY_NONE;
                        }
                        else
                        {
                            bool transitionComplete = true;
                            transitionComplete =
                                currentElement->config.transition.handler( CLAY__INIT( Clay_TransitionCallbackArguments ){
                                    transitionData->state, transitionData->initialState, &transitionData->currentState, targetState,
                                    transitionData->elapsedTime, currentElement->config.transition.duration,
                                    transitionData->activeProperties } );

                            Clay_ApplyTransitionedPropertiesToElement( currentElement, transitionData->activeProperties,
                                                                       transitionData->currentState, &mapItem->boundingBox,
                                                                       transitionData->reparented );
                            transitionData->elapsedTime += deltaTime;

                            if( transitionComplete )
                            {
                                if( transitionData->state == CLAY_TRANSITION_STATE_ENTERING ||
                                    transitionData->state == CLAY_TRANSITION_STATE_TRANSITIONING )
                                {
                                    transitionData->state            = CLAY_TRANSITION_STATE_IDLE;
                                    transitionData->elapsedTime      = 0;
                                    transitionData->reparented       = false;
                                    transitionData->activeProperties = CLAY_TRANSITION_PROPERTY_NONE;
                                }
                                else if( transitionData->state == CLAY_TRANSITION_STATE_EXITING )
                                {
                                    Clay__TransitionDataInternalArray_RemoveSwapback( &context->transitionDatas, i );
                                }
                            }
                        }
                    }
                }

                if( context->debugModeEnabled )
                {
                    context->warningsEnabled = false;
                    Clay__RenderDebugView();
                    context->warningsEnabled = true;
                }

                if( context->booleanWarnings.maxElementsExceeded )
                {
                    Clay_String message;
                    message = CLAY_STRING( "Clay Error: Debug view caused layout element count to exceed Clay__maxElementCount" );
                    Clay__AddRenderCommand( CLAY__INIT( Clay_RenderCommand ){
                        .boundingBox = { context->layoutDimensions.width / 2 - 59 * 4, context->layoutDimensions.height / 2, 0, 0 },
                        .renderData  = { .text = { .stringContents = CLAY__INIT( Clay_StringSlice ){ .length    = message.length,
                                                                                                     .chars     = message.chars,
                                                                                                     .baseChars = message.chars },
                                                   .textColor      = { 255, 0, 0, 255 },
                                                   .fontSize       = 16 } },
                        .commandType = CLAY_RENDER_COMMAND_TYPE_TEXT } );
                }
                else
                {
                    Clay__CalculateFinalLayout( deltaTime, true, true );
                    Clay__CloneElementsWithExitTransition();
                }
            }
            else
            {
                if( context->debugModeEnabled )
                {
                    context->warningsEnabled = false;
                    Clay__RenderDebugView();
                    context->warningsEnabled = true;
                }

                if( context->booleanWarnings.maxElementsExceeded )
                {
                    Clay_String message;
                    message = CLAY_STRING( "Clay Error: Debug view caused layout element count to exceed Clay__maxElementCount" );
                    Clay__AddRenderCommand( CLAY__INIT( Clay_RenderCommand ){
                        .boundingBox = { context->layoutDimensions.width / 2 - 59 * 4, context->layoutDimensions.height / 2, 0, 0 },
                        .renderData  = { .text = { .stringContents = CLAY__INIT( Clay_StringSlice ){ .length    = message.length,
                                                                                                     .chars     = message.chars,
                                                                                                     .baseChars = message.chars },
                                                   .textColor      = { 255, 0, 0, 255 },
                                                   .fontSize       = 16 } },
                        .commandType = CLAY_RENDER_COMMAND_TYPE_TEXT } );
                }
                else
                {
                    Clay__CalculateFinalLayout( deltaTime, false, true );
                }
            }
        }

        for( int i = 0; i < context->layoutElementsHashMap.capacity; ++i )
        {
            int32_t currentElementIndex  = context->layoutElementsHashMap.internalArray[i];
            int32_t previousElementIndex = -1;
            while( currentElementIndex != -1 )
            {
                Clay_LayoutElementHashMapItem *currentItem =
                    Clay__LayoutElementHashMapItemArray_Get( &context->layoutElementsHashMapInternal, currentElementIndex );
                int32_t nextIndex = currentItem->nextIndex;
                // Needs to be pruned
                if( currentItem->generation <= context->generation )
                {
                    // Delete the underlying item and add it to the freelist
                    Clay__LayoutElementHashMapItemArray_Set( &context->layoutElementsHashMapInternal, currentElementIndex,
                                                             CLAY__INIT( Clay_LayoutElementHashMapItem ){ .nextIndex = -1 } );
                    Clay__int32_tArray_Add( &context->layoutElementsHashMapFreeList, currentElementIndex );
                    // If it's the very top of the bucket, rewrite the first bucket pointer
                    if( previousElementIndex == -1 )
                    {
                        Clay__int32_tArray_Set( &context->layoutElementsHashMap, i, nextIndex );
                        currentElementIndex  = nextIndex;
                        previousElementIndex = -1;
                    }
                    else
                    {
                        // Rewrite previous pointer
                        Clay_LayoutElementHashMapItem *previousItem =
                            Clay__LayoutElementHashMapItemArray_Get( &context->layoutElementsHashMapInternal, previousElementIndex );
                        previousItem->nextIndex = nextIndex;
                        currentElementIndex     = nextIndex;
                    }
                }
                else
                {
                    previousElementIndex = currentElementIndex;
                    currentElementIndex  = nextIndex;
                }
            }
        }

        return context->renderCommands;
    }
} // namespace Clay
