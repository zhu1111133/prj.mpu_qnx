#ifndef MESSAGE_DA_HPP
#define MESSAGE_DA_HPP

#include "bootchainprovider.hpp"

namespace bosch
{
namespace bsw
{
namespace otaclient
{

class DaGetActiveBootChainReq : public swupdate::com::Message
{
};

class DaGetActiveBootChainRes : public swupdate::com::Message
{
public:
    explicit DaGetActiveBootChainRes(const String&) {}
};

class DaChangeBootChainRes : public swupdate::com::Message
{
public:
    explicit DaChangeBootChainRes(Bool) {}
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif
