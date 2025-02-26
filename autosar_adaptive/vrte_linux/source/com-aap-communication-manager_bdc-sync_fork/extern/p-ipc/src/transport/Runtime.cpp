/// @copyright : 2022 Robert Bosch GmbH. All rights reserved

#include "Runtime.hpp"

namespace pipc
{
namespace transport
{
MsgDispatcher& Runtime::GetDispatcher()
{
    static MsgDispatcher instance;
    return instance;
}

} // namespace transport
} // namespace pipc
