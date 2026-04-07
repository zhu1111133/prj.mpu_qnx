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
};

class DiagGetActiveBootChainRes : public swupdate::com::Message
{
public:
    explicit DiagGetActiveBootChainRes(const String&) {}
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif
