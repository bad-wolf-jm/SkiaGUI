#include "clay_array.h"
#include "clay.h"

namespace Clay::Internal
{
    bool RangeCheck( int32_t index, int32_t length )
    {
        if( index < length && index >= 0 )
            return true;

        Clay_Context *context = Clay::GetCurrentContext();
        context->errorHandler.errorHandlerFunction( CLAY__INIT( Clay_ErrorData ){
            .errorType = CLAY_ERROR_TYPE_INTERNAL_ERROR,
            .errorText = CLAY_STRING(
                "Clay attempted to make an out of bounds array access. This is an internal error and is likely a bug." ),
            .userData = context->errorHandler.userData } );
        return false;
    }

    bool AddCapacityCheck( int32_t length, int32_t capacity )
    {
        if( length < capacity )
            return true;

        Clay_Context *context = Clay::GetCurrentContext();
        context->errorHandler.errorHandlerFunction( CLAY__INIT( Clay_ErrorData ){
            .errorType = CLAY_ERROR_TYPE_INTERNAL_ERROR,
            .errorText = CLAY_STRING(
                "Clay attempted to make an out of bounds array access. This is an internal error and is likely a bug." ),
            .userData = context->errorHandler.userData } );
        return false;
    }
}