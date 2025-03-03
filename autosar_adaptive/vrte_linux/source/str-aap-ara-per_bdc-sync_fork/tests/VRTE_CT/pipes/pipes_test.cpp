/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

// google tests
#include <gmock/gmock.h>
#include <gtest/gtest.h>

// shared_ptr usage
#include "PersistencyElementSetup.h"

#include "file_storage/smartptr.h"

#include "ara/per/file_storage.h"

#include "ara/core/result.h"
#include "ara/core/string_view.h"

#include <stdlib.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <time.h>

#include <memory>

// interface
#include "config/persistencyCfg.h"
#include "config/persistencyCfgElement.h"
#include "pipeline/blockdriver.h"
#include "pipeline/crc.h"
#include "pipeline/moon_redundancy.h"
#include "pipeline/pipe.h"
#include "pipeline/pipe_stub.h"
#include "utils/ccrc_factory.h"

using ::testing::_;
using ::testing::Return;

using config::RedundancyType;

class PipeComponentTest : public ::testing::Test
{
protected:
    std::unique_ptr<CMOutOfN> m_pipeRedundancy;
    std::unique_ptr<CCrc> m_pipeCrc;
    std::shared_ptr<CBlockDriver> driver;
    std::shared_ptr<bosch::vrte::per::crc::CCrcFactory> l_crcfactory;
    std::shared_ptr<CICrc> crc32;

    const ara::per::OpenMode filemode = (ara::per::OpenMode::kAtTheBeginning);
    const ExtnOpenMode extnopenmode = ExtnOpenMode::kExtnOut | ExtnOpenMode::kExtnIn;

    struct redundancymoutofn
    {
    public:
        std::size_t
        getRedundantDatabasesCount()
        {
            return 5;
        }

        std::size_t
        getMinimumNumberOfValidRedundantDatabases()
        {
            return 3;
        }
    };

    struct configStub
    {
    public:
        CrcAlgo
        getCrcAlgorithm()
        {
            return CrcAlgo::CRC_ETHERNET;
        }

        std::size_t
        getCrcAlgorithmLength()
        {
            return 32;
        }

        redundancymoutofn*
        getRedundancyHandling(RedundancyType redundancyType)
        {
            auto config = new redundancymoutofn();
            return std::move(config);
        }

        ara::core::String
        getUriPath()
        {
            return "./";
        }
    };

    void
    SetUp() override
    {
        ara::core::StringView araPipe(pipeFile.c_str());
        SetupPerElemDb(pipeFile, 5, true, false);

        // generic crc object
        l_crcfactory = std::make_shared<bosch::vrte::per::crc::CCrcFactory>();
        auto factoryResult = l_crcfactory->create(32, CrcAlgo::CRC_ETHERNET);

        crc32 = factoryResult.Value();

        m_pipeRedundancy = make_unique<CMOutOfN>(crc32);
        m_pipeCrc = make_unique<CCrc>(crc32);

        // create and connect driver
        driver = std::make_shared<CBlockDriver>();

        auto result = driver->open(araPipe, filemode, extnopenmode);

        m_pipeCrc->connectDriver(driver);
        m_pipeRedundancy->connectDriver(driver);

        // fill config
        auto config = new configStub();

        m_pipeRedundancy->connectPipe(std::move(m_pipeCrc));
        m_pipeRedundancy->passconfig<configStub*>(config);
        delete config;

        // initialize random seed
        srand(time(NULL));
    }

    void
    TearDown() override
    {
        m_pipeRedundancy = nullptr;
        m_pipeCrc = nullptr;
        driver = nullptr;
        l_crcfactory = nullptr;
        crc32 = nullptr;
    }

    const std::string pipeFile = "./test.txt";
    const std::string pipeFolder = ".test.txt/";

    void
    TestCycle(int32_t rounds)
    {
        constexpr uint32_t bufsize = 4096;
        uint8_t buf[bufsize];

        // read
        std::cout << "[TEST]: Reading files" << std::endl;
        for (auto l = 0; l < rounds; l++)
        {
            auto result = m_pipeRedundancy->read(buf, l);
            if (!result)
            {
                EXPECT_TRUE(false) << "Redundancy Read failed";
            }
        }

        // write
        std::cout << "[TEST]: writing files" << std::endl;
        for (auto k = 0; k < rounds; k++)
        {
            for (auto i = 0; i < bufsize; i++)
            {
                buf[i] = rand() % 93 + 33;
            }

            auto result = m_pipeRedundancy->write(buf, k, bufsize);
            if (!result)
            {
                EXPECT_TRUE(false) << "Redundancy write failed";
            }

            if ((k % 10) == 0)
            {
                m_pipeRedundancy->ioctl(PipeIoctl::SYNC);
            }
        }

        auto closeRes = driver->close();
        ASSERT_TRUE(true);
    }

    bool
    fileExists(const std::string path)
    {
        struct stat statbuf;
        return (stat(path.c_str(), &statbuf) == 0) && (S_ISREG(statbuf.st_mode));
    }

    bool
    directoryExists(const std::string& path)
    {
        struct stat statbuf;
        return ((stat(path.c_str(), &statbuf) == 0) && (S_ISDIR(statbuf.st_mode)));
    }
};

TEST_F(PipeComponentTest, Cycle1)
{
    TestCycle(512);
}

TEST_F(PipeComponentTest, Cycle2)
{
    TestCycle(512);
}

TEST_F(PipeComponentTest, Cycle3)
{
    TestCycle(512);
}

TEST_F(PipeComponentTest, Cycle4)
{
    TestCycle(512);
}

TEST_F(PipeComponentTest, Cycle5)
{
    TestCycle(512);
}

TEST_F(PipeComponentTest, Cycle6)
{
    TestCycle(512);
}

TEST_F(PipeComponentTest, Cycle7)
{
    TestCycle(512);
}

TEST_F(PipeComponentTest, Cycle8)
{
    TestCycle(512);
}

TEST_F(PipeComponentTest, Cycle9)
{
    TestCycle(512);
}

TEST_F(PipeComponentTest, Cycle10)
{
    TestCycle(512);
}

TEST_F(PipeComponentTest, Cycle21)
{
    TestCycle(512);
}

TEST_F(PipeComponentTest, Cycle22)
{
    TestCycle(512);
}

TEST_F(PipeComponentTest, Cycle23)
{
    TestCycle(512);
}

TEST_F(PipeComponentTest, Cycle24)
{
    TestCycle(512);
}

TEST_F(PipeComponentTest, Cycle25)
{
    TestCycle(512);
}

TEST_F(PipeComponentTest, Cycle26)
{
    TestCycle(512);
}

TEST_F(PipeComponentTest, Cycle27)
{
    TestCycle(512);
}

TEST_F(PipeComponentTest, Cycle28)
{
    TestCycle(512);
}

TEST_F(PipeComponentTest, Cycle29)
{
    TestCycle(512);
}

TEST_F(PipeComponentTest, Cycle210)
{
    TestCycle(512);
}

TEST_F(PipeComponentTest, Cycle31)
{
    TestCycle(512);
}

TEST_F(PipeComponentTest, Cycle32)
{
    TestCycle(512);
}

TEST_F(PipeComponentTest, Cycle33)
{
    TestCycle(512);
}

TEST_F(PipeComponentTest, Cycle34)
{
    TestCycle(512);
}

TEST_F(PipeComponentTest, Cycle35)
{
    TestCycle(512);
}

TEST_F(PipeComponentTest, Cycle36)
{
    TestCycle(512);
}

TEST_F(PipeComponentTest, Cycle37)
{
    TestCycle(512);
}

TEST_F(PipeComponentTest, Cycle38)
{
    TestCycle(512);
}

TEST_F(PipeComponentTest, Cycle39)
{
    TestCycle(512);
}

TEST_F(PipeComponentTest, Cycle310)
{
    TestCycle(512);
}

TEST_F(PipeComponentTest, Cycle41)
{
    TestCycle(512);
}

TEST_F(PipeComponentTest, Cycle42)
{
    TestCycle(512);
}

TEST_F(PipeComponentTest, Cycle43)
{
    TestCycle(512);
}

TEST_F(PipeComponentTest, Cycle44)
{
    TestCycle(512);
}

TEST_F(PipeComponentTest, Cycle45)
{
    TestCycle(512);
}

TEST_F(PipeComponentTest, Cycle46)
{
    TestCycle(512);
}

TEST_F(PipeComponentTest, Cycle47)
{
    TestCycle(512);
}

TEST_F(PipeComponentTest, Cycle48)
{
    TestCycle(512);
}

TEST_F(PipeComponentTest, Cycle49)
{
    TestCycle(512);
}

TEST_F(PipeComponentTest, Cycle410)
{
    TestCycle(512);
}

int
main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
