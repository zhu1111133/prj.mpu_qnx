#ifndef MESSAGE_FUN_HPP
#define MESSAGE_FUN_HPP

#include "bootchainprovider.hpp"

namespace bosch
{
namespace bsw
{
namespace otaclient
{

class FuncGetActiveBootChainReq : public swupdate::com::Message
{
};

class FuncGetActiveBootChainRes : public swupdate::com::Message
{
public:
    explicit FuncGetActiveBootChainRes(const String&) {}
};

class FuncChangeBootChainReq : public swupdate::com::Message
{
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif
