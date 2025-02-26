//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2021-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <sys/stat.h>
#include <sys/types.h>

#include <fstream>
#include <thread>

#include "ipc/fifo_transport.h"

using bosch::vrte::log::dlt::FifoTransport;
using bosch::vrte::log::dlt::ILogTransportAppCtrl;
using bosch::vrte::log::dlt::Read;
using namespace std::chrono_literals;

std::shared_ptr<std::atomic_bool> g_keep_running = std::make_shared<std::atomic_bool>(true);

TEST(FifoTransport_CT, ctor) {
    FifoTransport ft{"./lol"};

    std::ignore = ft;

    EXPECT_TRUE(true);
}

TEST(FifoTransport_CT, Read_data_via_FIFO) {
    std::uint32_t i;
    auto path = "./dlt192929";
    FifoTransport ft{path};

    std::thread t([&] {
        std::this_thread::sleep_for(100ms);

        struct stat sb;
        stat(path, &sb);
        EXPECT_EQ(S_ISFIFO(sb.st_mode), true);

        std::fstream test{path, std::ios::binary | std::ios::out};
        std::uint32_t j = 42;
        test.write(reinterpret_cast<char*>(&j), sizeof(j));
        test << "DUH\x1" << std::endl;
    });

    EXPECT_EQ(ft.ConnectReadOnly(), ILogTransportAppCtrl::State::ACQUIRED);
    t.join();

    i = Read<std::uint32_t>(ft, g_keep_running.get());
    EXPECT_EQ(i, 42);
    struct __attribute__((packed)) hdr_t {
        char ctid[4];
    };
    auto hdr = Read<hdr_t>(ft, g_keep_running.get());
    EXPECT_EQ(hdr.ctid[0], 'D');
    EXPECT_EQ(hdr.ctid[1], 'U');
    EXPECT_EQ(hdr.ctid[2], 'H');
    EXPECT_EQ(hdr.ctid[3], '\x1');
}
