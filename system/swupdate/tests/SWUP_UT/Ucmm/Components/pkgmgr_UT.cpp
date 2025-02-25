

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         tests/SWUP_UT/Ucmm/Components/pkgmgr_UT.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wctor-dtor-privacy"
#pragma GCC diagnostic ignored "-Wsign-compare"
#include <gtest/gtest.h>
#pragma GCC diagnostic pop
#include <memory>

#define private public

#include "typesdefine.hpp"
#include "aratypes.hpp"
#include "logger.hpp"
#include "consolechannel.hpp"
#include "logcontextcapturer.hpp"
#include "monkey.hpp"
#include "componentParameterRef.hpp"
#include "commonconst.hpp"
#include "datamgr.hpp"
#include "pkgmgr.hpp"
#include "persistence.hpp"
#include "jsonpersistence.hpp"

namespace bosch
{
namespace bsw
{
namespace swupdate_ut
{
using namespace bosch::bsw::ucmm;
using namespace bosch::bsw::swupdate::log;
using namespace bosch::bsw::swupdate::per;

class PkgMgr_Test : public ::testing::Test
{
public:
    virtual void TearDown()
    {
        STUB;
        dataMgr.reset();
        logger.reset();
        pkgMgr.reset();
        persistence.reset();
        delete parameterRef;
    }

    virtual void SetUp()
    {
        STUB;
        ConsoleChannel::Ptr consoleChannel = std::make_unique<ConsoleChannel>(String("ConsoleChannel"), LogLevel::LInfo);
        logger = Logger::get();
        logger->add(consoleChannel);
        logger->setLevel(LogLevel::LTrace);

        persistence = std::make_shared<JsonPersistence>(String("./ucmm.db"));
        dataMgr = std::make_shared<DataMgr>(logger);
        parameterRef = new ComponentParameterRef{logger, persistence, dataMgr};
        pkgMgr = std::make_shared<PkgMgr>(*parameterRef);
    }
    DataMgr::Ptr dataMgr{nullptr};
    Logger::Ptr logger{nullptr};
    PkgMgr::Ptr pkgMgr{nullptr};
    Persistence::Ptr persistence{nullptr};
    ComponentParameterRef* parameterRef{nullptr};
};

// Test PkgMgr::regVp()
TEST_F(PkgMgr_Test, regVp)
{
    STUB;
    ARATypes::TransferIdType tid = pkgMgr->regVp();
    EXPECT_TRUE(pkgMgr->isExistPkg(tid));

    ARATypes::TransferIdType tid1 = pkgMgr->regVp();
    EXPECT_EQ(tid, tid1);
}

// Test PkgMgr::regVp()
TEST_F(PkgMgr_Test, RegisterVp)
{
    ARATypes::TransferIdType tid = pkgMgr->regVp();
    ARATypes::TransferIdType zeros;
    zeros.fill(0);
    ASSERT_NE(tid, zeros);
}

// Test PkgMgr::unregVp()
TEST_F(PkgMgr_Test, UnregisterVp)
{
    ARATypes::TransferIdType tid = pkgMgr->regVp();
    pkgMgr->unregVp(tid);
    ASSERT_FALSE(pkgMgr->isExistPkg(tid));
}

// Test PkgMgr::cleanup()
TEST_F(PkgMgr_Test, Cleanup)
{
    pkgMgr->cleanup();
    ASSERT_TRUE(pkgMgr->m_swpMap.empty());
}

// Test PkgMgr::regSwp()
TEST_F(PkgMgr_Test, RegisterSwp)
{
    SwNameType name = "MyPackage";
    String ucmid = "123456";
    SwpVer version = "1.0";
    SwpSize size = 10.0;
    bool result = pkgMgr->regSwp(name, ucmid, version, size);
    ASSERT_TRUE(result);
    ASSERT_TRUE(pkgMgr->isExistSwp(name));
}

// Test PkgMgr::unregSwp()
TEST_F(PkgMgr_Test, UnregisterSwp)
{
    SwNameType name = "MyPackage";
    String ucmid = "123456";
    SwpVer version = "1.0";
    SwpSize size = 10.0;
    pkgMgr->regSwp(name, ucmid, version, size);
    ASSERT_EQ(pkgMgr->m_swpMap.size(), 1);

    ARATypes::TransferIdType tid = pkgMgr->getTransferId(name);
    ARATypes::TransferIdType tid1 = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    ASSERT_EQ(tid, tid1);
    pkgMgr->unregSwp(tid);
    ASSERT_EQ(pkgMgr->m_swpMap.size(), 1);
    ASSERT_TRUE(pkgMgr->isExistSwp(name));

    ARATypes::TransferIdType tid2 = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 0, 0, 0, 0, 0, 0};
    pkgMgr->setTransferId(name, tid2);
    pkgMgr->unregSwp(tid2);
    ASSERT_EQ(pkgMgr->m_swpMap.size(), 0);
    ASSERT_FALSE(pkgMgr->isExistSwp(name));
}

// Test PkgMgr::setTransferId()
TEST_F(PkgMgr_Test, SetTransferId)
{
    SwNameType name = "MyPackage";
    String ucmid = "123456";
    SwpVer version = "1.0";
    SwpSize size = 10.0;
    pkgMgr->regSwp(name, ucmid, version, size);
    ARATypes::TransferIdType tid = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 0, 0, 0, 0, 0, 0};
    bool result = pkgMgr->setTransferId(name, tid);
    ASSERT_TRUE(result);
    ASSERT_EQ(pkgMgr->getTransferId(name), tid);
}

TEST_F(PkgMgr_Test, SetTransferId_notexist)
{
    SwNameType name = "MyPackage";
    ARATypes::TransferIdType tid = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 0, 0, 0, 0, 0, 0};
    bool result = pkgMgr->setTransferId(name, tid);
    ASSERT_FALSE(result);
}

// Test PkgMgr::getUcmId()
TEST_F(PkgMgr_Test, GetUcmId)
{
    SwNameType name = "MyPackage";
    String ucmid = "123456";
    SwpVer version = "1.0";
    SwpSize size = 10.0;
    pkgMgr->regSwp(name, ucmid, version, size);
    ASSERT_EQ(pkgMgr->getUcmId(name), ucmid);
}

// Test PkgMgr::getVer()
TEST_F(PkgMgr_Test, GetVersion)
{
    SwNameType name = "MyPackage";
    String ucmid = "123456";
    SwpVer version = "1.0";
    SwpSize size = 10.0;
    pkgMgr->regSwp(name, ucmid, version, size);
    ASSERT_EQ(pkgMgr->getVer(name), version);
}

// Test PkgMgr::getSize()
TEST_F(PkgMgr_Test, GetSize)
{
    SwNameType name = "MyPackage";
    String ucmid = "123456";
    SwpVer version = "1.0";
    SwpSize size = 10.0;
    pkgMgr->regSwp(name, ucmid, version, size);
    ASSERT_EQ(pkgMgr->getSize(name), size);
}

// Test PkgMgr::getTransferId()
TEST_F(PkgMgr_Test, GetTransferId)
{
    SwNameType name = "MyPackage";
    String ucmid = "123456";
    SwpVer version = "1.0";
    SwpSize size = 10.0;
    pkgMgr->regSwp(name, ucmid, version, size);
    ARATypes::TransferIdType tid = pkgMgr->getTransferId(name);
    ASSERT_EQ(pkgMgr->getTransferId(name), tid);
}

// Test PkgMgr::isExistPkg()
TEST_F(PkgMgr_Test, IsExistPkg)
{
    ARATypes::TransferIdType tid = pkgMgr->regVp();
    ASSERT_TRUE(pkgMgr->isExistPkg(tid));
    pkgMgr->unregVp(tid);
    ASSERT_FALSE(pkgMgr->isExistPkg(tid));
}

// Test PkgMgr::isExistSwp()
TEST_F(PkgMgr_Test, IsExistSwp)
{
    SwNameType name = "MyPackage";
    String ucmid = "123456";
    SwpVer version = "1.0";
    SwpSize size = 10.0;
    pkgMgr->regSwp(name, ucmid, version, size);
    ASSERT_TRUE(pkgMgr->isExistSwp(name));
}

// Test PkgMgr::getPkgType()
TEST_F(PkgMgr_Test, getPkgType)
{
    ARATypes::TransferIdType tid = pkgMgr->regVp();
    PkgType pkgType = pkgMgr->getPkgType(tid);
    ASSERT_EQ(pkgType, PkgType::kVp);

    ARATypes::TransferIdType tid1{0};
    pkgType = pkgMgr->getPkgType(tid1);
    ASSERT_EQ(pkgType, PkgType::kNotExist);
}

TEST_F(PkgMgr_Test, hasValidTransferId)
{
    Bool result = pkgMgr->hasValidTransferId("abcd");
    ASSERT_FALSE(result);
}

}  // namespace swupdate_ut
}  // namespace bsw
}  // namespace bosch