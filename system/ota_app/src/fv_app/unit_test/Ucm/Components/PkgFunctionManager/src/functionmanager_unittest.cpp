#include <memory>

#include "functionmanager.hpp"
#include "gtest/gtest.h"

namespace {
using bosch::bsw::ucm::ComponentParameterRef;
using bosch::bsw::ucm::DataMgr;
using bosch::bsw::ucm::FunctionManager;
using bosch::bsw::swupdate::com::Event;
using bosch::bsw::swupdate::log::Logger;
using bosch::bsw::swupdate::per::Persistence;

TEST(FunctionManagerTest, StartAndStopDoNotThrow) {
    auto logger = std::make_shared<Logger>();
    auto persistence = std::make_shared<Persistence>();
    auto dataMgr = std::make_shared<DataMgr>(logger, persistence);
    ComponentParameterRef paraRef(logger, persistence, dataMgr);
    auto eventPtr = std::make_shared<Event>();

    FunctionManager mgr(paraRef, eventPtr);

    EXPECT_NO_THROW(mgr.start());
    EXPECT_NO_THROW(mgr.stop());
}

}  // namespace
