#ifndef MOCK_ISECURITYPOLICY_HPP_INCLUDED_
#define MOCK_ISECURITYPOLICY_HPP_INCLUDED_

#include "gmock/gmock.h"

#include "utils/ISecurityPolicy.hpp"

namespace prd
{
namespace testing
{

/// @brief class definition Mock_ISecurityPolicy
///
/// Mocking class ISecurityPolicy
class Mock_ISecurityPolicy : public utils::ISecurityPolicy
{
public:
    MOCK_METHOD2(get_qnx_secpol, bool(const char* secpolname, uint32_t& type_id));
};
}
} // namespaces

#endif