#pragma once

// #include "clay_types.h"
#include "clay_arena.h"
#include "clay_context.h"
#include <cstdint>

namespace Clay
{
    namespace
    {
        bool RangeCheck( int32_t index, int32_t length )
        {
            if( index < length && index >= 0 )
                return true;

            // Clay_Context *context = Clay::GetCurrentContext();
            // context->errorHandler.errorHandlerFunction( CLAY__INIT( Clay_ErrorData ){
            //     .errorType = CLAY_ERROR_TYPE_INTERNAL_ERROR,
            //     .errorText = CLAY_STRING(
            //         "Clay attempted to make an out of bounds array access. This is an internal error and is likely a bug." ),
            //     .userData = context->errorHandler.userData } );
            return false;
        }

        bool AddCapacityCheck( int32_t length, int32_t capacity )
        {
            if( length < capacity )
                return true;

            Clay_Context *context = Clay::GetCurrentContext();
            // context->errorHandler.errorHandlerFunction( CLAY__INIT( Clay_ErrorData ){
            //     .errorType = CLAY_ERROR_TYPE_INTERNAL_ERROR,
            //     .errorText = CLAY_STRING(
            //         "Clay attempted to make an out of bounds array access. This is an internal error and is likely a bug." ),
            //     .userData = context->errorHandler.userData } );
            return false;
        }
    } // namespace

    template <typename _ElementType>
    struct Array
    {
        int32_t       capacity;
        int32_t       length;
        _ElementType *internalArray;
    };

    template <typename _ElementType>
    struct Slice
    {
        int32_t       length;
        _ElementType *internalArray;
    };

    template <typename _ElementType>
    struct DEFAULT
    {
        static _ElementType value;
    };

    template <typename _ElementType>
    _ElementType DEFAULT<_ElementType>::value{};

    template <typename _ElementType>
    Array<_ElementType> Array_Allocate_Arena( int32_t capacity, Clay_Arena *arena )
    {
        return Array<_ElementType>{ .capacity      = capacity,
                                    .length        = 0,
                                    .internalArray = (_ElementType *)Clay__Array_Allocate_Arena( capacity, sizeof( bool ), arena ) };
    }

    template <typename _ElementType>
    _ElementType *Array_Get( Array<_ElementType> *array, int32_t index )
    {
        return RangeCheck( index, array->length ) ? &array->internalArray[index] : &DEFAULT<_ElementType>::value;
    }

    template <typename _ElementType>
    _ElementType Array_GetValue( Array<_ElementType> *array, int32_t index )
    {
        return RangeCheck( index, array->length ) ? array->internalArray[index] : DEFAULT<_ElementType>::value;
    }

    template <typename _ElementType>
    _ElementType *Array_GetCheckCapacity( Array<_ElementType> *array, int32_t index )
    {
        return RangeCheck( index, array->capacity ) ? &array->internalArray[index] : &DEFAULT<_ElementType>::value;
    }

    template <typename _ElementType>
    _ElementType *Array_Add( Array<_ElementType> *array, _ElementType item )
    {
        if( AddCapacityCheck( array->length, array->capacity ) )
        {
            array->internalArray[array->length++] = item;
            return &array->internalArray[array->length - 1];
        }
        return &DEFAULT<_ElementType>::value;
    }

    template <typename _ElementType>
    _ElementType *ArraySlice_Get( Slice<_ElementType> *slice, int32_t index )
    {
        return RangeCheck( index, slice->length ) ? &slice->internalArray[index] : &DEFAULT<_ElementType>::value;
    }

    template <typename _ElementType>
    _ElementType Array_RemoveSwapback( Array<_ElementType> *array, int32_t index )
    {
        if( RangeCheck( index, array->length ) )
        {
            array->length--;
            auto removed                = array->internalArray[index];
            array->internalArray[index] = array->internalArray[array->length];
            return removed;
        }
        return DEFAULT<_ElementType>::value;
    }

    template <typename _ElementType>
    _ElementType *Array_Set( Array<_ElementType> *array, int32_t index, _ElementType value )
    {
        if( RangeCheck( index, array->capacity ) )
        {
            array->internalArray[index] = value;
            array->length               = index < array->length ? array->length : index + 1;
            return &array->internalArray[index];
        }
        return nullptr;
    }

    template <typename _ElementType>
    _ElementType *Array_Set_DontTouchLength( Array<_ElementType> *array, int32_t index, _ElementType value )
    {
        if( RangeCheck( index, array->capacity ) )
        {
            array->internalArray[index] = value;
            return &array->internalArray[index];
        }
        return nullptr;
    }
} // namespace Clay
