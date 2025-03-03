#include <CFdbContext.h>

#include "run_contxt.hpp"

namespace prd
{

bool Context::CreateContext()
{
    /* start fdbus context thread */
    FDB_CONTEXT->start();

    return true;
}

bool Context::DestroyContext()
{
    FDB_CONTEXT->destroy();

    return true;
}

}  // namespace prd