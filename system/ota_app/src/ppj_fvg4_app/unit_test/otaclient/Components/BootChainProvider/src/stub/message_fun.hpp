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

class FuncRestoreBootChainReq : public swupdate::com::Message
{
};

class FuncRestoreBootChainRes : public swupdate::com::Message
{
public:
    explicit FuncRestoreBootChainRes(Bool result) : result_{result} {}
    Bool getResult() const { return result_; }
private:
    Bool result_{false};
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif
