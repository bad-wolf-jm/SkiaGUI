#pragma once

// These macros exist to allow the CLAY() macro to be called both with an inline struct definition, such as
// CLAY({ .id = something... });
// As well as by passing a predefined declaration struct
// Clay_ElementDeclaration declarationStruct = ...
// CLAY(declarationStruct);
#define CLAY__WRAPPER_TYPE( type ) Clay__##type##Wrapper
#define CLAY__WRAPPER_STRUCT( type ) \
    typedef struct                   \
    {                                \
        type wrapped;                \
    } CLAY__WRAPPER_TYPE( type )

// The below functions define array bounds checking and convenience functions for a provided type.
#define CLAY__ARRAY_DEFINE_FUNCTIONS( typeName, arrayName )                                                                  \
                                                                                                                             \
    typedef struct                                                                                                           \
    {                                                                                                                        \
        int32_t   length;                                                                                                    \
        typeName *internalArray;                                                                                             \
    } arrayName##Slice;                                                                                                      \
                                                                                                                             \
    typeName typeName##_DEFAULT = CLAY__DEFAULT_STRUCT;                                                                      \
                                                                                                                             \
    arrayName arrayName##_Allocate_Arena( int32_t capacity, Clay_Arena *arena )                                              \
    {                                                                                                                        \
        return CLAY__INIT( arrayName ){ .capacity = capacity,                                                                \
                                        .length   = 0,                                                                       \
                                        .internalArray =                                                                     \
                                            (typeName *)Clay__Array_Allocate_Arena( capacity, sizeof( typeName ), arena ) }; \
    }                                                                                                                        \
                                                                                                                             \
    typeName *arrayName##_Get( arrayName *array, int32_t index )                                                             \
    {                                                                                                                        \
        return Clay__Array_RangeCheck( index, array->length ) ? &array->internalArray[index] : &typeName##_DEFAULT;          \
    }                                                                                                                        \
                                                                                                                             \
    typeName arrayName##_GetValue( arrayName *array, int32_t index )                                                         \
    {                                                                                                                        \
        return Clay__Array_RangeCheck( index, array->length ) ? array->internalArray[index] : typeName##_DEFAULT;            \
    }                                                                                                                        \
                                                                                                                             \
    typeName *arrayName##_GetCheckCapacity( arrayName *array, int32_t index )                                                \
    {                                                                                                                        \
        return Clay__Array_RangeCheck( index, array->capacity ) ? &array->internalArray[index] : &typeName##_DEFAULT;        \
    }                                                                                                                        \
                                                                                                                             \
    typeName *arrayName##_Add( arrayName *array, typeName item )                                                             \
    {                                                                                                                        \
        if( Clay__Array_AddCapacityCheck( array->length, array->capacity ) )                                                 \
        {                                                                                                                    \
            array->internalArray[array->length++] = item;                                                                    \
            return &array->internalArray[array->length - 1];                                                                 \
        }                                                                                                                    \
        return &typeName##_DEFAULT;                                                                                          \
    }                                                                                                                        \
                                                                                                                             \
    typeName *arrayName##Slice_Get( arrayName##Slice *slice, int32_t index )                                                 \
    {                                                                                                                        \
        return Clay__Array_RangeCheck( index, slice->length ) ? &slice->internalArray[index] : &typeName##_DEFAULT;          \
    }                                                                                                                        \
                                                                                                                             \
    typeName arrayName##_RemoveSwapback( arrayName *array, int32_t index )                                                   \
    {                                                                                                                        \
        if( Clay__Array_RangeCheck( index, array->length ) )                                                                 \
        {                                                                                                                    \
            array->length--;                                                                                                 \
            typeName removed            = array->internalArray[index];                                                       \
            array->internalArray[index] = array->internalArray[array->length];                                               \
            return removed;                                                                                                  \
        }                                                                                                                    \
        return typeName##_DEFAULT;                                                                                           \
    }                                                                                                                        \
                                                                                                                             \
    typeName *arrayName##_Set( arrayName *array, int32_t index, typeName value )                                             \
    {                                                                                                                        \
        if( Clay__Array_RangeCheck( index, array->capacity ) )                                                               \
        {                                                                                                                    \
            array->internalArray[index] = value;                                                                             \
            array->length               = index < array->length ? array->length : index + 1;                                 \
            return &array->internalArray[index];                                                                             \
        }                                                                                                                    \
        return NULL;                                                                                                         \
    }                                                                                                                        \
                                                                                                                             \
    typeName *arrayName##_Set_DontTouchLength( arrayName *array, int32_t index, typeName value )                             \
    {                                                                                                                        \
        if( Clay__Array_RangeCheck( index, array->capacity ) )                                                               \
        {                                                                                                                    \
            array->internalArray[index] = value;                                                                             \
            return &array->internalArray[index];                                                                             \
        }                                                                                                                    \
        return NULL;                                                                                                         \
    }

#define CLAY__ARRAY_DEFINE( typeName, arrayName ) \
    typedef struct                                \
    {                                             \
        int32_t   capacity;                       \
        int32_t   length;                         \
        typeName *internalArray;                  \
    } arrayName;                                  \
                                                  \
    CLAY__ARRAY_DEFINE_FUNCTIONS( typeName, arrayName )

#define CLAY__INIT( type ) type

#define CLAY__DEFAULT_STRUCT \
    {                        \
    }
