#ifndef MESSAGE_DIAG_HPP
#define MESSAGE_DIAG_HPP

#include "bootchainprovider.hpp"

namespace bosch
{
namespace bsw
{
namespace otaclient
{

class DiagGetActiveBootChainReq : public swupdate::com::Message
{
public:
    DiagGetActiveBootChainReq()
    {
        msgId = static_cast<std::uint32_t>(MsgId::kDiagGetActiveBootChain);
    }
};

class DiagGetActiveBootChainRes : public swupdate::com::Message
{
public:
    explicit DiagGetActiveBootChainRes(const String&) {}
};

class DiagChangeBootChainReq : public swupdate::com::Message
{
public:
    DiagChangeBootChainReq()
    {
        msgId = static_cast<std::uint32_t>(MsgId::kDiagChangeBootChain);
    }
};

class DiagChangeBootChainRes : public swupdate::com::Message
{
public:
    explicit DiagChangeBootChainRes(Bool) {}
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif
