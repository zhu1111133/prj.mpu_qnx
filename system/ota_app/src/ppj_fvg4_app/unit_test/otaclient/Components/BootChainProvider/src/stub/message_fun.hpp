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
public:
    FuncGetActiveBootChainReq()
    {
        msgId = static_cast<std::uint32_t>(MsgId::kFuncGetActiveBootChain);
    }
};

class FuncGetActiveBootChainRes : public swupdate::com::Message
{
public:
    explicit FuncGetActiveBootChainRes(const String&) {}
};

class FuncChangeBootChainReq : public swupdate::com::Message
{
public:
    FuncChangeBootChainReq()
    {
        msgId = static_cast<std::uint32_t>(MsgId::kFuncChangeBootChain);
    }
};

class FuncRestoreBootChainReq : public swupdate::com::Message
{
public:
    FuncRestoreBootChainReq()
    {
        msgId = static_cast<std::uint32_t>(MsgId::kFuncRestoreBootChain);
    }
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
