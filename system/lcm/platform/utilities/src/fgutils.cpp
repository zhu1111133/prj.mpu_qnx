#include "fgutils.hpp"
#include "stringutils.hpp"

#include <iomanip>  // std::setw(), std::setfill()
#include <sstream>

namespace stm
{

std::string CreateFGRequestData(const std::vector<std::string>& f_fgNames, const std::string& f_state)
{
    const auto fgList = JoinStrings(f_fgNames, FUNCTION_GROUP_LIST_DELIMITER);
    std::vector<std::string> tmp{fgList, f_state};
    return JoinStrings(std::move(tmp), FUNCTION_GROUP_STATE_ADD_DELIMITER);
}

std::string CreateFGRequestString(const std::string& f_fgName, const std::string& f_state)
{
    auto   fgs = JoinStrings({f_fgName,f_state}, FUNCTION_GROUP_STATE_ADD_DELIMITER);
    return fgs;
}

bool ParseFGRequestData(const std::string& f_data, std::vector<std::string>& f_fgNames, std::string& f_state)  /*PRQA S  4678, 4287*/
{
    bool ret{false};

    auto parts = SplitString(f_data, FUNCTION_GROUP_STATE_ADD_DELIMITER);
    if (parts.size() == 2) /*PRQA S 2976*/
    {
        f_fgNames = SplitString(parts[0], FUNCTION_GROUP_LIST_DELIMITER);
        f_state   = parts[1];
        ret       = true;
    }

    return ret;
}

}  // namespace stm
