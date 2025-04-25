#ifndef BOSCH_VRTE_STM_EVENT_HPP_INCLUDED
#define BOSCH_VRTE_STM_EVENT_HPP_INCLUDED

#include <cstdint>
#include <string>
#include <vector>
#include <memory>

namespace stm
{

template <typename T, typename... Args> inline std::shared_ptr<T> stm_make_shared(Args&&... args) {
    return std::make_shared<T>(std::forward<Args>(args)...);
}

template <typename Tp> using UniquePtr = std::unique_ptr<Tp>;

template <typename Tp, typename... Args> std::unique_ptr<Tp> stm_make_unique(Args&&... args)
{
    return std::make_unique<Tp>(std::forward<Args>(args)...);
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
