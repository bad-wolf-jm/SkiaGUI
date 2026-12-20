
#include "clay_types.h"

Clay__boolArray Clay__boolArray_Allocate_Arena( int32_t capacity, Clay_Arena *arena )
{
    return Clay__boolArray{
        .capacity = capacity, .length = 0, .internalArray = (bool *)Clay__Array_Allocate_Arena( capacity, sizeof( bool ), arena ) };
}

bool *Clay__boolArray_Get( Clay__boolArray *array, int32_t index )
{
    return Clay__Array_RangeCheck( index, array->length ) ? &array->internalArray[index] : &bool_DEFAULT;
}

bool Clay__boolArray_GetValue( Clay__boolArray *array, int32_t index )
{
    return Clay__Array_RangeCheck( index, array->length ) ? array->internalArray[index] : bool_DEFAULT;
}

bool *Clay__boolArray_GetCheckCapacity( Clay__boolArray *array, int32_t index )
{
    return Clay__Array_RangeCheck( index, array->capacity ) ? &array->internalArray[index] : &bool_DEFAULT;
}

bool *Clay__boolArray_Add( Clay__boolArray *array, bool item )
{
    if( Clay__Array_AddCapacityCheck( array->length, array->capacity ) )
    {
        array->internalArray[array->length++] = item;
        return &array->internalArray[array->length - 1];
    }
    return &bool_DEFAULT;
}

bool *Clay__boolArraySlice_Get( Clay__boolArraySlice *slice, int32_t index )
{
    return Clay__Array_RangeCheck( index, slice->length ) ? &slice->internalArray[index] : &bool_DEFAULT;
}

bool Clay__boolArray_RemoveSwapback( Clay__boolArray *array, int32_t index )
{
    if( Clay__Array_RangeCheck( index, array->length ) )
    {
        array->length--;
        bool removed                = array->internalArray[index];
        array->internalArray[index] = array->internalArray[array->length];
        return removed;
    }
    return bool_DEFAULT;
}

bool *Clay__boolArray_Set( Clay__boolArray *array, int32_t index, bool value )
{
    if( Clay__Array_RangeCheck( index, array->capacity ) )
    {
        array->internalArray[index] = value;
        array->length               = index < array->length ? array->length : index + 1;
        return &array->internalArray[index];
    }
    return nullptr;
}

bool *Clay__boolArray_Set_DontTouchLength( Clay__boolArray *array, int32_t index, bool value )
{
    if( Clay__Array_RangeCheck( index, array->capacity ) )
    {
        array->internalArray[index] = value;
        return &array->internalArray[index];
    }
    return nullptr;
}

Clay__int32_tArray Clay__int32_tArray_Allocate_Arena( int32_t capacity, Clay_Arena *arena )
{
    return Clay__int32_tArray{ .capacity      = capacity,
                               .length        = 0,
                               .internalArray = (int32_t *)Clay__Array_Allocate_Arena( capacity, sizeof( int32_t ), arena ) };
}

int32_t *Clay__int32_tArray_Get( Clay__int32_tArray *array, int32_t index )
{
    return Clay__Array_RangeCheck( index, array->length ) ? &array->internalArray[index] : &int32_t_DEFAULT;
}

int32_t Clay__int32_tArray_GetValue( Clay__int32_tArray *array, int32_t index )
{
    return Clay__Array_RangeCheck( index, array->length ) ? array->internalArray[index] : int32_t_DEFAULT;
}

int32_t *Clay__int32_tArray_GetCheckCapacity( Clay__int32_tArray *array, int32_t index )
{
    return Clay__Array_RangeCheck( index, array->capacity ) ? &array->internalArray[index] : &int32_t_DEFAULT;
}

int32_t *Clay__int32_tArray_Add( Clay__int32_tArray *array, int32_t item )
{
    if( Clay__Array_AddCapacityCheck( array->length, array->capacity ) )
    {
        array->internalArray[array->length++] = item;
        return &array->internalArray[array->length - 1];
    }
    return &int32_t_DEFAULT;
}

int32_t *Clay__int32_tArraySlice_Get( Clay__int32_tArraySlice *slice, int32_t index )
{
    return Clay__Array_RangeCheck( index, slice->length ) ? &slice->internalArray[index] : &int32_t_DEFAULT;
}

int32_t Clay__int32_tArray_RemoveSwapback( Clay__int32_tArray *array, int32_t index )
{
    if( Clay__Array_RangeCheck( index, array->length ) )
    {
        array->length--;
        int32_t removed             = array->internalArray[index];
        array->internalArray[index] = array->internalArray[array->length];
        return removed;
    }
    return int32_t_DEFAULT;
}

int32_t *Clay__int32_tArray_Set( Clay__int32_tArray *array, int32_t index, int32_t value )
{
    if( Clay__Array_RangeCheck( index, array->capacity ) )
    {
        array->internalArray[index] = value;
        array->length               = index < array->length ? array->length : index + 1;
        return &array->internalArray[index];
    }
    return nullptr;
}

int32_t *Clay__int32_tArray_Set_DontTouchLength( Clay__int32_tArray *array, int32_t index, int32_t value )
{
    if( Clay__Array_RangeCheck( index, array->capacity ) )
    {
        array->internalArray[index] = value;
        return &array->internalArray[index];
    }
    return nullptr;
}

Clay__charArray Clay__charArray_Allocate_Arena( int32_t capacity, Clay_Arena *arena )
{
    return Clay__charArray{
        .capacity = capacity, .length = 0, .internalArray = (char *)Clay__Array_Allocate_Arena( capacity, sizeof( char ), arena ) };
}

char *Clay__charArray_Get( Clay__charArray *array, int32_t index )
{
    return Clay__Array_RangeCheck( index, array->length ) ? &array->internalArray[index] : &char_DEFAULT;
}

char Clay__charArray_GetValue( Clay__charArray *array, int32_t index )
{
    return Clay__Array_RangeCheck( index, array->length ) ? array->internalArray[index] : char_DEFAULT;
}

char *Clay__charArray_GetCheckCapacity( Clay__charArray *array, int32_t index )
{
    return Clay__Array_RangeCheck( index, array->capacity ) ? &array->internalArray[index] : &char_DEFAULT;
}

char *Clay__charArray_Add( Clay__charArray *array, char item )
{
    if( Clay__Array_AddCapacityCheck( array->length, array->capacity ) )
    {
        array->internalArray[array->length++] = item;
        return &array->internalArray[array->length - 1];
    }
    return &char_DEFAULT;
}

char *Clay__charArraySlice_Get( Clay__charArraySlice *slice, int32_t index )
{
    return Clay__Array_RangeCheck( index, slice->length ) ? &slice->internalArray[index] : &char_DEFAULT;
}

char Clay__charArray_RemoveSwapback( Clay__charArray *array, int32_t index )
{
    if( Clay__Array_RangeCheck( index, array->length ) )
    {
        array->length--;
        char removed                = array->internalArray[index];
        array->internalArray[index] = array->internalArray[array->length];
        return removed;
    }
    return char_DEFAULT;
}

char *Clay__charArray_Set( Clay__charArray *array, int32_t index, char value )
{
    if( Clay__Array_RangeCheck( index, array->capacity ) )
    {
        array->internalArray[index] = value;
        array->length               = index < array->length ? array->length : index + 1;
        return &array->internalArray[index];
    }
    return nullptr;
}

char *Clay__charArray_Set_DontTouchLength( Clay__charArray *array, int32_t index, char value )
{
    if( Clay__Array_RangeCheck( index, array->capacity ) )
    {
        array->internalArray[index] = value;
        return &array->internalArray[index];
    }
    return nullptr;
}

Clay__WrappedTextLineArray Clay__WrappedTextLineArray_Allocate_Arena( int32_t capacity, Clay_Arena *arena )
{
    return Clay__WrappedTextLineArray{
        .capacity      = capacity,
        .length        = 0,
        .internalArray = (Clay__WrappedTextLine *)Clay__Array_Allocate_Arena( capacity, sizeof( Clay__WrappedTextLine ), arena ) };
}

Clay__WrappedTextLine *Clay__WrappedTextLineArray_Get( Clay__WrappedTextLineArray *array, int32_t index )
{
    return Clay__Array_RangeCheck( index, array->length ) ? &array->internalArray[index] : &Clay__WrappedTextLine_DEFAULT;
}

Clay__WrappedTextLine Clay__WrappedTextLineArray_GetValue( Clay__WrappedTextLineArray *array, int32_t index )
{
    return Clay__Array_RangeCheck( index, array->length ) ? array->internalArray[index] : Clay__WrappedTextLine_DEFAULT;
}

Clay__WrappedTextLine *Clay__WrappedTextLineArray_GetCheckCapacity( Clay__WrappedTextLineArray *array, int32_t index )
{
    return Clay__Array_RangeCheck( index, array->capacity ) ? &array->internalArray[index] : &Clay__WrappedTextLine_DEFAULT;
}

Clay__WrappedTextLine *Clay__WrappedTextLineArray_Add( Clay__WrappedTextLineArray *array, Clay__WrappedTextLine item )
{
    if( Clay__Array_AddCapacityCheck( array->length, array->capacity ) )
    {
        array->internalArray[array->length++] = item;
        return &array->internalArray[array->length - 1];
    }
    return &Clay__WrappedTextLine_DEFAULT;
}

Clay__WrappedTextLine *Clay__WrappedTextLineArraySlice_Get( Clay__WrappedTextLineArraySlice *slice, int32_t index )
{
    return Clay__Array_RangeCheck( index, slice->length ) ? &slice->internalArray[index] : &Clay__WrappedTextLine_DEFAULT;
}

Clay__WrappedTextLine Clay__WrappedTextLineArray_RemoveSwapback( Clay__WrappedTextLineArray *array, int32_t index )
{
    if( Clay__Array_RangeCheck( index, array->length ) )
    {
        array->length--;
        Clay__WrappedTextLine removed = array->internalArray[index];
        array->internalArray[index]   = array->internalArray[array->length];
        return removed;
    }
    return Clay__WrappedTextLine_DEFAULT;
}

Clay__WrappedTextLine *Clay__WrappedTextLineArray_Set( Clay__WrappedTextLineArray *array, int32_t index, Clay__WrappedTextLine value )
{
    if( Clay__Array_RangeCheck( index, array->capacity ) )
    {
        array->internalArray[index] = value;
        array->length               = index < array->length ? array->length : index + 1;
        return &array->internalArray[index];
    }
    return nullptr;
}

Clay__WrappedTextLine *Clay__WrappedTextLineArray_Set_DontTouchLength( Clay__WrappedTextLineArray *array, int32_t index,
                                                                       Clay__WrappedTextLine value )
{
    if( Clay__Array_RangeCheck( index, array->capacity ) )
    {
        array->internalArray[index] = value;
        return &array->internalArray[index];
    }
    return nullptr;
}

Clay_LayoutElementArray Clay_LayoutElementArray_Allocate_Arena( int32_t capacity, Clay_Arena *arena )
{
    return Clay_LayoutElementArray{
        .capacity      = capacity,
        .length        = 0,
        .internalArray = (Clay_LayoutElement *)Clay__Array_Allocate_Arena( capacity, sizeof( Clay_LayoutElement ), arena ) };
}

Clay_LayoutElement *Clay_LayoutElementArray_Get( Clay_LayoutElementArray *array, int32_t index )
{
    return Clay__Array_RangeCheck( index, array->length ) ? &array->internalArray[index] : &Clay_LayoutElement_DEFAULT;
}

Clay_LayoutElement Clay_LayoutElementArray_GetValue( Clay_LayoutElementArray *array, int32_t index )
{
    return Clay__Array_RangeCheck( index, array->length ) ? array->internalArray[index] : Clay_LayoutElement_DEFAULT;
}

Clay_LayoutElement *Clay_LayoutElementArray_GetCheckCapacity( Clay_LayoutElementArray *array, int32_t index )
{
    return Clay__Array_RangeCheck( index, array->capacity ) ? &array->internalArray[index] : &Clay_LayoutElement_DEFAULT;
}

Clay_LayoutElement *Clay_LayoutElementArray_Add( Clay_LayoutElementArray *array, Clay_LayoutElement item )
{
    if( Clay__Array_AddCapacityCheck( array->length, array->capacity ) )
    {
        array->internalArray[array->length++] = item;
        return &array->internalArray[array->length - 1];
    }
    return &Clay_LayoutElement_DEFAULT;
}

Clay_LayoutElement *Clay_LayoutElementArraySlice_Get( Clay_LayoutElementArraySlice *slice, int32_t index )
{
    return Clay__Array_RangeCheck( index, slice->length ) ? &slice->internalArray[index] : &Clay_LayoutElement_DEFAULT;
}

Clay_LayoutElement Clay_LayoutElementArray_RemoveSwapback( Clay_LayoutElementArray *array, int32_t index )
{
    if( Clay__Array_RangeCheck( index, array->length ) )
    {
        array->length--;
        Clay_LayoutElement removed  = array->internalArray[index];
        array->internalArray[index] = array->internalArray[array->length];
        return removed;
    }
    return Clay_LayoutElement_DEFAULT;
}

Clay_LayoutElement *Clay_LayoutElementArray_Set( Clay_LayoutElementArray *array, int32_t index, Clay_LayoutElement value )
{
    if( Clay__Array_RangeCheck( index, array->capacity ) )
    {
        array->internalArray[index] = value;
        array->length               = index < array->length ? array->length : index + 1;
        return &array->internalArray[index];
    }
    return nullptr;
}

Clay_LayoutElement *Clay_LayoutElementArray_Set_DontTouchLength( Clay_LayoutElementArray *array, int32_t index,
                                                                 Clay_LayoutElement value )
{
    if( Clay__Array_RangeCheck( index, array->capacity ) )
    {
        array->internalArray[index] = value;
        return &array->internalArray[index];
    }
    return nullptr;
}

Clay_ElementIdArray Clay_ElementIdArray_Allocate_Arena( int32_t capacity, Clay_Arena *arena )
{
    return Clay_ElementIdArray{ .capacity = capacity,
                                .length   = 0,
                                .internalArray =
                                    (Clay_ElementId *)Clay__Array_Allocate_Arena( capacity, sizeof( Clay_ElementId ), arena ) };
}
Clay_ElementId *Clay_ElementIdArray_Get( Clay_ElementIdArray *array, int32_t index )
{
    return Clay__Array_RangeCheck( index, array->length ) ? &array->internalArray[index] : &Clay_ElementId_DEFAULT;
}
Clay_ElementId Clay_ElementIdArray_GetValue( Clay_ElementIdArray *array, int32_t index )
{
    return Clay__Array_RangeCheck( index, array->length ) ? array->internalArray[index] : Clay_ElementId_DEFAULT;
}
Clay_ElementId *Clay_ElementIdArray_GetCheckCapacity( Clay_ElementIdArray *array, int32_t index )
{
    return Clay__Array_RangeCheck( index, array->capacity ) ? &array->internalArray[index] : &Clay_ElementId_DEFAULT;
}
Clay_ElementId *Clay_ElementIdArray_Add( Clay_ElementIdArray *array, Clay_ElementId item )
{
    if( Clay__Array_AddCapacityCheck( array->length, array->capacity ) )
    {
        array->internalArray[array->length++] = item;
        return &array->internalArray[array->length - 1];
    }
    return &Clay_ElementId_DEFAULT;
}
Clay_ElementId *Clay_ElementIdArraySlice_Get( Clay_ElementIdArraySlice *slice, int32_t index )
{
    return Clay__Array_RangeCheck( index, slice->length ) ? &slice->internalArray[index] : &Clay_ElementId_DEFAULT;
}
Clay_ElementId Clay_ElementIdArray_RemoveSwapback( Clay_ElementIdArray *array, int32_t index )
{
    if( Clay__Array_RangeCheck( index, array->length ) )
    {
        array->length--;
        Clay_ElementId removed      = array->internalArray[index];
        array->internalArray[index] = array->internalArray[array->length];
        return removed;
    }
    return Clay_ElementId_DEFAULT;
}
Clay_ElementId *Clay_ElementIdArray_Set( Clay_ElementIdArray *array, int32_t index, Clay_ElementId value )
{
    if( Clay__Array_RangeCheck( index, array->capacity ) )
    {
        array->internalArray[index] = value;
        array->length               = index < array->length ? array->length : index + 1;
        return &array->internalArray[index];
    }
    return nullptr;
}
Clay_ElementId *Clay_ElementIdArray_Set_DontTouchLength( Clay_ElementIdArray *array, int32_t index, Clay_ElementId value )
{
    if( Clay__Array_RangeCheck( index, array->capacity ) )
    {
        array->internalArray[index] = value;
        return &array->internalArray[index];
    }
    return nullptr;
}

Clay__StringArray Clay__StringArray_Allocate_Arena( int32_t capacity, Clay_Arena *arena )
{
    return Clay__StringArray{ .capacity      = capacity,
                              .length        = 0,
                              .internalArray = (Clay_String *)Clay__Array_Allocate_Arena( capacity, sizeof( Clay_String ), arena ) };
}
Clay_String *Clay__StringArray_Get( Clay__StringArray *array, int32_t index )
{
    return Clay__Array_RangeCheck( index, array->length ) ? &array->internalArray[index] : &Clay_String_DEFAULT;
}
Clay_String Clay__StringArray_GetValue( Clay__StringArray *array, int32_t index )
{
    return Clay__Array_RangeCheck( index, array->length ) ? array->internalArray[index] : Clay_String_DEFAULT;
}
Clay_String *Clay__StringArray_GetCheckCapacity( Clay__StringArray *array, int32_t index )
{
    return Clay__Array_RangeCheck( index, array->capacity ) ? &array->internalArray[index] : &Clay_String_DEFAULT;
}
Clay_String *Clay__StringArray_Add( Clay__StringArray *array, Clay_String item )
{
    if( Clay__Array_AddCapacityCheck( array->length, array->capacity ) )
    {
        array->internalArray[array->length++] = item;
        return &array->internalArray[array->length - 1];
    }
    return &Clay_String_DEFAULT;
}
Clay_String *Clay__StringArraySlice_Get( Clay__StringArraySlice *slice, int32_t index )
{
    return Clay__Array_RangeCheck( index, slice->length ) ? &slice->internalArray[index] : &Clay_String_DEFAULT;
}
Clay_String Clay__StringArray_RemoveSwapback( Clay__StringArray *array, int32_t index )
{
    if( Clay__Array_RangeCheck( index, array->length ) )
    {
        array->length--;
        Clay_String removed         = array->internalArray[index];
        array->internalArray[index] = array->internalArray[array->length];
        return removed;
    }
    return Clay_String_DEFAULT;
}
Clay_String *Clay__StringArray_Set( Clay__StringArray *array, int32_t index, Clay_String value )
{
    if( Clay__Array_RangeCheck( index, array->capacity ) )
    {
        array->internalArray[index] = value;
        array->length               = index < array->length ? array->length : index + 1;
        return &array->internalArray[index];
    }
    return nullptr;
}
Clay_String *Clay__StringArray_Set_DontTouchLength( Clay__StringArray *array, int32_t index, Clay_String value )
{
    if( Clay__Array_RangeCheck( index, array->capacity ) )
    {
        array->internalArray[index] = value;
        return &array->internalArray[index];
    }
    return nullptr;
}
Clay__LayoutElementTreeNodeArray Clay__LayoutElementTreeNodeArray_Allocate_Arena( int32_t capacity, Clay_Arena *arena )
{
    return Clay__LayoutElementTreeNodeArray{ .capacity      = capacity,
                                             .length        = 0,
                                             .internalArray = (Clay__LayoutElementTreeNode *)Clay__Array_Allocate_Arena(
                                                 capacity, sizeof( Clay__LayoutElementTreeNode ), arena ) };
}
Clay__LayoutElementTreeNode *Clay__LayoutElementTreeNodeArray_Get( Clay__LayoutElementTreeNodeArray *array, int32_t index )
{
    return Clay__Array_RangeCheck( index, array->length ) ? &array->internalArray[index] : &Clay__LayoutElementTreeNode_DEFAULT;
}
Clay__LayoutElementTreeNode Clay__LayoutElementTreeNodeArray_GetValue( Clay__LayoutElementTreeNodeArray *array, int32_t index )
{
    return Clay__Array_RangeCheck( index, array->length ) ? array->internalArray[index] : Clay__LayoutElementTreeNode_DEFAULT;
}
Clay__LayoutElementTreeNode *Clay__LayoutElementTreeNodeArray_GetCheckCapacity( Clay__LayoutElementTreeNodeArray *array,
                                                                                int32_t                           index )
{
    return Clay__Array_RangeCheck( index, array->capacity ) ? &array->internalArray[index] : &Clay__LayoutElementTreeNode_DEFAULT;
}
Clay__LayoutElementTreeNode *Clay__LayoutElementTreeNodeArray_Add( Clay__LayoutElementTreeNodeArray *array,
                                                                   Clay__LayoutElementTreeNode       item )
{
    if( Clay__Array_AddCapacityCheck( array->length, array->capacity ) )
    {
        array->internalArray[array->length++] = item;
        return &array->internalArray[array->length - 1];
    }
    return &Clay__LayoutElementTreeNode_DEFAULT;
}
Clay__LayoutElementTreeNode *Clay__LayoutElementTreeNodeArraySlice_Get( Clay__LayoutElementTreeNodeArraySlice *slice, int32_t index )
{
    return Clay__Array_RangeCheck( index, slice->length ) ? &slice->internalArray[index] : &Clay__LayoutElementTreeNode_DEFAULT;
}
Clay__LayoutElementTreeNode Clay__LayoutElementTreeNodeArray_RemoveSwapback( Clay__LayoutElementTreeNodeArray *array, int32_t index )
{
    if( Clay__Array_RangeCheck( index, array->length ) )
    {
        array->length--;
        Clay__LayoutElementTreeNode removed = array->internalArray[index];
        array->internalArray[index]         = array->internalArray[array->length];
        return removed;
    }
    return Clay__LayoutElementTreeNode_DEFAULT;
}
Clay__LayoutElementTreeNode *Clay__LayoutElementTreeNodeArray_Set( Clay__LayoutElementTreeNodeArray *array, int32_t index,
                                                                   Clay__LayoutElementTreeNode value )
{
    if( Clay__Array_RangeCheck( index, array->capacity ) )
    {
        array->internalArray[index] = value;
        array->length               = index < array->length ? array->length : index + 1;
        return &array->internalArray[index];
    }
    return nullptr;
}
Clay__LayoutElementTreeNode *Clay__LayoutElementTreeNodeArray_Set_DontTouchLength( Clay__LayoutElementTreeNodeArray *array,
                                                                                   int32_t index, Clay__LayoutElementTreeNode value )
{
    if( Clay__Array_RangeCheck( index, array->capacity ) )
    {
        array->internalArray[index] = value;
        return &array->internalArray[index];
    }
    return nullptr;
}

Clay__LayoutElementTreeRootArray Clay__LayoutElementTreeRootArray_Allocate_Arena( int32_t capacity, Clay_Arena *arena )
{
    return Clay__LayoutElementTreeRootArray{ .capacity      = capacity,
                                             .length        = 0,
                                             .internalArray = (Clay__LayoutElementTreeRoot *)Clay__Array_Allocate_Arena(
                                                 capacity, sizeof( Clay__LayoutElementTreeRoot ), arena ) };
}
Clay__LayoutElementTreeRoot *Clay__LayoutElementTreeRootArray_Get( Clay__LayoutElementTreeRootArray *array, int32_t index )
{
    return Clay__Array_RangeCheck( index, array->length ) ? &array->internalArray[index] : &Clay__LayoutElementTreeRoot_DEFAULT;
}
Clay__LayoutElementTreeRoot Clay__LayoutElementTreeRootArray_GetValue( Clay__LayoutElementTreeRootArray *array, int32_t index )
{
    return Clay__Array_RangeCheck( index, array->length ) ? array->internalArray[index] : Clay__LayoutElementTreeRoot_DEFAULT;
}
Clay__LayoutElementTreeRoot *Clay__LayoutElementTreeRootArray_GetCheckCapacity( Clay__LayoutElementTreeRootArray *array,
                                                                                int32_t                           index )
{
    return Clay__Array_RangeCheck( index, array->capacity ) ? &array->internalArray[index] : &Clay__LayoutElementTreeRoot_DEFAULT;
}
Clay__LayoutElementTreeRoot *Clay__LayoutElementTreeRootArray_Add( Clay__LayoutElementTreeRootArray *array,
                                                                   Clay__LayoutElementTreeRoot       item )
{
    if( Clay__Array_AddCapacityCheck( array->length, array->capacity ) )
    {
        array->internalArray[array->length++] = item;
        return &array->internalArray[array->length - 1];
    }
    return &Clay__LayoutElementTreeRoot_DEFAULT;
}
Clay__LayoutElementTreeRoot *Clay__LayoutElementTreeRootArraySlice_Get( Clay__LayoutElementTreeRootArraySlice *slice, int32_t index )
{
    return Clay__Array_RangeCheck( index, slice->length ) ? &slice->internalArray[index] : &Clay__LayoutElementTreeRoot_DEFAULT;
}
Clay__LayoutElementTreeRoot Clay__LayoutElementTreeRootArray_RemoveSwapback( Clay__LayoutElementTreeRootArray *array, int32_t index )
{
    if( Clay__Array_RangeCheck( index, array->length ) )
    {
        array->length--;
        Clay__LayoutElementTreeRoot removed = array->internalArray[index];
        array->internalArray[index]         = array->internalArray[array->length];
        return removed;
    }
    return Clay__LayoutElementTreeRoot_DEFAULT;
}
Clay__LayoutElementTreeRoot *Clay__LayoutElementTreeRootArray_Set( Clay__LayoutElementTreeRootArray *array, int32_t index,
                                                                   Clay__LayoutElementTreeRoot value )
{
    if( Clay__Array_RangeCheck( index, array->capacity ) )
    {
        array->internalArray[index] = value;
        array->length               = index < array->length ? array->length : index + 1;
        return &array->internalArray[index];
    }
    return nullptr;
}
Clay__LayoutElementTreeRoot *Clay__LayoutElementTreeRootArray_Set_DontTouchLength( Clay__LayoutElementTreeRootArray *array,
                                                                                   int32_t index, Clay__LayoutElementTreeRoot value )
{
    if( Clay__Array_RangeCheck( index, array->capacity ) )
    {
        array->internalArray[index] = value;
        return &array->internalArray[index];
    }
    return nullptr;
}

Clay__LayoutElementHashMapItemArray Clay__LayoutElementHashMapItemArray_Allocate_Arena( int32_t capacity, Clay_Arena *arena )
{
    return Clay__LayoutElementHashMapItemArray{ .capacity      = capacity,
                                                .length        = 0,
                                                .internalArray = (Clay_LayoutElementHashMapItem *)Clay__Array_Allocate_Arena(
                                                    capacity, sizeof( Clay_LayoutElementHashMapItem ), arena ) };
}
Clay_LayoutElementHashMapItem *Clay__LayoutElementHashMapItemArray_Get( Clay__LayoutElementHashMapItemArray *array, int32_t index )
{
    return Clay__Array_RangeCheck( index, array->length ) ? &array->internalArray[index] : &Clay_LayoutElementHashMapItem_DEFAULT;
}
Clay_LayoutElementHashMapItem Clay__LayoutElementHashMapItemArray_GetValue( Clay__LayoutElementHashMapItemArray *array, int32_t index )
{
    return Clay__Array_RangeCheck( index, array->length ) ? array->internalArray[index] : Clay_LayoutElementHashMapItem_DEFAULT;
}
Clay_LayoutElementHashMapItem *Clay__LayoutElementHashMapItemArray_GetCheckCapacity( Clay__LayoutElementHashMapItemArray *array,
                                                                                     int32_t                              index )
{
    return Clay__Array_RangeCheck( index, array->capacity ) ? &array->internalArray[index] : &Clay_LayoutElementHashMapItem_DEFAULT;
}
Clay_LayoutElementHashMapItem *Clay__LayoutElementHashMapItemArray_Add( Clay__LayoutElementHashMapItemArray *array,
                                                                        Clay_LayoutElementHashMapItem        item )
{
    if( Clay__Array_AddCapacityCheck( array->length, array->capacity ) )
    {
        array->internalArray[array->length++] = item;
        return &array->internalArray[array->length - 1];
    }
    return &Clay_LayoutElementHashMapItem_DEFAULT;
}
Clay_LayoutElementHashMapItem *Clay__LayoutElementHashMapItemArraySlice_Get( Clay__LayoutElementHashMapItemArraySlice *slice,
                                                                             int32_t                                   index )
{
    return Clay__Array_RangeCheck( index, slice->length ) ? &slice->internalArray[index] : &Clay_LayoutElementHashMapItem_DEFAULT;
}
Clay_LayoutElementHashMapItem Clay__LayoutElementHashMapItemArray_RemoveSwapback( Clay__LayoutElementHashMapItemArray *array,
                                                                                  int32_t                              index )
{
    if( Clay__Array_RangeCheck( index, array->length ) )
    {
        array->length--;
        Clay_LayoutElementHashMapItem removed = array->internalArray[index];
        array->internalArray[index]           = array->internalArray[array->length];
        return removed;
    }
    return Clay_LayoutElementHashMapItem_DEFAULT;
}
Clay_LayoutElementHashMapItem *Clay__LayoutElementHashMapItemArray_Set( Clay__LayoutElementHashMapItemArray *array, int32_t index,
                                                                        Clay_LayoutElementHashMapItem value )
{
    if( Clay__Array_RangeCheck( index, array->capacity ) )
    {
        array->internalArray[index] = value;
        array->length               = index < array->length ? array->length : index + 1;
        return &array->internalArray[index];
    }
    return nullptr;
}
Clay_LayoutElementHashMapItem *Clay__LayoutElementHashMapItemArray_Set_DontTouchLength( Clay__LayoutElementHashMapItemArray *array,
                                                                                        int32_t                              index,
                                                                                        Clay_LayoutElementHashMapItem        value )
{
    if( Clay__Array_RangeCheck( index, array->capacity ) )
    {
        array->internalArray[index] = value;
        return &array->internalArray[index];
    }
    return nullptr;
}

Clay__MeasuredWordArray Clay__MeasuredWordArray_Allocate_Arena( int32_t capacity, Clay_Arena *arena )
{
    return Clay__MeasuredWordArray{
        .capacity      = capacity,
        .length        = 0,
        .internalArray = (Clay__MeasuredWord *)Clay__Array_Allocate_Arena( capacity, sizeof( Clay__MeasuredWord ), arena ) };
}
Clay__MeasuredWord *Clay__MeasuredWordArray_Get( Clay__MeasuredWordArray *array, int32_t index )
{
    return Clay__Array_RangeCheck( index, array->length ) ? &array->internalArray[index] : &Clay__MeasuredWord_DEFAULT;
}
Clay__MeasuredWord Clay__MeasuredWordArray_GetValue( Clay__MeasuredWordArray *array, int32_t index )
{
    return Clay__Array_RangeCheck( index, array->length ) ? array->internalArray[index] : Clay__MeasuredWord_DEFAULT;
}
Clay__MeasuredWord *Clay__MeasuredWordArray_GetCheckCapacity( Clay__MeasuredWordArray *array, int32_t index )
{
    return Clay__Array_RangeCheck( index, array->capacity ) ? &array->internalArray[index] : &Clay__MeasuredWord_DEFAULT;
}
Clay__MeasuredWord *Clay__MeasuredWordArray_Add( Clay__MeasuredWordArray *array, Clay__MeasuredWord item )
{
    if( Clay__Array_AddCapacityCheck( array->length, array->capacity ) )
    {
        array->internalArray[array->length++] = item;
        return &array->internalArray[array->length - 1];
    }
    return &Clay__MeasuredWord_DEFAULT;
}
Clay__MeasuredWord *Clay__MeasuredWordArraySlice_Get( Clay__MeasuredWordArraySlice *slice, int32_t index )
{
    return Clay__Array_RangeCheck( index, slice->length ) ? &slice->internalArray[index] : &Clay__MeasuredWord_DEFAULT;
}
Clay__MeasuredWord Clay__MeasuredWordArray_RemoveSwapback( Clay__MeasuredWordArray *array, int32_t index )
{
    if( Clay__Array_RangeCheck( index, array->length ) )
    {
        array->length--;
        Clay__MeasuredWord removed  = array->internalArray[index];
        array->internalArray[index] = array->internalArray[array->length];
        return removed;
    }
    return Clay__MeasuredWord_DEFAULT;
}
Clay__MeasuredWord *Clay__MeasuredWordArray_Set( Clay__MeasuredWordArray *array, int32_t index, Clay__MeasuredWord value )
{
    if( Clay__Array_RangeCheck( index, array->capacity ) )
    {
        array->internalArray[index] = value;
        array->length               = index < array->length ? array->length : index + 1;
        return &array->internalArray[index];
    }
    return nullptr;
}
Clay__MeasuredWord *Clay__MeasuredWordArray_Set_DontTouchLength( Clay__MeasuredWordArray *array, int32_t index,
                                                                 Clay__MeasuredWord value )
{
    if( Clay__Array_RangeCheck( index, array->capacity ) )
    {
        array->internalArray[index] = value;
        return &array->internalArray[index];
    }
    return nullptr;
}

Clay__MeasureTextCacheItemArray Clay__MeasureTextCacheItemArray_Allocate_Arena( int32_t capacity, Clay_Arena *arena )
{
    return Clay__MeasureTextCacheItemArray{ .capacity      = capacity,
                                            .length        = 0,
                                            .internalArray = (Clay__MeasureTextCacheItem *)Clay__Array_Allocate_Arena(
                                                capacity, sizeof( Clay__MeasureTextCacheItem ), arena ) };
}
Clay__MeasureTextCacheItem *Clay__MeasureTextCacheItemArray_Get( Clay__MeasureTextCacheItemArray *array, int32_t index )
{
    return Clay__Array_RangeCheck( index, array->length ) ? &array->internalArray[index] : &Clay__MeasureTextCacheItem_DEFAULT;
}
Clay__MeasureTextCacheItem Clay__MeasureTextCacheItemArray_GetValue( Clay__MeasureTextCacheItemArray *array, int32_t index )
{
    return Clay__Array_RangeCheck( index, array->length ) ? array->internalArray[index] : Clay__MeasureTextCacheItem_DEFAULT;
}
Clay__MeasureTextCacheItem *Clay__MeasureTextCacheItemArray_GetCheckCapacity( Clay__MeasureTextCacheItemArray *array, int32_t index )
{
    return Clay__Array_RangeCheck( index, array->capacity ) ? &array->internalArray[index] : &Clay__MeasureTextCacheItem_DEFAULT;
}
Clay__MeasureTextCacheItem *Clay__MeasureTextCacheItemArray_Add( Clay__MeasureTextCacheItemArray *array,
                                                                 Clay__MeasureTextCacheItem       item )
{
    if( Clay__Array_AddCapacityCheck( array->length, array->capacity ) )
    {
        array->internalArray[array->length++] = item;
        return &array->internalArray[array->length - 1];
    }
    return &Clay__MeasureTextCacheItem_DEFAULT;
}
Clay__MeasureTextCacheItem *Clay__MeasureTextCacheItemArraySlice_Get( Clay__MeasureTextCacheItemArraySlice *slice, int32_t index )
{
    return Clay__Array_RangeCheck( index, slice->length ) ? &slice->internalArray[index] : &Clay__MeasureTextCacheItem_DEFAULT;
}
Clay__MeasureTextCacheItem Clay__MeasureTextCacheItemArray_RemoveSwapback( Clay__MeasureTextCacheItemArray *array, int32_t index )
{
    if( Clay__Array_RangeCheck( index, array->length ) )
    {
        array->length--;
        Clay__MeasureTextCacheItem removed = array->internalArray[index];
        array->internalArray[index]        = array->internalArray[array->length];
        return removed;
    }
    return Clay__MeasureTextCacheItem_DEFAULT;
}
Clay__MeasureTextCacheItem *Clay__MeasureTextCacheItemArray_Set( Clay__MeasureTextCacheItemArray *array, int32_t index,
                                                                 Clay__MeasureTextCacheItem value )
{
    if( Clay__Array_RangeCheck( index, array->capacity ) )
    {
        array->internalArray[index] = value;
        array->length               = index < array->length ? array->length : index + 1;
        return &array->internalArray[index];
    }
    return nullptr;
}
Clay__MeasureTextCacheItem *Clay__MeasureTextCacheItemArray_Set_DontTouchLength( Clay__MeasureTextCacheItemArray *array, int32_t index,
                                                                                 Clay__MeasureTextCacheItem value )
{
    if( Clay__Array_RangeCheck( index, array->capacity ) )
    {
        array->internalArray[index] = value;
        return &array->internalArray[index];
    }
    return nullptr;
}
Clay__ScrollContainerDataInternalArray Clay__ScrollContainerDataInternalArray_Allocate_Arena( int32_t capacity, Clay_Arena *arena )
{
    return Clay__ScrollContainerDataInternalArray{ .capacity      = capacity,
                                                   .length        = 0,
                                                   .internalArray = (Clay__ScrollContainerDataInternal *)Clay__Array_Allocate_Arena(
                                                       capacity, sizeof( Clay__ScrollContainerDataInternal ), arena ) };
}
Clay__ScrollContainerDataInternal *Clay__ScrollContainerDataInternalArray_Get( Clay__ScrollContainerDataInternalArray *array,
                                                                               int32_t                                 index )
{
    return Clay__Array_RangeCheck( index, array->length ) ? &array->internalArray[index] : &Clay__ScrollContainerDataInternal_DEFAULT;
}
Clay__ScrollContainerDataInternal Clay__ScrollContainerDataInternalArray_GetValue( Clay__ScrollContainerDataInternalArray *array,
                                                                                   int32_t                                 index )
{
    return Clay__Array_RangeCheck( index, array->length ) ? array->internalArray[index] : Clay__ScrollContainerDataInternal_DEFAULT;
}
Clay__ScrollContainerDataInternal *
Clay__ScrollContainerDataInternalArray_GetCheckCapacity( Clay__ScrollContainerDataInternalArray *array, int32_t index )
{
    return Clay__Array_RangeCheck( index, array->capacity ) ? &array->internalArray[index]
                                                            : &Clay__ScrollContainerDataInternal_DEFAULT;
}
Clay__ScrollContainerDataInternal *Clay__ScrollContainerDataInternalArray_Add( Clay__ScrollContainerDataInternalArray *array,
                                                                               Clay__ScrollContainerDataInternal       item )
{
    if( Clay__Array_AddCapacityCheck( array->length, array->capacity ) )
    {
        array->internalArray[array->length++] = item;
        return &array->internalArray[array->length - 1];
    }
    return &Clay__ScrollContainerDataInternal_DEFAULT;
}
Clay__ScrollContainerDataInternal *Clay__ScrollContainerDataInternalArraySlice_Get( Clay__ScrollContainerDataInternalArraySlice *slice,
                                                                                    int32_t index )
{
    return Clay__Array_RangeCheck( index, slice->length ) ? &slice->internalArray[index] : &Clay__ScrollContainerDataInternal_DEFAULT;
}
Clay__ScrollContainerDataInternal Clay__ScrollContainerDataInternalArray_RemoveSwapback( Clay__ScrollContainerDataInternalArray *array,
                                                                                         int32_t index )
{
    if( Clay__Array_RangeCheck( index, array->length ) )
    {
        array->length--;
        Clay__ScrollContainerDataInternal removed = array->internalArray[index];
        array->internalArray[index]               = array->internalArray[array->length];
        return removed;
    }
    return Clay__ScrollContainerDataInternal_DEFAULT;
}
Clay__ScrollContainerDataInternal *Clay__ScrollContainerDataInternalArray_Set( Clay__ScrollContainerDataInternalArray *array,
                                                                               int32_t index, Clay__ScrollContainerDataInternal value )
{
    if( Clay__Array_RangeCheck( index, array->capacity ) )
    {
        array->internalArray[index] = value;
        array->length               = index < array->length ? array->length : index + 1;
        return &array->internalArray[index];
    }
    return nullptr;
}
Clay__ScrollContainerDataInternal *
Clay__ScrollContainerDataInternalArray_Set_DontTouchLength( Clay__ScrollContainerDataInternalArray *array, int32_t index,
                                                            Clay__ScrollContainerDataInternal value )
{
    if( Clay__Array_RangeCheck( index, array->capacity ) )
    {
        array->internalArray[index] = value;
        return &array->internalArray[index];
    }
    return nullptr;
}

Clay__TransitionDataInternalArray Clay__TransitionDataInternalArray_Allocate_Arena( int32_t capacity, Clay_Arena *arena )
{
    return Clay__TransitionDataInternalArray{ .capacity      = capacity,
                                              .length        = 0,
                                              .internalArray = (Clay__TransitionDataInternal *)Clay__Array_Allocate_Arena(
                                                  capacity, sizeof( Clay__TransitionDataInternal ), arena ) };
}
Clay__TransitionDataInternal *Clay__TransitionDataInternalArray_Get( Clay__TransitionDataInternalArray *array, int32_t index )
{
    return Clay__Array_RangeCheck( index, array->length ) ? &array->internalArray[index] : &Clay__TransitionDataInternal_DEFAULT;
}
Clay__TransitionDataInternal Clay__TransitionDataInternalArray_GetValue( Clay__TransitionDataInternalArray *array, int32_t index )
{
    return Clay__Array_RangeCheck( index, array->length ) ? array->internalArray[index] : Clay__TransitionDataInternal_DEFAULT;
}
Clay__TransitionDataInternal *Clay__TransitionDataInternalArray_GetCheckCapacity( Clay__TransitionDataInternalArray *array,
                                                                                  int32_t                            index )
{
    return Clay__Array_RangeCheck( index, array->capacity ) ? &array->internalArray[index] : &Clay__TransitionDataInternal_DEFAULT;
}
Clay__TransitionDataInternal *Clay__TransitionDataInternalArray_Add( Clay__TransitionDataInternalArray *array,
                                                                     Clay__TransitionDataInternal       item )
{
    if( Clay__Array_AddCapacityCheck( array->length, array->capacity ) )
    {
        array->internalArray[array->length++] = item;
        return &array->internalArray[array->length - 1];
    }
    return &Clay__TransitionDataInternal_DEFAULT;
}
Clay__TransitionDataInternal *Clay__TransitionDataInternalArraySlice_Get( Clay__TransitionDataInternalArraySlice *slice,
                                                                          int32_t                                 index )
{
    return Clay__Array_RangeCheck( index, slice->length ) ? &slice->internalArray[index] : &Clay__TransitionDataInternal_DEFAULT;
}
Clay__TransitionDataInternal Clay__TransitionDataInternalArray_RemoveSwapback( Clay__TransitionDataInternalArray *array,
                                                                               int32_t                            index )
{
    if( Clay__Array_RangeCheck( index, array->length ) )
    {
        array->length--;
        Clay__TransitionDataInternal removed = array->internalArray[index];
        array->internalArray[index]          = array->internalArray[array->length];
        return removed;
    }
    return Clay__TransitionDataInternal_DEFAULT;
}
Clay__TransitionDataInternal *Clay__TransitionDataInternalArray_Set( Clay__TransitionDataInternalArray *array, int32_t index,
                                                                     Clay__TransitionDataInternal value )
{
    if( Clay__Array_RangeCheck( index, array->capacity ) )
    {
        array->internalArray[index] = value;
        array->length               = index < array->length ? array->length : index + 1;
        return &array->internalArray[index];
    }
    return nullptr;
}
Clay__TransitionDataInternal *Clay__TransitionDataInternalArray_Set_DontTouchLength( Clay__TransitionDataInternalArray *array,
                                                                                     int32_t                            index,
                                                                                     Clay__TransitionDataInternal       value )
{
    if( Clay__Array_RangeCheck( index, array->capacity ) )
    {
        array->internalArray[index] = value;
        return &array->internalArray[index];
    }
    return nullptr;
}

Clay_RenderCommandArray Clay_RenderCommandArray_Allocate_Arena( int32_t capacity, Clay_Arena *arena )
{
    return Clay_RenderCommandArray{
        .capacity      = capacity,
        .length        = 0,
        .internalArray = (Clay_RenderCommand *)Clay__Array_Allocate_Arena( capacity, sizeof( Clay_RenderCommand ), arena ) };
}
Clay_RenderCommand *Clay_RenderCommandArray_Get( Clay_RenderCommandArray *array, int32_t index )
{
    return Clay__Array_RangeCheck( index, array->length ) ? &array->internalArray[index] : &Clay_RenderCommand_DEFAULT;
}
Clay_RenderCommand Clay_RenderCommandArray_GetValue( Clay_RenderCommandArray *array, int32_t index )
{
    return Clay__Array_RangeCheck( index, array->length ) ? array->internalArray[index] : Clay_RenderCommand_DEFAULT;
}
Clay_RenderCommand *Clay_RenderCommandArray_GetCheckCapacity( Clay_RenderCommandArray *array, int32_t index )
{
    return Clay__Array_RangeCheck( index, array->capacity ) ? &array->internalArray[index] : &Clay_RenderCommand_DEFAULT;
}
Clay_RenderCommand *Clay_RenderCommandArray_Add( Clay_RenderCommandArray *array, Clay_RenderCommand item )
{
    if( Clay__Array_AddCapacityCheck( array->length, array->capacity ) )
    {
        array->internalArray[array->length++] = item;
        return &array->internalArray[array->length - 1];
    }
    return &Clay_RenderCommand_DEFAULT;
}
Clay_RenderCommand *Clay_RenderCommandArraySlice_Get( Clay_RenderCommandArraySlice *slice, int32_t index )
{
    return Clay__Array_RangeCheck( index, slice->length ) ? &slice->internalArray[index] : &Clay_RenderCommand_DEFAULT;
}
Clay_RenderCommand Clay_RenderCommandArray_RemoveSwapback( Clay_RenderCommandArray *array, int32_t index )
{
    if( Clay__Array_RangeCheck( index, array->length ) )
    {
        array->length--;
        Clay_RenderCommand removed  = array->internalArray[index];
        array->internalArray[index] = array->internalArray[array->length];
        return removed;
    }
    return Clay_RenderCommand_DEFAULT;
}
Clay_RenderCommand *Clay_RenderCommandArray_Set( Clay_RenderCommandArray *array, int32_t index, Clay_RenderCommand value )
{
    if( Clay__Array_RangeCheck( index, array->capacity ) )
    {
        array->internalArray[index] = value;
        array->length               = index < array->length ? array->length : index + 1;
        return &array->internalArray[index];
    }
    return nullptr;
}
Clay_RenderCommand *Clay_RenderCommandArray_Set_DontTouchLength( Clay_RenderCommandArray *array, int32_t index,
                                                                 Clay_RenderCommand value )
{
    if( Clay__Array_RangeCheck( index, array->capacity ) )
    {
        array->internalArray[index] = value;
        return &array->internalArray[index];
    }
    return nullptr;
}
