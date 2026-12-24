#define CLAY_IMPLEMENTATION
#include "clay.h"
#include "clay_api.h"
#include "clay_internal.h"

namespace Clay::Internal
{
    std::tuple<Allocation, int32_t> GetStringArenaNextAllocation()
    {
        Clay_Context *context = GetCurrentContext();
        Allocation    chars   = { (char *)( context->dynamicStringData.internalArray + context->dynamicStringData.length ) };
        auto          maxlen  = ( context->dynamicStringData.capacity - context->dynamicStringData.length );
        return { chars, maxlen };
    }

    void UpdateStringArena( int32_t strlength )
    {
        Clay_Context *context = Clay::GetCurrentContext();
        context->dynamicStringData.length += strlength;
    }
} // namespace Clay::Internal
