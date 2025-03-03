#ifndef SRC_NODE_PARSER_INC_GETOPT_HELPER_HPP_INCLUDED
#define SRC_NODE_PARSER_INC_GETOPT_HELPER_HPP_INCLUDED

#include "IGetOptHelper.hpp"

namespace prd
{
namespace node_parser
{
class GetOptHelper : public IGetOptHelper
{
public:
    ~GetOptHelper() noexcept override = default;
    int32_t getopt_long(
        int32_t argc,
        char * const *argv,
        const char *optstring,
		const struct option *longopts,
        int32_t *longindex) override;
private:
    GetOptHelper() = default;
    friend class prd::GetOptHelperFactory; /*PRQA S 2107 ++ #RB_DEVIATION_PJ-W3_qacpp_2107*/
};

} /* namespace node_parser */
} /* namespace prd */
#endif /* SRC_NODE_PARSER_INC_GETOPT_HELPER_HPP_INCLUDED */
