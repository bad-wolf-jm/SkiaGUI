#pragma once

// #include "clay_types.h"
#include "clay_arena.h"
#include "clay_context.h"
#include <cstdint>

namespace Clay
{
    namespace Internal
    {
        bool RangeCheck( int32_t index, int32_t length );
        bool AddCapacityCheck( int32_t length, int32_t capacity );
    } // namespace Internal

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

    // template <typename _ElementType>
    // struct DEFAULT
    // {
    //     static _ElementType value;
    // };

    template <typename _ElementType>
    _ElementType DEFAULT = {};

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
        return Internal::RangeCheck( index, array->length ) ? &array->internalArray[index] : &DEFAULT<_ElementType>;
    }

    template <typename _ElementType>
    _ElementType Array_GetValue( Array<_ElementType> *array, int32_t index )
    {
        return Internal::RangeCheck( index, array->length ) ? array->internalArray[index] : DEFAULT<_ElementType>;
    }

    template <typename _ElementType>
    _ElementType *Array_GetCheckCapacity( Array<_ElementType> *array, int32_t index )
    {
        return Internal::RangeCheck( index, array->capacity ) ? &array->internalArray[index] : &DEFAULT<_ElementType>;
    }

    template <typename _ElementType>
    _ElementType *Array_Add( Array<_ElementType> *array, _ElementType item )
    {
        if( Internal::AddCapacityCheck( array->length, array->capacity ) )
        {
            array->internalArray[array->length++] = item;
            return &array->internalArray[array->length - 1];
        }
        return &DEFAULT<_ElementType>;
    }

    template <typename _ElementType>
    _ElementType *ArraySlice_Get( Slice<_ElementType> *slice, int32_t index )
    {
        return Internal::RangeCheck( index, slice->length ) ? &slice->internalArray[index] : &DEFAULT<_ElementType>;
    }

    template <typename _ElementType>
    _ElementType Array_RemoveSwapback( Array<_ElementType> *array, int32_t index )
    {
        if( Internal::RangeCheck( index, array->length ) )
        {
            array->length--;
            auto removed                = array->internalArray[index];
            array->internalArray[index] = array->internalArray[array->length];
            return removed;
        }
        return DEFAULT<_ElementType>;
    }

    template <typename _ElementType>
    _ElementType *Array_Set( Array<_ElementType> *array, int32_t index, _ElementType value )
    {
        if( Internal::RangeCheck( index, array->capacity ) )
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
        if( Internal::RangeCheck( index, array->capacity ) )
        {
            array->internalArray[index] = value;
            return &array->internalArray[index];
        }
        return nullptr;
    }
} // namespace Clay
