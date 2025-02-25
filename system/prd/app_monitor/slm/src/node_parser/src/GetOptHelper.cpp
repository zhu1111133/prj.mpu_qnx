#include <getopt.h>

#include "getopt_helper/GetOptHelper.hpp"

namespace prd
{
namespace node_parser
{

int32_t GetOptHelper::getopt_long(
        int32_t argc,
        char * const *argv,
        const char *optstring,
		const struct option *longopts,
        int32_t *longindex)
{
    return ::getopt_long(argc, argv, optstring, longopts, longindex);
}

} /* namespace node_parser */

// static
IGetOptHelper* GetOptHelperFactory::create()
{
    return new node_parser::GetOptHelper();
}

} /* namespace prd */
