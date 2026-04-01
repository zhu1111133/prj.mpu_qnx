#include "gtest/gtest.h"

#include "ucmrequester.hpp"
#include "message_ucm.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{

TEST(UCMRequesterTest, ConstructStartStopAndDispatchWrongType)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);

    auto event = std::make_shared<swupdate::com::Event>();
    auto proxy = std::make_shared<::ara::ucm::pkgmgr::proxy::PackageManagementProxy>();

    UCMRequester requester(paraRef, event, "ucm1", 1U, proxy);
    requester.start();

    swupdate::com::Message wrongMsg(swupdate::com::MsgId::kError, 1U);
    requester.dispatch(swupdate::com::MsgId::kPmTransferStart, wrongMsg);

    requester.stop();
    SUCCEED();
}

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch
