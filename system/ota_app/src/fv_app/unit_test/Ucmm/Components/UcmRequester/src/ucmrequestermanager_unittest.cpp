#include "gtest/gtest.h"

#include "ucmrequestermanager.hpp"
#include "message_ucm.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{

TEST(UCMRequesterMgrTest, ConstructStartStopAndDispatchWrongType)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    ComponentParameterRef paraRef(logger);

    auto event = std::make_shared<swupdate::com::Event>();
    UCMRequesterMgr manager(paraRef, event, 1U);

    manager.start();

    swupdate::com::Message wrongMsg(swupdate::com::MsgId::kError, 2U);
    manager.dispatch(swupdate::com::MsgId::kPmGetSwPackages, wrongMsg);

    manager.stop();
    SUCCEED();
}

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch
