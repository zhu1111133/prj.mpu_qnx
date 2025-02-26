/// @copyright 2023 Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.

#include <gtest/gtest.h>

#include "IpcCommonTypes.hpp"

namespace ara
{
namespace crypto
{
namespace ipc
{
namespace ut
{

namespace
{

const char* unknown = "unknown";

}

TEST(IpcCommonTypes, CtxIdToString)
{
    ASSERT_STREQ(CtxIdToString(CtxID::Invalid), unknown);
    ASSERT_STREQ(CtxIdToString(CtxID::Last), unknown);

    constexpr auto first = static_cast<int>(CtxID::Invalid);
    constexpr auto last = static_cast<int>(CtxID::Last);

    for (auto v = first + 1; v < last; ++v)
    {
        const auto id = static_cast<CtxID>(v);
        ASSERT_STRNE(CtxIdToString(id), unknown) << "no string defined for CtxID=" << v;
    }
}

TEST(IpcCommonTypes, ReqID_toString)
{
    ASSERT_STREQ(ReqID_toString(ReqID::INVALID_REQ_ID), unknown);
    ASSERT_STREQ(ReqID_toString(ReqID::LAST_ID), unknown);

    constexpr auto first = static_cast<int>(ReqID::INVALID_REQ_ID);
    constexpr auto last = static_cast<int>(ReqID::LAST_ID);

    for (auto v = first + 1; v < last; ++v)
    {
        const auto id = static_cast<ReqID>(v);
        ASSERT_STRNE(ReqID_toString(id), unknown) << "no string defined for ReqID=" << v;
    }
}

} // namespace ut
} // namespace ipc
} // namespace crypto
} // namespace ara
