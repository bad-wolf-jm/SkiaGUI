#pragma once

struct Clay_Context;

namespace Clay
{
    Clay_Context *GetCurrentContext();
    void          SetCurrentContext( Clay_Context *context );
} // namespace Clay
