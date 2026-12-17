#pragma once

#include "clay_types.h"

#include <cstdint>

typedef struct
{
    intptr_t offset;
    intptr_t memory;
} ClayVideoDemo_Arena;

typedef struct
{
    int32_t             selectedDocumentIndex;
    float               yOffset;
    ClayVideoDemo_Arena frameArena;
} ClayVideoDemo_Data;

typedef struct
{
    int32_t  requestedDocumentIndex;
    int32_t *selectedDocumentIndex;
} SidebarClickData;

ClayVideoDemo_Data ClayVideoDemo_Initialize();
Clay_RenderCommandArray ClayVideoDemo_CreateLayout( ClayVideoDemo_Data *data );
