//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2023-2024, ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "RootlessExecution.hpp"
#include "SharedBarrier.hpp"
#include "pipc/logger/Logger.hpp"
#include "pipc/pimp/Socket.hpp"
#include "pipc/psx/Psx.hpp"
#include "pipc/psx/Psx_Acl.hpp"
#include "pipc/shmem/MappedPtr.hpp"
#include "pipc/shmem/Mapping.hpp"
#include "pipc/utils/Permission.hpp"

#include "gmock/gmock.h"
#include "gtest/gtest.h"

using namespace pipc;

static constexpr const char* MAPPED_PTR_NAME = "mapped_ptr";
static constexpr const char* SOCKET_NAME     = "pimp_socket";
static constexpr const char* SOCKET_NAME_CROSSOVER = "pimp_socket_crossover";
static SharedBarrier barrier{"barrier_2_procs", 2};
static SharedBarrier crossover_barrier{"barrier_3_procs", 3};

// Returns the name of the gtest where this function is called
inline const char* testName()
{
    return ::testing::UnitTest::GetInstance()->current_test_info()->name();
}

template<typename T>
inline std::string uniqueNameForTypedTest()
{
    std::string uniqueName{testName()};
    uniqueName += typeid(T).name();
    uniqueName = std::to_string(std::hash<std::string>{}(uniqueName));
    return std::to_string(std::hash<std::string>{}(uniqueName));
}

// Definition of different types for testing MappedPtr class

struct PodStruct
{
    int a{};
    char arr[5]{};
    std::array<long, 5> x{};
    long long y{};
    bool z{};

    PodStruct(int f_a, char f_arr[5], std::array<long, 5> f_x, long long f_y, bool f_z) noexcept
        : a(f_a), x(f_x), y(f_y), z(f_z)
    {
        std::copy(f_arr, f_arr + 5, std::begin(arr));
    }

    PodStruct() noexcept
    {
    }

    void clearValues()
    {
        a = 0;
        for (int i = 0; i < 5; i++)
        {
            arr[i] = 0;
        }
        x = {0, 0, 0, 0, 0};
        y = 0;
        z = false;
    }

    void assignValues()
    {
        a = 1;
        for (int i = 0; i < 5; i++)
        {
            arr[i] = static_cast<char>(static_cast<int>('a') + i);
        }
        x = {1, 2, 3, 4, 5};
        y = 100;
        z = true;
    }

    bool checkValues()
    {
        return a == 1 && arr[0] == 'a' && arr[1] == 'b' && arr[2] == 'c' && arr[3] == 'd' && arr[4] == 'e' && x[0] == 1
               && x[1] == 2 && x[2] == 3 && x[3] == 4 && x[4] == 5 && y == 100 && z == true;
    }
};

struct TrivialPodBase
{
    std::uint64_t a;
    TrivialPodBase() noexcept : a(0)
    {
    }
    TrivialPodBase(std::uint64_t f_a) noexcept : a(f_a)
    {
    }
    void clearValues()
    {
        a = 0;
    }
    void assignValues()
    {
        a = 10;
    }
    bool checkValues()
    {
        return a == 10;
    }
};

struct NonMovablePod : public TrivialPodBase
{
    using TrivialPodBase::TrivialPodBase;
    NonMovablePod(const NonMovablePod&) noexcept = default;
    NonMovablePod& operator=(const NonMovablePod&) noexcept = default;
    NonMovablePod(NonMovablePod&&)                 = delete;
    NonMovablePod& operator=(NonMovablePod&&) = delete;
};

struct NonCopyablePod : public TrivialPodBase
{
    using TrivialPodBase::TrivialPodBase;
    NonCopyablePod(const NonMovablePod&) = delete;
    NonCopyablePod& operator=(const NonMovablePod&) = delete;
    NonCopyablePod(NonCopyablePod&&) noexcept       = default;
    NonCopyablePod& operator=(NonCopyablePod&&) noexcept = default;
};

struct NonMovableNonCopyablePod : public TrivialPodBase
{
    using TrivialPodBase::TrivialPodBase;
    NonMovableNonCopyablePod(const NonMovableNonCopyablePod&) = delete;
    NonMovableNonCopyablePod& operator=(const NonMovableNonCopyablePod&) = delete;
    NonMovableNonCopyablePod(NonMovableNonCopyablePod&&)                 = delete;
    NonMovableNonCopyablePod& operator=(NonMovableNonCopyablePod&&) = delete;
};

class PodWithConstructor
{
public:
    PodWithConstructor(int f_a, bool f_b, char f_c) : a(f_a), b(f_b), c(f_c)
    {
    }
    bool operator==(const PodWithConstructor& rhs)
    {
        return (a == rhs.a) && (b == rhs.b) && (c == rhs.c);
    }

private:
    int a;
    bool b;
    char c;
};

// start_mappedptr_types
using MappedPtrPODTypes = ::testing::Types<PodStruct, NonMovablePod, NonCopyablePod, NonMovableNonCopyablePod>;
// end_mappedptr_types
// start_socket_emplace_types
using SocketPODTypes = ::testing::Types<NonMovablePod, NonCopyablePod, NonMovableNonCopyablePod>;
// end_socket_emplace_types

// Common fixture for testing concurrency properties of public pipc-sa APIs
class Pipc_Sa_Concurrency_BT : public testing::TestWithParam<int>
{
public:
    void SetUp() override
    {
        cpuCount = std::thread::hardware_concurrency();
        if (cpuCount == 1)
        {
            FAIL() << "Machine has only 1 CPU core, we cannot test concurrency properties with only one core.";
        }

        pthread_barrier_init(&barrier, NULL, cpuCount);
    }

    void TearDown() override
    {
        pthread_barrier_destroy(&barrier);
    }

    unsigned int cpuCount{0};
    pthread_barrier_t barrier;
};

class Pipc_Sa_Acl_Params
    : public ::testing::WithParamInterface<
          std::tuple<pipc::utils::Permission, uid_t /*permitted uid*/, uid_t /*accessed uid*/, gid_t /*permitted gid*/, gid_t /*accessed gid*/>>,
      public TestFixture_RestoreUserAndGroupsInTearDown
{
public:
    bool isSocketConnectAllowed(pipc::utils::Permission permission,
                                uid_t permitted_uid,
                                uid_t accessed_uid,
                                gid_t permitted_gid,
                                gid_t accessed_gid)
    {
        // As shm file is opened in rw mode internally in Socket.connect(..), connect fails if not root user
        return (accessed_uid == 0)
               || ((permission == pipc::utils::Permission::kReadWrite)
                   && ((permitted_uid == accessed_uid) || (permitted_gid == accessed_gid) || (accessed_gid == 0)));
    }
};

std::string generateSuffix(const testing::TestParamInfo<Pipc_Sa_Acl_Params::ParamType>& info)
{
    std::string name{"permission_"};
    name += std::to_string(static_cast<size_t>(std::get<0>(info.param)));
    name += "_permitted_uid_";
    name += std::to_string(std::get<1>(info.param));
    name += "_accessed_uid_";
    name += std::to_string(std::get<2>(info.param));
    name += "_permitted_gid_";
    name += std::to_string(std::get<3>(info.param));
    name += "_accessed_gid_";
    name += std::to_string(std::get<4>(info.param));
    return name;
}

const auto withNonRootUserVerifyingAclUserAccessValues
    = testing::Values(std::make_tuple(pipc::utils::Permission::kReadWrite, 9998, 9998, 9997, 5000),
                      std::make_tuple(pipc::utils::Permission::kNone, 9998, 9998, 9997, 5000),
                      std::make_tuple(pipc::utils::Permission::kRead, 9998, 9998, 9997, 5000),
                      std::make_tuple(pipc::utils::Permission::kWrite, 9998, 9998, 9997, 5000));

const auto withRootUserVerifyingAclUserAccessValues
    = testing::Values(std::make_tuple(pipc::utils::Permission::kReadWrite, 0, 0, 0, 0),
                      std::make_tuple(pipc::utils::Permission::kNone, 0, 0, 0, 0),
                      std::make_tuple(pipc::utils::Permission::kRead, 0, 0, 0, 0),
                      std::make_tuple(pipc::utils::Permission::kWrite, 0, 0, 0, 0));

const auto withGroupVerifyingAclGroupAccessValues
    = testing::Values(std::make_tuple(pipc::utils::Permission::kReadWrite, 0, 4711, 100, 100),
                      std::make_tuple(pipc::utils::Permission::kNone, 0, 4711, 100, 100),
                      std::make_tuple(pipc::utils::Permission::kRead, 0, 4711, 100, 100),
                      std::make_tuple(pipc::utils::Permission::kWrite, 0, 4711, 100, 100));

const auto withRootGroupVerifyingAclGroupObjAccessValues = testing::Values(
    std::make_tuple(pipc::utils::Permission::kReadWrite, 1234, 4711, 100, 0));

const auto withOthersVerifyingNoAccessValues = testing::Values(
    std::make_tuple(pipc::utils::Permission::kReadWrite, 1234, 1000, 4872, 1000));

const auto aclParamsTestNameGenerator = [](const testing::TestParamInfo<Pipc_Sa_Acl_Params::ParamType>& info) {
    return generateSuffix(info);
};

template<std::size_t PayloadSize>
struct alignas(8) Payload
{
    std::array<char, PayloadSize> data;
};

template<std::size_t PayloadSize, std::size_t N>
struct SocketTestType
{
    using Socket            = pimp::Socket<PayloadSize, N, true>;
    using SocketPayloadSize = std::integral_constant<std::size_t, PayloadSize>;
    using SocketElementMax  = std::integral_constant<std::size_t, N>;
    using PayloadType       = Payload<PayloadSize>;
};

template<typename T>
class Pipc_Sa_Socket_Size_BT : public testing::Test
{
public:
    static std::size_t payloadSize;
    static std::size_t elementCount;

    static void SetUpTestSuite()
    {
        srand(0);
    }

    /// @brief Generate random payload data
    /// @details Since a constant seed is used for the random number generator,
    /// this method will return the same data when invoked on client and server side.
    /// @return  std::array filled with random chars from 'A' to 'Z'
    typename T::PayloadType generatePayload()
    {
        typename T::PayloadType payload;
        for (std::size_t i = 0; i < payloadSize; i++)
        {
            payload.data[i] = static_cast<char>('A' + (rand() % 26));
        }
        return payload;
    }
};
TYPED_TEST_SUITE_P(Pipc_Sa_Socket_Size_BT);

// start_socket_size_types
using MinSocketType = SocketTestType<8, 4>;
using MidSocketType             = SocketTestType<64, 32>;
using MaxSocketType             = SocketTestType<8192, 8192>;
using MaxElementCountSocketType = SocketTestType<8, 32768>;
using TestedSocketSizeConfigs = ::testing::Types<MinSocketType, MidSocketType, MaxSocketType, MaxElementCountSocketType>;
// end_socket_size_types

template<>
std::size_t Pipc_Sa_Socket_Size_BT<MinSocketType>::payloadSize{MinSocketType::SocketPayloadSize::value};
template<>
std::size_t Pipc_Sa_Socket_Size_BT<MinSocketType>::elementCount{MinSocketType::SocketElementMax::value};

template<>
std::size_t Pipc_Sa_Socket_Size_BT<MidSocketType>::payloadSize{MidSocketType::SocketPayloadSize::value};
template<>
std::size_t Pipc_Sa_Socket_Size_BT<MidSocketType>::elementCount{MidSocketType::SocketElementMax::value};

template<>
std::size_t Pipc_Sa_Socket_Size_BT<MaxSocketType>::payloadSize{MaxSocketType::SocketPayloadSize::value};
template<>
std::size_t Pipc_Sa_Socket_Size_BT<MaxSocketType>::elementCount{MaxSocketType::SocketElementMax::value};

template<>
std::size_t Pipc_Sa_Socket_Size_BT<MaxElementCountSocketType>::payloadSize{
    MaxElementCountSocketType::SocketPayloadSize::value};
template<>
std::size_t Pipc_Sa_Socket_Size_BT<MaxElementCountSocketType>::elementCount{
    MaxElementCountSocketType::SocketElementMax::value};
