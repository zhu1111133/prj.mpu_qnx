/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
#ifndef PIPC_PROTOCOL_MOCK_MESSAGE_HPP
#define PIPC_PROTOCOL_MOCK_MESSAGE_HPP

#include <gmock/gmock.h>

namespace pipc
{
namespace protocol
{
namespace mock
{
template<typename TPayload, size_t NLayer, typename... TLayers>
class Mock_Message
{
public:
    MOCK_CONST_METHOD0_T(payload, TPayload&());
};

} // namespace mock
} // namespace protocol
} // namespace pipc

#endif // PIPC_PROTOCOL_MOCK_MESSAGE_HPP
