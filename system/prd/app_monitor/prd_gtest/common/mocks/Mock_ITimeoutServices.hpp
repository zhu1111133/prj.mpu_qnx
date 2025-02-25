#ifndef MOCKS_MOCK_ITIMEOUTSERVICES_HPP_INCLUDED
#define MOCKS_MOCK_ITIMEOUTSERVICES_HPP_INCLUDED

#include "gmock/gmock.h"
#include "utils/Timeout.hpp"

namespace prd
{
namespace testing
{

/*! \class    Mock_ITimeoutServices
 *  \brief    Mock for ITimeoutServices
 */
class Mock_ITimeoutServices : public utils::ITimeoutServices
{
public:
    /// @brief locks the server so state changes in a Timeout object can be done safely.
    /// @return OK on success, an error code on failure.
    MOCK_METHOD0(lock, bool());

    /// @brief unlocks the server after a state change in a Timeout object are done.
    /// @return OK on success, an error code on failure.
    MOCK_METHOD0(unlock, bool());

    /// @brief Interrupt the server, so it processes new inputs again.
    /// @return OK on success, an error code on failure.
    MOCK_METHOD0(interrupt_server, bool());
};

} // namespace testing
} // namespace prd
#endif
