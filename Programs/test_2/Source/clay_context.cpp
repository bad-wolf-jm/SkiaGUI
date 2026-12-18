#include "clay_context.h"

namespace Clay
{
    static Clay_Context *Clay__currentContext;

    Clay_Context *GetCurrentContext( void )
    {
        return Clay__currentContext;
    }

    void SetCurrentContext( Clay_Context *context )
    {
        Clay__currentContext = context;
    }
} // namespace Clay
