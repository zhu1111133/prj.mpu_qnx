#ifndef SRC_NODE_PARSER_INC_IGETOPT_HELPER_HPP_INCLUDED
#define SRC_NODE_PARSER_INC_IGETOPT_HELPER_HPP_INCLUDED

#include <unistd.h>
#include <cstdint>

namespace prd
{
class IGetOptHelper
{
public:
    virtual ~IGetOptHelper() noexcept = default;
    virtual int32_t getopt_long(
        int32_t argc,
        char * const *argv,
        const char *optstring,
		const struct option *longopts,
        int32_t *longindex) = 0;
};

class GetOptHelperFactory
{
public:
    static IGetOptHelper* create();
};

} /* namespace prd */
#endif /* SRC_NODE_PARSER_INC_IGETOPT_HELPER_HPP_INCLUDED */
