#pragma once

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
        return nullptr;                                                                                                         \
    }                                                                                                                        \
                                                                                                                             \
    typeName *arrayName##_Set_DontTouchLength( arrayName *array, int32_t index, typeName value )                             \
    {                                                                                                                        \
        if( Clay__Array_RangeCheck( index, array->capacity ) )                                                               \
        {                                                                                                                    \
            array->internalArray[index] = value;                                                                             \
            return &array->internalArray[index];                                                                             \
        }                                                                                                                    \
        return nullptr;                                                                                                         \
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
