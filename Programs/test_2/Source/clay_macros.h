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

#define CLAY_PACKED_ENUM enum : uint8_t
