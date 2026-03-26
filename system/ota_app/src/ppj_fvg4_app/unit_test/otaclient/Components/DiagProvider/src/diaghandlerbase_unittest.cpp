#include <memory>
#include <utility>

#include "gtest/gtest.h"
#include "stub/diaghandlerbase.hpp"

namespace {

using bosch::bsw::otaclient::ComponentParameterRef;
using bosch::bsw::otaclient::DiagHandlerBase;
using bosch::bsw::otaclient::DummyDataMgr;
using bosch::bsw::otaclient::DummyPersistence;
using bosch::bsw::otaclient::SeqId;
using bosch::bsw::swupdate::log::Logger;

class DiagHandlerBaseProbe final : public DiagHandlerBase
{
public:
    explicit DiagHandlerBaseProbe(ComponentParameterRef& paraRef)
        : DiagHandlerBase(paraRef)
    {
    }

    void Put(SeqId seqId, DiagHandlerBase::DoPromiseType value)
    {
        safeMapEmplace(seqId, std::move(value));
    }

    DiagHandlerBase::DoPromiseType Get(SeqId seqId)
    {
        return std::move(safeMapAt(seqId));
    }

    void Erase(SeqId seqId)
    {
        safeMapErase(seqId);
    }
};

class DiagHandlerBaseTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        logger = std::make_shared<Logger>();
        persistence = std::make_shared<DummyPersistence>();
        dataMgr = std::make_shared<DummyDataMgr>();
        paraRef = std::make_unique<ComponentParameterRef>(logger, persistence, dataMgr);
        probe = std::make_unique<DiagHandlerBaseProbe>(*paraRef);
    }

    Logger::Ptr logger;
    DummyPersistence::Ptr persistence;
    DummyDataMgr::Ptr dataMgr;
    std::unique_ptr<ComponentParameterRef> paraRef;
    std::unique_ptr<DiagHandlerBaseProbe> probe;
};

TEST_F(DiagHandlerBaseTest, EmplaceThenGetReturnsStoredValue)
{
    probe->Put(101u, "value-101");

    EXPECT_EQ(probe->Get(101u), "value-101");
}

TEST_F(DiagHandlerBaseTest, GetOnMissingKeyCreatesDefaultValue)
{
    EXPECT_EQ(probe->Get(202u), "");
}

TEST_F(DiagHandlerBaseTest, EraseRemovesExistingValue)
{
    probe->Put(303u, "value-303");
    probe->Erase(303u);

    EXPECT_EQ(probe->Get(303u), "");
}

TEST_F(DiagHandlerBaseTest, ReEmplaceKeepsFirstValueForSameKey)
{
    probe->Put(404u, "first");
    probe->Put(404u, "second");

    EXPECT_EQ(probe->Get(404u), "first");
}

}  // namespace