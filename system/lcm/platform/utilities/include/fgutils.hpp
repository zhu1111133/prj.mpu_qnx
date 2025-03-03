#ifndef BOSCH_VRTE_STM_EVENT_HPP_INCLUDED
#define BOSCH_VRTE_STM_EVENT_HPP_INCLUDED

#include <cstdint>
#include <string>
#include <vector>
#include <memory>

namespace stm
{

template <typename _Tp, typename... _Args> inline std::shared_ptr<_Tp> stm_make_shared(_Args&&... __args)
{
    return std::make_shared<_Tp>(std::forward<_Args>(__args)...);
}

template <typename _Tp> using UniquePtr = std::unique_ptr<_Tp>;

template <typename _Tp, typename... _Args> std::unique_ptr<_Tp> stm_make_unique(_Args&&... args)
{
    return std::make_unique<_Tp>(std::forward<_Args>(args)...);
}

constexpr const char SEMICOLON_DELIMITER = ';';
constexpr const char COMMA_DELIMITER     = ',';

// Delimiter to be used when concatenating function group names in an event data string.
constexpr const char FUNCTION_GROUP_LIST_DELIMITER = ',';

// Delimiter to be used when concatenating a function group list with a requested state
// in an event data string.
constexpr const char FUNCTION_GROUP_STATE_ADD_DELIMITER = ';';

static_assert(FUNCTION_GROUP_LIST_DELIMITER != FUNCTION_GROUP_STATE_ADD_DELIMITER,
              "The fg list delimiter and the state append delimiter must not be the same.");

/// @brief Create an event data string encoding a list of function group names and a state.
///
/// @param f_fgNames    Function group names
/// @param f_state      State name
///
/// @return             Event data string
std::string CreateFGRequestData(const std::vector<std::string>& f_fgNames, const std::string& f_state);

/// @brief Create an event data string encoding a list of function group names and a state.
///
/// @param f_fgNames    Function group name
/// @param f_state      State name
///
/// @return             data string
std::string CreateFGRequestString(const std::string& f_fgName, const std::string& f_state);
/// @brief Parse list of function group names and state name from event data string.
///
/// @param f_data    [in]    Event data string
/// @param f_fgNames [out]   Function group names
/// @param f_state   [out]   State name
///
/// @return                  false, when the data string could not be parsed.
bool ParseFGRequestData(const std::string& f_data, std::vector<std::string>& f_fgNames, std::string& f_state);

}  // namespace stm


#endif  // BOSCH_VRTE_STM_EVENT_HPP_INCLUDED
