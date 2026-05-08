#ifndef PKGFUNCTIONMANAGER_MESSAGE_STM_STUB_HPP
#define PKGFUNCTIONMANAGER_MESSAGE_STM_STUB_HPP

#include "test_types.hpp"

namespace bosch
{
namespace bsw
{
namespace ucm
{
class StmStopUpdateSessionReq : public swupdate::com::Message
{
public:
    StmStopUpdateSessionReq()
        : Message(swupdate::com::MsgId::kError)
    {
    }
};

class StmRequestUpdateSessionReq : public swupdate::com::Message
{
public:
    StmRequestUpdateSessionReq()
        : Message(swupdate::com::MsgId::kError)
    {
    }
};
}  // namespace ucm
}  // namespace bsw
}  // namespace bosch

#endif
