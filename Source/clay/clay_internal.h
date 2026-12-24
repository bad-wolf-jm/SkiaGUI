#pragma once

#include <tuple>

namespace Clay::Internal
{
    struct Allocation
    {
        char *ptr;
    };

    std::tuple<Allocation, int32_t> GetStringArenaNextAllocation();
    void                            UpdateStringArena( int32_t strlength );
} // namespace Clay::Internal
