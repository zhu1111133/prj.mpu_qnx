#include <memory>
#include <utility>

#include "gtest/gtest.h"
#include "stub/diaghandlerbase.hpp"

namespace {

using bosch::bsw::otaclient::ComponentParameterRef;
using bosch::bsw::otaclient::DiagHandlerBase;
using bosch::bsw::otaclient::SeqId;
using bosch::bsw::swupdate::log::Logger;
using bosch::bsw::swupdate::per::Persistence;
using bosch::bsw::otaclient::UDS_38_RequestingtoTransferFileAck;
using bosch::bsw::otaclient::UDS_34_RequestingtoDownloadAck;
using bosch::bsw::otaclient::UDS_36_TransmittingDataAck;
using bosch::bsw::otaclient::UDS_37_RequestingtoExitDownloadingModeAck;
using bosch::bsw::otaclient::UDS_38_RequestingtoTransferFile;
using bosch::bsw::otaclient::UDS_34_RequestingtoDownload;
using bosch::bsw::otaclient::UDS_36_TransmittingData;
using bosch::bsw::Future;
using bosch::bsw::Promise;

class DiagHandlerBaseProbe final : public DiagHandlerBase
{
public:
    explicit DiagHandlerBaseProbe(ComponentParameterRef& paraRef)
        : DiagHandlerBase(paraRef)
    {
    }

    Future<UDS_38_RequestingtoTransferFileAck> transferFile(UDS_38_RequestingtoTransferFile&) override { return {}; }
    Future<UDS_34_RequestingtoDownloadAck> transferReq(UDS_34_RequestingtoDownload&) override { return {}; }
    Future<UDS_36_TransmittingDataAck> transferData(UDS_36_TransmittingData&) override { return {}; }
    Future<UDS_37_RequestingtoExitDownloadingModeAck> transferExit(bosch::bsw::UInt64) override { return {}; }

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

    bool HasKey(SeqId seqId)
    {
        const std::lock_guard<std::mutex> lock(m_promiseMapMutex);
        return m_promiseMap.count(seqId) > 0;
    }
};

class DiagHandlerBaseTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        logger = std::make_shared<Logger>();
        persistence = std::make_shared<Persistence>();
        dataMgr = std::make_shared<Persistence>();
        paraRef = std::make_unique<ComponentParameterRef>(logger, persistence, dataMgr);
        probe = std::make_unique<DiagHandlerBaseProbe>(*paraRef);
    }

    Logger::Ptr logger;
    Persistence::Ptr persistence;
    Persistence::Ptr dataMgr;
    std::unique_ptr<ComponentParameterRef> paraRef;
    std::unique_ptr<DiagHandlerBaseProbe> probe;
};

TEST_F(DiagHandlerBaseTest, EmplaceThenGetReturnsStoredValue)
{
    Promise<void> p;
    probe->Put(101u, std::move(p));

    auto retrieved = probe->Get(101u);
    EXPECT_TRUE(std::holds_alternative<Promise<void>>(retrieved));
}

TEST_F(DiagHandlerBaseTest, GetOnMissingKeyCreatesDefaultValue)
{
    auto retrieved = probe->Get(202u);
    EXPECT_TRUE(std::holds_alternative<Promise<UDS_38_RequestingtoTransferFileAck>>(retrieved));
}

TEST_F(DiagHandlerBaseTest, EraseRemovesExistingValue)
{
    Promise<void> p;
    probe->Put(303u, std::move(p));
    probe->Erase(303u);

    EXPECT_FALSE(probe->HasKey(303u));
}

TEST_F(DiagHandlerBaseTest, ReEmplaceKeepsFirstValueForSameKey)
{
    Promise<UDS_38_RequestingtoTransferFileAck> p1;
    Promise<UDS_36_TransmittingDataAck> p2;
    probe->Put(404u, std::move(p1));
    probe->Put(404u, std::move(p2));

    auto retrieved = probe->Get(404u);
    EXPECT_TRUE(std::holds_alternative<Promise<UDS_38_RequestingtoTransferFileAck>>(retrieved));
}

}  // namespace
