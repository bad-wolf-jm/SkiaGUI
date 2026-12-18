#include "clay_context.h"
#include "clay_types.h"
#include <cstdint>

namespace Clay
{
    namespace
    {
        bool RangeCheck( int32_t index, int32_t length )
        {
            if( index < length && index >= 0 )
                return true;

            Clay_Context *context = GetCurrentContext();
            context->errorHandler.errorHandlerFunction( CLAY__INIT( Clay_ErrorData ){
                .errorType = CLAY_ERROR_TYPE_INTERNAL_ERROR,
                .errorText = CLAY_STRING(
                    "Clay attempted to make an out of bounds array access. This is an internal error and is likely a bug." ),
                .userData = context->errorHandler.userData } );
            return false;
        }

        bool AddCapacityCheck( int32_t length, int32_t capacity )
        {
            if( length < capacity )
                return true;

            Clay_Context *context = GetCurrentContext();
            context->errorHandler.errorHandlerFunction( CLAY__INIT( Clay_ErrorData ){
                .errorType = CLAY_ERROR_TYPE_INTERNAL_ERROR,
                .errorText = CLAY_STRING(
                    "Clay attempted to make an out of bounds array access. This is an internal error and is likely a bug." ),
                .userData = context->errorHandler.userData } );
            return false;
        }
    } // namespace

    template <typename _Ty>
    struct Array
    {
        int32_t capacity;
        int32_t length;
        _Ty    *internalArray;
    };

    template <typename _Ty>
    struct ArraySlice
    {
        int32_t length;
        _Ty    *internalArray;
    };

    template <typename _Ty>
    _Ty DEFAULT = {};

    template <typename _Ty>
    Array<_Ty> Allocate_Arena( int32_t capacity, Clay_Arena *arena )
    {
        return Array<_Ty>{
            .capacity = capacity, .length = 0, .internalArray = (_Ty *)Clay__Array_Allocate_Arena( capacity, sizeof( _Ty ), arena ) };
    }

    template <typename _Ty>
    _Ty *Array_Get( Array<_Ty> *array, int32_t index )
    {
        return RangeCheck( index, array->length ) ? &array->internalArray[index] : &DEFAULT<_Ty>;
    }

    template <typename _Ty>
    _Ty Array_GetValue( Array<_Ty> *array, int32_t index )
    {
        return RangeCheck( index, array->length ) ? array->internalArray[index] : DEFAULT<_Ty>;
    }

    template <typename _Ty>
    _Ty *Array_GetCheckCapacity( Array<_Ty> *array, int32_t index )
    {
        return RangeCheck( index, array->capacity ) ? &array->internalArray[index] : &DEFAULT<_Ty>;
    }

    template <typename _Ty>
    _Ty *Array_Add( Array<_Ty> *array, _Ty item )
    {
        if( AddCapacityCheck( array->length, array->capacity ) )
        {
            array->internalArray[array->length++] = item;
            return &array->internalArray[array->length - 1];
        }

        return &DEFAULT<_Ty>;
    }

    template <typename _Ty>
    _Ty *ArraySlice_Get( ArraySlice<_Ty> *slice, int32_t index )
    {
        return RangeCheck( index, slice->length ) ? &slice->internalArray[index] : &DEFAULT<_Ty>;
    }

    template <typename _Ty>
    _Ty Array_RemoveSwapback( Array<_Ty> *array, int32_t index )
    {
        if( RangeCheck( index, array->length ) )
        {
            array->length--;
            _Ty removed                 = array->internalArray[index];
            array->internalArray[index] = array->internalArray[array->length];
            return removed;
        }
        return DEFAULT<_Ty>;
    }

    template <typename _Ty>
    _Ty *Array_Set( Array<_Ty> *array, int32_t index, _Ty value )
    {
        if( RangeCheck( index, array->capacity ) )
        {
            array->internalArray[index] = value;
            array->length               = index < array->length ? array->length : index + 1;
            return &array->internalArray[index];
        }

        return DEFAULT<_Ty>;
    }

    template <typename _Ty>
    _Ty *Array_Set_DontTouchLength( Array<_Ty> *array, int32_t index, _Ty value )
    {
        if( RangeCheck( index, array->capacity ) )
        {
            array->internalArray[index] = value;
            return &array->internalArray[index];
        }

        return DEFAULT<_Ty>;
    }
} // namespace Clay
