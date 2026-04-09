/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2026 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================
//  I N I T I A L   A U T H O R   I D E N T I T Y
//-----------------------------------------------------------------------------
//  Name: Umme Kulsoom
//  Department: MS/EBS1-SWC
//=============================================================================
/// @file persistency_unittest.cpp
//-----------------------------------------------------------------------------
/// @brief Contains unit test cases for the content of persistency.cpp
//-----------------------------------------------------------------------------

#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include <ara/core/instance_specifier.h>
#include <ara/core/string.h>
#include <ara/core/result.h>
#include <ara/per/key_value_storage.h>
#include <ara/per/shared_handle.h>
#include <ara/per/per_error_domain.h>
#include <ara/per/file_storage.h>
#include <ara/per/unique_handle.h>
#include <ara/per/read_write_accessor.h>

#include <cstdlib>
#include <memory>

using ::testing::_;
using ::testing::Return;
using ::testing::NiceMock;

#include "persistency.hpp"

// ---------------------------------------------------------------------------
// Forward declarations of free functions under test (defined in persistency.cpp)
// ---------------------------------------------------------------------------
int WriteToDatabase(const ara::core::String& database,
                    const ara::core::String& key,
                    const ara::core::String& value);

int UpdateSparePartNumber(const ara::core::String& database,
                          const ara::core::String& sparePartNumber);

void WriteToFile(ara::core::StringView shortName,
                 ara::core::StringView filename,
                 ara::core::StringView message,
                 ara::per::OpenMode mode);

bool ReadFromDatabase(ara::core::StringView database,
                      ara::core::StringView key);

// ─────────────────────────────────────────────────────────────────────────────
// GMock class for KeyValueStorage (pure virtual interface)
// ─────────────────────────────────────────────────────────────────────────────
class MockKeyValueStorage : public ara::per::KeyValueStorage
{
public:
    MOCK_METHOD(ara::core::Result<ara::core::Vector<ara::core::String>>,
                GetAllKeys, (), (const, noexcept, override));
    MOCK_METHOD(ara::core::Result<bool>,
                KeyExists, (ara::core::StringView key), (const, noexcept, override));
    MOCK_METHOD(ara::core::Result<void>,
                RemoveKey, (ara::core::StringView key), (noexcept, override));
    MOCK_METHOD(ara::core::Result<void>,
                RecoverKey, (ara::core::StringView key), (noexcept, override));
    MOCK_METHOD(ara::core::Result<void>,
                ResetKey, (ara::core::StringView key), (noexcept, override));
    MOCK_METHOD(ara::core::Result<void>,
                RemoveAllKeys, (), (noexcept, override));
    MOCK_METHOD(ara::core::Result<void>,
                SyncToStorage, (), (noexcept, override));
    MOCK_METHOD(ara::core::Result<void>,
                DiscardPendingChanges, (), (noexcept, override));
    MOCK_METHOD((ara::core::Result<ara::core::Vector<uint8_t>>),
                FetchValueFromRamtable,
                (ara::core::StringView key, uint16_t kvs_type),
                (const, noexcept, override));
    MOCK_METHOD(ara::core::Result<void>,
                SetValueToRamtable,
                (ara::core::StringView key,
                 ara::core::Span<const uint8_t> value,
                 uint16_t kvs_type),
                (noexcept, override));
    MOCK_METHOD(bool, IsWritable, (), (const, noexcept, override));
    MOCK_METHOD(ara::core::Result<void>,
                SetValueAny,
                (ara::core::StringView key, AnyValue value),
                (noexcept, override));
};

// Forward declaration for MockFileStorage (fully defined later in this file).
class MockFileStorage;

// ─────────────────────────────────────────────────────────────────────────────
// Mock interface for the three ara::per free functions under test.
//
// The SharedHandle<T> private ctor is accessible via HandleFactory (friend).
// We provide HandleFactory here so we can construct a valid SharedHandle for
// tests without linking the real persistency library.
// ─────────────────────────────────────────────────────────────────────────────

// ─────────────────────────────────────────────────────────────────────────────
// Pure-virtual interface that mirrors the three free functions.
// ─────────────────────────────────────────────────────────────────────────────
class IPerApi
{
public:
    virtual ~IPerApi() = default;

    virtual ara::core::Result<ara::per::SharedHandle<ara::per::FileStorage>>
    OpenFileStorage(const ara::core::InstanceSpecifier& fs) noexcept = 0;

    virtual ara::core::Result<ara::per::SharedHandle<ara::per::KeyValueStorage>>
    OpenKeyValueStorage(const ara::core::InstanceSpecifier& kvs) noexcept = 0;

    virtual ara::core::Result<void>
    RemoveKeyValueStorageCache(std::shared_ptr<void> kvsImpl) noexcept = 0;
};

// ─────────────────────────────────────────────────────────────────────────────
// GMock implementation of IPerApi.
// ─────────────────────────────────────────────────────────────────────────────
class MockPerApi : public IPerApi
{
public:
    MOCK_METHOD(
        (ara::core::Result<ara::per::SharedHandle<ara::per::FileStorage>>),
        OpenFileStorage,
        (const ara::core::InstanceSpecifier& fs),
        (noexcept, override));

    MOCK_METHOD(
        (ara::core::Result<ara::per::SharedHandle<ara::per::KeyValueStorage>>),
        OpenKeyValueStorage,
        (const ara::core::InstanceSpecifier& kvs),
        (noexcept, override));

    MOCK_METHOD(
        ara::core::Result<void>,
        RemoveKeyValueStorageCache,
        (std::shared_ptr<void> kvsImpl),
        (noexcept, override));
};

// Test seam binding for ara::per free-function substitutions.
// A thread-local slot avoids mutable global state shared across test threads.
static IPerApi*& PerApiMockSlot() noexcept
{
    static thread_local IPerApi* currentMock{nullptr};
    return currentMock;
}

class ScopedPerApiMockBinding final
{
public:
    explicit ScopedPerApiMockBinding(IPerApi& api) noexcept
        : previous_(PerApiMockSlot())
    {
        PerApiMockSlot() = &api;
    }

    ~ScopedPerApiMockBinding()
    {
        PerApiMockSlot() = previous_;
    }

    ScopedPerApiMockBinding(const ScopedPerApiMockBinding&) = delete;
    ScopedPerApiMockBinding& operator=(const ScopedPerApiMockBinding&) = delete;

private:
    IPerApi* previous_;
};

static IPerApi& ActivePerApiMock() noexcept
{
    IPerApi* mock = PerApiMockSlot();
    if (mock == nullptr)
    {
        std::abort();
    }
    return *mock;
}

namespace ara { namespace per {

class HandleFactory
{
public:
    template <typename T>
    static SharedHandle<T> MakeSharedHandle(std::shared_ptr<T> ptr)
    {
        return SharedHandle<T>(std::move(ptr));
    }

    template <typename T>
    static UniqueHandle<T> MakeUniqueHandle(std::unique_ptr<T> ptr)
    {
        return UniqueHandle<T>(std::move(ptr));
    }
};

// Link-time substitutions delegate to fixture-provided MockPerApi.
ara::core::Result<SharedHandle<FileStorage>>
OpenFileStorage(const ara::core::InstanceSpecifier& fs) noexcept
{
    return ActivePerApiMock().OpenFileStorage(fs);
}

ara::core::Result<SharedHandle<KeyValueStorage>>
OpenKeyValueStorage(const ara::core::InstanceSpecifier& kvs) noexcept
{
    return ActivePerApiMock().OpenKeyValueStorage(kvs);
}

ara::core::Result<void>
RemoveKeyValueStorageCache(std::shared_ptr<void> kvsImpl) noexcept
{
    return ActivePerApiMock().RemoveKeyValueStorageCache(std::move(kvsImpl));
}

}} // namespace ara::per

// ─────────────────────────────────────────────────────────────────────────────
// Test fixture for WriteToDatabase
// ─────────────────────────────────────────────────────────────────────────────
class WriteToDatabaseTest : public ::testing::Test
{
protected:
    std::unique_ptr<ScopedPerApiMockBinding> perApiBinding_;
    NiceMock<MockPerApi>          perApi_;
    NiceMock<MockKeyValueStorage> kvsMock_;

    void SetUp() override
    {
        perApiBinding_ = std::make_unique<ScopedPerApiMockBinding>(perApi_);

        // Default: OpenKeyValueStorage succeeds and returns kvsMock_.
        ON_CALL(perApi_, OpenKeyValueStorage(_))
            .WillByDefault([this](const ara::core::InstanceSpecifier&) {
                auto sp = std::shared_ptr<ara::per::KeyValueStorage>(&kvsMock_, [](ara::per::KeyValueStorage*){});
                return ara::core::Result<ara::per::SharedHandle<ara::per::KeyValueStorage>>(
                    ara::per::HandleFactory::MakeSharedHandle<ara::per::KeyValueStorage>(std::move(sp)));
            });

        ON_CALL(kvsMock_, IsWritable()).WillByDefault(Return(true));
        ON_CALL(kvsMock_, RemoveAllKeys()).WillByDefault(Return(ara::core::Result<void>()));
        ON_CALL(kvsMock_, SyncToStorage()).WillByDefault(Return(ara::core::Result<void>()));
        ON_CALL(kvsMock_, SetValueAny(_, _)).WillByDefault(Return(ara::core::Result<void>()));
    }

    void TearDown() override { perApiBinding_.reset(); }

    MockKeyValueStorage& mock() { return kvsMock_; }
    MockPerApi& perApi() { return perApi_; }
};

// ─────────────────────────────────────────────────────────────────────────────
// Test cases for WriteToDatabase
// ─────────────────────────────────────────────────────────────────────────────

/// TC-1: Happy path – all operations succeed → EXIT_SUCCESS
TEST_F(WriteToDatabaseTest, HappyPath_ReturnsSuccess)
{
    EXPECT_CALL(mock(), RemoveAllKeys())
        .WillOnce(Return(ara::core::Result<void>()));
    EXPECT_CALL(mock(), IsWritable()).WillRepeatedly(Return(true));
    EXPECT_CALL(mock(), SetValueAny(_, _))
        .WillOnce(Return(ara::core::Result<void>()));
    EXPECT_CALL(mock(), SyncToStorage())
        .WillOnce(Return(ara::core::Result<void>()));

    const int result = WriteToDatabase("DB1_R_PORT", "test_key", "test_value");

    EXPECT_EQ(result, EXIT_SUCCESS);
}

/// TC-2: OpenKeyValueStorage fails → EXIT_FAILURE (step 2 error path)
TEST_F(WriteToDatabaseTest, OpenKeyValueStorage_Fails_ReturnsFailure)
{
    EXPECT_CALL(perApi(), OpenKeyValueStorage(_))
        .WillOnce(Return(ara::core::Result<ara::per::SharedHandle<ara::per::KeyValueStorage>>::FromError(
            ara::core::ErrorCode(ara::per::PerErrc::kStorageNotFound))));

    const int result = WriteToDatabase("DB1_R_PORT", "test_key", "test_value");

    EXPECT_EQ(result, EXIT_FAILURE);
}

/// TC-3: RemoveAllKeys fails → EXIT_FAILURE (step 3 error path)
TEST_F(WriteToDatabaseTest, RemoveAllKeys_Fails_ReturnsFailure)
{
    EXPECT_CALL(mock(), RemoveAllKeys())
        .WillOnce(Return(ara::core::Result<void>::FromError(
            ara::core::ErrorCode(ara::per::PerErrc::kPhysicalStorageFailure))));

    const int result = WriteToDatabase("DB1_R_PORT", "test_key", "test_value");

    EXPECT_EQ(result, EXIT_FAILURE);
}

/// TC-4: SetValue (IsWritable returns false → kIllegalWriteAccess) → EXIT_FAILURE (step 4 error path)
TEST_F(WriteToDatabaseTest, SetValue_Fails_DueToReadOnlyStorage_ReturnsFailure)
{
    EXPECT_CALL(mock(), RemoveAllKeys())
        .WillOnce(Return(ara::core::Result<void>()));
    // Returning false from IsWritable causes SetValue<T> to return kIllegalWriteAccess
    EXPECT_CALL(mock(), IsWritable()).WillRepeatedly(Return(false));

    const int result = WriteToDatabase("DB1_R_PORT", "test_key", "test_value");

    EXPECT_EQ(result, EXIT_FAILURE);
}

/// TC-5: SetValueAny (underlying serialization) fails → EXIT_FAILURE (step 4 error path)
TEST_F(WriteToDatabaseTest, SetValue_Fails_DueToStorageError_ReturnsFailure)
{
    EXPECT_CALL(mock(), RemoveAllKeys())
        .WillOnce(Return(ara::core::Result<void>()));
    EXPECT_CALL(mock(), IsWritable()).WillRepeatedly(Return(true));
    EXPECT_CALL(mock(), SetValueAny(_, _))
        .WillOnce(Return(ara::core::Result<void>::FromError(
            ara::core::ErrorCode(ara::per::PerErrc::kPhysicalStorageFailure))));

    const int result = WriteToDatabase("DB1_R_PORT", "test_key", "test_value");

    EXPECT_EQ(result, EXIT_FAILURE);
}

/// TC-6: SyncToStorage fails → EXIT_FAILURE (step 5 error path)
TEST_F(WriteToDatabaseTest, SyncToStorage_Fails_ReturnsFailure)
{
    EXPECT_CALL(mock(), RemoveAllKeys())
        .WillOnce(Return(ara::core::Result<void>()));
    EXPECT_CALL(mock(), IsWritable()).WillRepeatedly(Return(true));
    EXPECT_CALL(mock(), SetValueAny(_, _))
        .WillOnce(Return(ara::core::Result<void>()));
    EXPECT_CALL(mock(), SyncToStorage())
        .WillOnce(Return(ara::core::Result<void>::FromError(
            ara::core::ErrorCode(ara::per::PerErrc::kPhysicalStorageFailure))));

    const int result = WriteToDatabase("DB1_R_PORT", "test_key", "test_value");

    EXPECT_EQ(result, EXIT_FAILURE);
}

/// TC-7: RemoveAllKeys is called exactly once per WriteToDatabase invocation
TEST_F(WriteToDatabaseTest, RemoveAllKeys_CalledExactlyOnce)
{
    EXPECT_CALL(mock(), RemoveAllKeys()).Times(1)
        .WillOnce(Return(ara::core::Result<void>()));
    EXPECT_CALL(mock(), IsWritable()).WillRepeatedly(Return(true));
    EXPECT_CALL(mock(), SetValueAny(_, _))
        .WillOnce(Return(ara::core::Result<void>()));
    EXPECT_CALL(mock(), SyncToStorage())
        .WillOnce(Return(ara::core::Result<void>()));

    WriteToDatabase("DB1_R_PORT", "test_key", "test_value");
}

/// TC-8: SyncToStorage is called exactly once on success
TEST_F(WriteToDatabaseTest, SyncToStorage_CalledExactlyOnce)
{
    EXPECT_CALL(mock(), RemoveAllKeys())
        .WillOnce(Return(ara::core::Result<void>()));
    EXPECT_CALL(mock(), IsWritable()).WillRepeatedly(Return(true));
    EXPECT_CALL(mock(), SetValueAny(_, _))
        .WillOnce(Return(ara::core::Result<void>()));
    EXPECT_CALL(mock(), SyncToStorage()).Times(1)
        .WillOnce(Return(ara::core::Result<void>()));

    WriteToDatabase("DB1_R_PORT", "test_key", "test_value");
}

/// TC-9: Empty key and value strings are accepted without error
TEST_F(WriteToDatabaseTest, EmptyKeyAndValue_ReturnsSuccess)
{
    EXPECT_CALL(mock(), RemoveAllKeys())
        .WillOnce(Return(ara::core::Result<void>()));
    EXPECT_CALL(mock(), IsWritable()).WillRepeatedly(Return(true));
    EXPECT_CALL(mock(), SetValueAny(_, _))
        .WillOnce(Return(ara::core::Result<void>()));
    EXPECT_CALL(mock(), SyncToStorage())
        .WillOnce(Return(ara::core::Result<void>()));

    const int result = WriteToDatabase("DB1_R_PORT", "", "");

    EXPECT_EQ(result, EXIT_SUCCESS);
}

/// TC-10: SyncToStorage is NOT called when SetValue fails (early return)
TEST_F(WriteToDatabaseTest, SyncToStorage_NotCalled_WhenSetValueFails)
{
    EXPECT_CALL(mock(), RemoveAllKeys())
        .WillOnce(Return(ara::core::Result<void>()));
    EXPECT_CALL(mock(), IsWritable()).WillRepeatedly(Return(true));
    EXPECT_CALL(mock(), SetValueAny(_, _))
        .WillOnce(Return(ara::core::Result<void>::FromError(
            ara::core::ErrorCode(ara::per::PerErrc::kPhysicalStorageFailure))));
    EXPECT_CALL(mock(), SyncToStorage()).Times(0);

    WriteToDatabase("DB1_R_PORT", "key", "value");
}

// ─────────────────────────────────────────────────────────────────────────────
// Test fixture for UpdateSparePartNumber
// ─────────────────────────────────────────────────────────────────────────────
class UpdateSparePartNumberTest : public ::testing::Test
{
protected:
    std::unique_ptr<ScopedPerApiMockBinding> perApiBinding_;
    NiceMock<MockPerApi>          perApi_;
    NiceMock<MockKeyValueStorage> kvsMock_;

    void SetUp() override
    {
        perApiBinding_ = std::make_unique<ScopedPerApiMockBinding>(perApi_);

        ON_CALL(perApi_, OpenKeyValueStorage(_))
            .WillByDefault([this](const ara::core::InstanceSpecifier&) {
                auto sp = std::shared_ptr<ara::per::KeyValueStorage>(&kvsMock_, [](ara::per::KeyValueStorage*){});
                return ara::core::Result<ara::per::SharedHandle<ara::per::KeyValueStorage>>(
                    ara::per::HandleFactory::MakeSharedHandle<ara::per::KeyValueStorage>(std::move(sp)));
            });

        ON_CALL(kvsMock_, IsWritable()).WillByDefault(Return(true));
        ON_CALL(kvsMock_, SetValueAny(_, _)).WillByDefault(Return(ara::core::Result<void>()));
        ON_CALL(kvsMock_, SyncToStorage()).WillByDefault(Return(ara::core::Result<void>()));
    }

    void TearDown() override { perApiBinding_.reset(); }

    MockKeyValueStorage& mock() { return kvsMock_; }
    MockPerApi& perApi() { return perApi_; }
};

// ─────────────────────────────────────────────────────────────────────────────
// Test cases for UpdateSparePartNumber
// ─────────────────────────────────────────────────────────────────────────────

/// TC-1: Happy path – all operations succeed → EXIT_SUCCESS
TEST_F(UpdateSparePartNumberTest, HappyPath_ReturnsSuccess)
{
    EXPECT_CALL(mock(), IsWritable()).WillRepeatedly(Return(true));
    EXPECT_CALL(mock(), SetValueAny(_, _))
        .WillOnce(Return(ara::core::Result<void>()));
    EXPECT_CALL(mock(), SyncToStorage())
        .WillOnce(Return(ara::core::Result<void>()));

    const int result = UpdateSparePartNumber("DB2_R_PORT", "702000381AA");

    EXPECT_EQ(result, EXIT_SUCCESS);
}

/// TC-2: OpenKeyValueStorage fails → EXIT_FAILURE
TEST_F(UpdateSparePartNumberTest, OpenKeyValueStorage_Fails_ReturnsFailure)
{
    EXPECT_CALL(perApi(), OpenKeyValueStorage(_))
        .WillOnce(Return(ara::core::Result<ara::per::SharedHandle<ara::per::KeyValueStorage>>::FromError(
            ara::core::ErrorCode(ara::per::PerErrc::kStorageNotFound))));

    const int result = UpdateSparePartNumber("DB2_R_PORT", "702000381AA");

    EXPECT_EQ(result, EXIT_FAILURE);
}

/// TC-3: SetValue fails because storage is read-only (IsWritable = false) → EXIT_FAILURE
TEST_F(UpdateSparePartNumberTest, SetValue_Fails_DueToReadOnlyStorage_ReturnsFailure)
{
    EXPECT_CALL(mock(), IsWritable()).WillRepeatedly(Return(false));

    const int result = UpdateSparePartNumber("DB2_R_PORT", "702000381AA");

    EXPECT_EQ(result, EXIT_FAILURE);
}

/// TC-4: SetValueAny (serialization layer) fails → EXIT_FAILURE
TEST_F(UpdateSparePartNumberTest, SetValue_Fails_DueToStorageError_ReturnsFailure)
{
    EXPECT_CALL(mock(), IsWritable()).WillRepeatedly(Return(true));
    EXPECT_CALL(mock(), SetValueAny(_, _))
        .WillOnce(Return(ara::core::Result<void>::FromError(
            ara::core::ErrorCode(ara::per::PerErrc::kPhysicalStorageFailure))));

    const int result = UpdateSparePartNumber("DB2_R_PORT", "702000381AA");

    EXPECT_EQ(result, EXIT_FAILURE);
}

/// TC-5: SyncToStorage fails → EXIT_FAILURE
TEST_F(UpdateSparePartNumberTest, SyncToStorage_Fails_ReturnsFailure)
{
    EXPECT_CALL(mock(), IsWritable()).WillRepeatedly(Return(true));
    EXPECT_CALL(mock(), SetValueAny(_, _))
        .WillOnce(Return(ara::core::Result<void>()));
    EXPECT_CALL(mock(), SyncToStorage())
        .WillOnce(Return(ara::core::Result<void>::FromError(
            ara::core::ErrorCode(ara::per::PerErrc::kPhysicalStorageFailure))));

    const int result = UpdateSparePartNumber("DB2_R_PORT", "702000381AA");

    EXPECT_EQ(result, EXIT_FAILURE);
}

/// TC-6: The key passed to SetValue is always "sparePartNumber" regardless of the spare part value
TEST_F(UpdateSparePartNumberTest, SetValue_AlwaysUsesSparePartNumberKey)
{
    EXPECT_CALL(mock(), IsWritable()).WillRepeatedly(Return(true));
    // Verify the key argument is exactly "sparePartNumber"
    EXPECT_CALL(mock(), SetValueAny(ara::core::StringView("sparePartNumber"), _))
        .WillOnce(Return(ara::core::Result<void>()));
    EXPECT_CALL(mock(), SyncToStorage())
        .WillOnce(Return(ara::core::Result<void>()));

    UpdateSparePartNumber("DB2_R_PORT", "some_spare_part_value");
}

/// TC-7: SyncToStorage is NOT called when SetValue fails (early return guard)
TEST_F(UpdateSparePartNumberTest, SyncToStorage_NotCalled_WhenSetValueFails)
{
    EXPECT_CALL(mock(), IsWritable()).WillRepeatedly(Return(true));
    EXPECT_CALL(mock(), SetValueAny(_, _))
        .WillOnce(Return(ara::core::Result<void>::FromError(
            ara::core::ErrorCode(ara::per::PerErrc::kPhysicalStorageFailure))));
    EXPECT_CALL(mock(), SyncToStorage()).Times(0);

    UpdateSparePartNumber("DB2_R_PORT", "702000381AA");
}

/// TC-8: SetValue and SyncToStorage are each called exactly once on success
TEST_F(UpdateSparePartNumberTest, SetValueAndSyncToStorage_EachCalledOnce)
{
    EXPECT_CALL(mock(), IsWritable()).WillRepeatedly(Return(true));
    EXPECT_CALL(mock(), SetValueAny(_, _)).Times(1)
        .WillOnce(Return(ara::core::Result<void>()));
    EXPECT_CALL(mock(), SyncToStorage()).Times(1)
        .WillOnce(Return(ara::core::Result<void>()));

    UpdateSparePartNumber("DB2_R_PORT", "702000381AA");
}

/// TC-9: Different spare part number values are forwarded without altering the return code
TEST_F(UpdateSparePartNumberTest, DifferentSparePartValues_AllReturnSuccess)
{
    const ara::core::String values[] = {"000000000AA", "999999999ZZ", ""};
    for (const auto& val : values)
    {
        EXPECT_EQ(UpdateSparePartNumber("DB2_R_PORT", val), EXIT_SUCCESS)
            << "Failed for spare part value: " << val.c_str();
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// GMock class for ReadWriteAccessor (inherits ReadAccessor – all pure virtuals)
// ─────────────────────────────────────────────────────────────────────────────
class MockReadWriteAccessor : public ara::per::ReadWriteAccessor
{
public:
    // From ReadWriteAccessor
    MOCK_METHOD(ara::core::Result<void>, SyncToFile, (), (noexcept, override));
    MOCK_METHOD(ara::core::Result<void>, SetFileSize, (std::uint64_t), (noexcept, override));
    MOCK_METHOD(ara::core::Result<void>, WriteText, (ara::core::StringView), (noexcept, override));
    MOCK_METHOD(ara::core::Result<void>, WriteBinary, (ara::core::Span<const ara::core::Byte>), (noexcept, override));
    // operator<< is not used by the SUT – provide a trivial concrete implementation
    ara::per::ReadWriteAccessor& operator<<(ara::core::StringView /*s*/) noexcept override { return *this; }
    // From ReadAccessor
    MOCK_METHOD(ara::core::Result<char>, PeekChar, (), (const, noexcept, override));
    MOCK_METHOD(ara::core::Result<ara::core::Byte>, PeekByte, (), (const, noexcept, override));
    MOCK_METHOD(ara::core::Result<char>, GetChar, (), (noexcept, override));
    MOCK_METHOD(ara::core::Result<ara::core::Byte>, GetByte, (), (noexcept, override));
    MOCK_METHOD(ara::core::Result<ara::core::String>, ReadText, (), (noexcept, override));
    MOCK_METHOD(ara::core::Result<ara::core::String>, ReadText, (std::uint64_t), (noexcept, override));
    MOCK_METHOD(ara::core::Result<ara::core::Vector<ara::core::Byte>>, ReadBinary, (), (noexcept, override));
    MOCK_METHOD(ara::core::Result<ara::core::Vector<ara::core::Byte>>, ReadBinary, (std::uint64_t), (noexcept, override));
    MOCK_METHOD(ara::core::Result<ara::core::String>, ReadLine, (char), (noexcept, override));
    MOCK_METHOD(std::uint64_t, GetSize, (), (const, noexcept, override));
    MOCK_METHOD(std::uint64_t, GetPosition, (), (const, noexcept, override));
    MOCK_METHOD(ara::core::Result<void>, SetPosition, (std::uint64_t), (noexcept, override));
    MOCK_METHOD(ara::core::Result<std::uint64_t>, MovePosition, (ara::per::Origin, std::int64_t), (noexcept, override));
    MOCK_METHOD(bool, IsEof, (), (const, noexcept, override));
};

// ─────────────────────────────────────────────────────────────────────────────
// GMock class for FileStorage (all pure virtuals)
// ─────────────────────────────────────────────────────────────────────────────
class MockFileStorage : public ara::per::FileStorage
{
public:
    MOCK_METHOD((ara::core::Result<ara::core::Vector<ara::core::String>>),
                GetAllFileNames, (), (const, noexcept, override));
    MOCK_METHOD(ara::core::Result<bool>,
                FileExists, (ara::core::StringView), (const, noexcept, override));
    MOCK_METHOD((ara::core::Result<ara::per::UniqueHandle<ara::per::ReadWriteAccessor>>),
                OpenFileReadWrite, (ara::core::StringView), (noexcept, override));
    MOCK_METHOD((ara::core::Result<ara::per::UniqueHandle<ara::per::ReadWriteAccessor>>),
                OpenFileReadWrite, (ara::core::StringView, ara::per::OpenMode), (noexcept, override));
    MOCK_METHOD((ara::core::Result<ara::per::UniqueHandle<ara::per::ReadWriteAccessor>>),
                OpenFileReadWrite,
                (ara::core::StringView, ara::per::OpenMode, ara::core::Span<ara::core::Byte>),
                (noexcept, override));
    MOCK_METHOD((ara::core::Result<ara::per::UniqueHandle<ara::per::ReadAccessor>>),
                OpenFileReadOnly, (ara::core::StringView), (noexcept, override));
    MOCK_METHOD((ara::core::Result<ara::per::UniqueHandle<ara::per::ReadAccessor>>),
                OpenFileReadOnly, (ara::core::StringView, ara::per::OpenMode), (noexcept, override));
    MOCK_METHOD((ara::core::Result<ara::per::UniqueHandle<ara::per::ReadAccessor>>),
                OpenFileReadOnly,
                (ara::core::StringView, ara::per::OpenMode, ara::core::Span<ara::core::Byte>),
                (noexcept, override));
    MOCK_METHOD((ara::core::Result<ara::per::UniqueHandle<ara::per::ReadWriteAccessor>>),
                OpenFileWriteOnly, (ara::core::StringView), (noexcept, override));
    MOCK_METHOD((ara::core::Result<ara::per::UniqueHandle<ara::per::ReadWriteAccessor>>),
                OpenFileWriteOnly, (ara::core::StringView, ara::per::OpenMode), (noexcept, override));
    MOCK_METHOD((ara::core::Result<ara::per::UniqueHandle<ara::per::ReadWriteAccessor>>),
                OpenFileWriteOnly,
                (ara::core::StringView, ara::per::OpenMode, ara::core::Span<ara::core::Byte>),
                (noexcept, override));
    MOCK_METHOD(ara::core::Result<void>, DeleteFile, (ara::core::StringView), (noexcept, override));
    MOCK_METHOD(ara::core::Result<void>, RecoverFile, (ara::core::StringView), (noexcept, override));
    MOCK_METHOD(ara::core::Result<void>, ResetFile, (ara::core::StringView), (noexcept, override));
    MOCK_METHOD(ara::core::Result<std::uint64_t>, GetCurrentFileSize, (ara::core::StringView), (const, noexcept, override));
    MOCK_METHOD(ara::core::Result<ara::per::FileInfo>, GetFileInfo, (ara::core::StringView), (const, noexcept, override));
};

// ─────────────────────────────────────────────────────────────────────────────
// Helper: build a UniqueHandle<ReadWriteAccessor> from a shared_ptr via
//         HandleFactory (friend of UniqueHandle<T>).
// ─────────────────────────────────────────────────────────────────────────────
// ─────────────────────────────────────────────────────────────────────────────
// Helper: build a UniqueHandle<ReadWriteAccessor> from a unique_ptr.
// ─────────────────────────────────────────────────────────────────────────────
static ara::per::UniqueHandle<ara::per::ReadWriteAccessor>
MakeRwHandle(std::unique_ptr<ara::per::ReadWriteAccessor> ptr)
{
    return ara::per::HandleFactory::MakeUniqueHandle<ara::per::ReadWriteAccessor>(
        std::move(ptr));
}

// Helper: wrap a raw ReadWriteAccessor* in a UniqueHandle, transferring
//         ownership.  The caller must NOT delete the pointer afterwards —
//         the UniqueHandle (and the WriteToFile SUT) will own the lifetime.
static ara::per::UniqueHandle<ara::per::ReadWriteAccessor>
MakeAccessorHandle(ara::per::ReadWriteAccessor* raw)
{
    return ara::per::HandleFactory::MakeUniqueHandle<ara::per::ReadWriteAccessor>(
        std::unique_ptr<ara::per::ReadWriteAccessor>(raw));
}

// ─────────────────────────────────────────────────────────────────────────────
// Test fixture for WriteToFile
//
// Strategy: a NiceMock<MockReadWriteAccessor> is heap-allocated and its raw
// pointer is remembered for EXPECT_CALL / ON_CALL.  On the first
// OpenFileReadWrite call it is transferred into a UniqueHandle and ownership
// moves to the SUT.  All expectations are verified before WriteToFile returns.
// ─────────────────────────────────────────────────────────────────────────────
class WriteToFileTest : public ::testing::Test
{
protected:
    std::unique_ptr<ScopedPerApiMockBinding> perApiBinding_;
    NiceMock<MockPerApi>      perApi_;
    NiceMock<MockFileStorage> fsMock_;

    void SetUp() override
    {
        perApiBinding_ = std::make_unique<ScopedPerApiMockBinding>(perApi_);

        // Default: OpenFileStorage succeeds and returns fsMock_.
        ON_CALL(perApi_, OpenFileStorage(_))
            .WillByDefault([this](const ara::core::InstanceSpecifier&) {
                auto sp = std::shared_ptr<ara::per::FileStorage>(&fsMock_, [](ara::per::FileStorage*){});
                return ara::core::Result<ara::per::SharedHandle<ara::per::FileStorage>>(
                    ara::per::HandleFactory::MakeSharedHandle<ara::per::FileStorage>(std::move(sp)));
            });

        auto owned = new NiceMock<MockReadWriteAccessor>();
        rwRaw_ = owned;

        ON_CALL(*rwRaw_, WriteText(_)).WillByDefault(Return(ara::core::Result<void>()));
        ON_CALL(*rwRaw_, SyncToFile()).WillByDefault(Return(ara::core::Result<void>()));

        ON_CALL(fsMock_,
                OpenFileReadWrite(::testing::An<ara::core::StringView>(),
                                  ::testing::An<ara::per::OpenMode>()))
            .WillByDefault([this](ara::core::StringView, ara::per::OpenMode) {
                auto uptr = std::unique_ptr<ara::per::ReadWriteAccessor>(rwRaw_);
                rwRaw_ = nullptr;
                return ara::core::Result<ara::per::UniqueHandle<ara::per::ReadWriteAccessor>>(
                    MakeRwHandle(std::move(uptr)));
            });
    }

    void TearDown() override
    {
        if (rwRaw_ != nullptr)
        {
            delete rwRaw_;
            rwRaw_ = nullptr;
        }
        perApiBinding_.reset();
    }

    MockFileStorage&        fsMock() { return fsMock_; }
    MockReadWriteAccessor&  rwMock() { return *rwRaw_; }
    MockPerApi&             perApi() { return perApi_; }

    NiceMock<MockReadWriteAccessor>* rwRaw_{nullptr};
};

// ─────────────────────────────────────────────────────────────────────────────
// Test cases for WriteToFile
// ─────────────────────────────────────────────────────────────────────────────

/// TC-1: Happy path – all operations succeed; no crash, no assertions fired
TEST_F(WriteToFileTest, HappyPath_AllOperationsSucceed)
{
    EXPECT_CALL(rwMock(), WriteText(_))
        .WillOnce(Return(ara::core::Result<void>()));
    EXPECT_CALL(rwMock(), SyncToFile())
        .WillOnce(Return(ara::core::Result<void>()));

    WriteToFile("File_R_Port", "test.txt", "hello", ara::per::OpenMode::kTruncate);
}

/// TC-2: OpenFileStorage fails – WriteText and SyncToFile must NOT be called
TEST_F(WriteToFileTest, OpenFileStorage_Fails_DoesNotProceed)
{
    EXPECT_CALL(perApi(), OpenFileStorage(_))
        .WillOnce(Return(ara::core::Result<ara::per::SharedHandle<ara::per::FileStorage>>::FromError(
            ara::core::ErrorCode(ara::per::PerErrc::kStorageNotFound))));

    EXPECT_CALL(rwMock(), WriteText(_)).Times(0);
    EXPECT_CALL(rwMock(), SyncToFile()).Times(0);

    WriteToFile("File_R_Port", "test.txt", "hello", ara::per::OpenMode::kTruncate);
}

/// TC-3: OpenFileReadWrite fails – WriteText and SyncToFile must NOT be called
TEST_F(WriteToFileTest, OpenFileReadWrite_Fails_DoesNotProceed)
{
    EXPECT_CALL(fsMock(), OpenFileReadWrite(
                              ::testing::An<ara::core::StringView>(),
                              ::testing::An<ara::per::OpenMode>()))
        .WillOnce(Return(ara::core::Result<ara::per::UniqueHandle<ara::per::ReadWriteAccessor>>::FromError(
            ara::core::ErrorCode(ara::per::PerErrc::kFileNotFound))));

    EXPECT_CALL(rwMock(), WriteText(_)).Times(0);
    EXPECT_CALL(rwMock(), SyncToFile()).Times(0);

    WriteToFile("File_R_Port", "test.txt", "hello", ara::per::OpenMode::kTruncate);
}

/// TC-4: WriteText fails – SyncToFile must NOT be called
TEST_F(WriteToFileTest, WriteText_Fails_SyncNotCalled)
{
    EXPECT_CALL(rwMock(), WriteText(_))
        .WillOnce(Return(ara::core::Result<void>::FromError(
            ara::core::ErrorCode(ara::per::PerErrc::kPhysicalStorageFailure))));
    EXPECT_CALL(rwMock(), SyncToFile()).Times(0);

    WriteToFile("File_R_Port", "test.txt", "hello", ara::per::OpenMode::kTruncate);
}

/// TC-5: SyncToFile fails – function completes without aborting
TEST_F(WriteToFileTest, SyncToFile_Fails_CompletesGracefully)
{
    EXPECT_CALL(rwMock(), WriteText(_))
        .WillOnce(Return(ara::core::Result<void>()));
    EXPECT_CALL(rwMock(), SyncToFile())
        .WillOnce(Return(ara::core::Result<void>::FromError(
            ara::core::ErrorCode(ara::per::PerErrc::kPhysicalStorageFailure))));

    WriteToFile("File_R_Port", "test.txt", "hello", ara::per::OpenMode::kTruncate);
}

/// TC-6: WriteText and SyncToFile are each called exactly once on the happy path
TEST_F(WriteToFileTest, WriteTextAndSyncToFile_EachCalledOnce)
{
    EXPECT_CALL(rwMock(), WriteText(_)).Times(1)
        .WillOnce(Return(ara::core::Result<void>()));
    EXPECT_CALL(rwMock(), SyncToFile()).Times(1)
        .WillOnce(Return(ara::core::Result<void>()));

    WriteToFile("File_R_Port", "test.txt", "hello", ara::per::OpenMode::kTruncate);
}

/// TC-7: OpenFileReadWrite receives the correct filename and mode arguments
TEST_F(WriteToFileTest, OpenFileReadWrite_ReceivesCorrectArguments)
{
    const ara::core::StringView expectedFile{"my_file.txt"};
    const ara::per::OpenMode    expectedMode{ara::per::OpenMode::kAtTheEnd};

    EXPECT_CALL(fsMock(),
                OpenFileReadWrite(expectedFile, expectedMode))
        .WillOnce([this](ara::core::StringView, ara::per::OpenMode) {
            auto uptr = std::unique_ptr<ara::per::ReadWriteAccessor>(rwRaw_);
            rwRaw_ = nullptr;
            return ara::core::Result<ara::per::UniqueHandle<ara::per::ReadWriteAccessor>>(
                MakeRwHandle(std::move(uptr)));
        });

    WriteToFile("File_R_Port", expectedFile, "data", expectedMode);
}

// ─────────────────────────────────────────────────────────────────────────────
// Test fixture for ReadFromDatabase
// ─────────────────────────────────────────────────────────────────────────────
class ReadFromDatabaseTest : public ::testing::Test
{
protected:
    std::unique_ptr<ScopedPerApiMockBinding> perApiBinding_;
    NiceMock<MockPerApi>          perApi_;
    NiceMock<MockKeyValueStorage> kvsMock_;

    void SetUp() override
    {
        perApiBinding_ = std::make_unique<ScopedPerApiMockBinding>(perApi_);

        ON_CALL(perApi_, OpenKeyValueStorage(_))
            .WillByDefault([this](const ara::core::InstanceSpecifier&) {
                auto sp = std::shared_ptr<ara::per::KeyValueStorage>(&kvsMock_, [](ara::per::KeyValueStorage*){});
                return ara::core::Result<ara::per::SharedHandle<ara::per::KeyValueStorage>>(
                    ara::per::HandleFactory::MakeSharedHandle<ara::per::KeyValueStorage>(std::move(sp)));
            });

        // Default: FetchValueFromRamtable returns an error so GetValue<T> fails.
        ON_CALL(kvsMock_, FetchValueFromRamtable(_, _))
            .WillByDefault(Return(ara::core::Result<ara::core::Vector<uint8_t>>::FromError(
                ara::core::ErrorCode(ara::per::PerErrc::kPhysicalStorageFailure))));
    }

    void TearDown() override { perApiBinding_.reset(); }

    MockKeyValueStorage& mock() { return kvsMock_; }
    MockPerApi& perApi() { return perApi_; }
};

// ─────────────────────────────────────────────────────────────────────────────
// Test cases for ReadFromDatabase
// ─────────────────────────────────────────────────────────────────────────────

/// TC-1: OpenKeyValueStorage fails → returns false
TEST_F(ReadFromDatabaseTest, OpenKeyValueStorage_Fails_ReturnsFalse)
{
    EXPECT_CALL(perApi(), OpenKeyValueStorage(_))
        .WillOnce(Return(ara::core::Result<ara::per::SharedHandle<ara::per::KeyValueStorage>>::FromError(
            ara::core::ErrorCode(ara::per::PerErrc::kStorageNotFound))));

    const bool result = ReadFromDatabase("DB1_R_PORT", "test_key");

    EXPECT_FALSE(result);
}

/// TC-2: OpenKeyValueStorage succeeds, GetValue fails → still returns true
/// (ReadFromDatabase only returns false on OpenKeyValueStorage failure)
TEST_F(ReadFromDatabaseTest, OpenKeyValueStorage_Succeeds_GetValue_Fails_ReturnsTrue)
{
    EXPECT_CALL(mock(), FetchValueFromRamtable(_, _))
        .WillOnce(Return(ara::core::Result<ara::core::Vector<uint8_t>>::FromError(
            ara::core::ErrorCode(ara::per::PerErrc::kPhysicalStorageFailure))));

    const bool result = ReadFromDatabase("DB1_R_PORT", "test_key");

    EXPECT_TRUE(result);
}

/// TC-3: FetchValueFromRamtable is called with exactly the key passed to ReadFromDatabase
TEST_F(ReadFromDatabaseTest, GetValue_CalledWithCorrectKey)
{
    EXPECT_CALL(mock(), FetchValueFromRamtable(ara::core::StringView("my_key"), _))
        .WillOnce(Return(ara::core::Result<ara::core::Vector<uint8_t>>::FromError(
            ara::core::ErrorCode(ara::per::PerErrc::kPhysicalStorageFailure))));

    ReadFromDatabase("DB1_R_PORT", "my_key");
}

/// TC-4: FetchValueFromRamtable is NOT called when OpenKeyValueStorage fails
TEST_F(ReadFromDatabaseTest, FetchValueFromRamtable_NotCalled_WhenOpenFails)
{
    EXPECT_CALL(perApi(), OpenKeyValueStorage(_))
        .WillOnce(Return(ara::core::Result<ara::per::SharedHandle<ara::per::KeyValueStorage>>::FromError(
            ara::core::ErrorCode(ara::per::PerErrc::kStorageNotFound))));

    EXPECT_CALL(mock(), FetchValueFromRamtable(_, _)).Times(0);

    ReadFromDatabase("DB1_R_PORT", "test_key");
}

/// TC-5: FetchValueFromRamtable is called exactly once per ReadFromDatabase invocation
TEST_F(ReadFromDatabaseTest, FetchValueFromRamtable_CalledExactlyOnce)
{
    EXPECT_CALL(mock(), FetchValueFromRamtable(_, _)).Times(1)
        .WillOnce(Return(ara::core::Result<ara::core::Vector<uint8_t>>::FromError(
            ara::core::ErrorCode(ara::per::PerErrc::kPhysicalStorageFailure))));

    ReadFromDatabase("DB1_R_PORT", "test_key");
}

/// TC-6: Empty key string is accepted – function returns true when OpenKVS succeeds
TEST_F(ReadFromDatabaseTest, EmptyKey_OpenSucceeds_ReturnsTrue)
{
    const bool result = ReadFromDatabase("DB1_R_PORT", "");

    EXPECT_TRUE(result);
}

/// TC-7: Return value is strictly false (not merely falsy) when OpenKVS fails
TEST_F(ReadFromDatabaseTest, ReturnValue_IsFalse_OnOpenFailure)
{
    EXPECT_CALL(perApi(), OpenKeyValueStorage(_))
        .WillOnce(Return(ara::core::Result<ara::per::SharedHandle<ara::per::KeyValueStorage>>::FromError(
            ara::core::ErrorCode(ara::per::PerErrc::kStorageNotFound))));

    EXPECT_EQ(ReadFromDatabase("DB1_R_PORT", "any_key"), false);
}

// ─────────────────────────────────────────────────────────────────────────────
// Helper: build a Vector<uint8_t> that Serde<ara::core::String> can deserialize.
// Format: 8-byte little-endian length prefix followed by raw character bytes.
// ─────────────────────────────────────────────────────────────────────────────
static ara::core::Vector<uint8_t>
SerializeString(const std::string& s)
{
    ara::core::Vector<uint8_t> buf(sizeof(uint64_t) + s.size());
    const uint64_t len = static_cast<uint64_t>(s.size());
    std::memcpy(buf.data(), &len, sizeof(uint64_t));
    std::memcpy(buf.data() + sizeof(uint64_t), s.data(), s.size());
    return buf;
}

/// TC-8: GetValue succeeds – result.HasValue() true-branch is taken → returns true
TEST_F(ReadFromDatabaseTest, GetValue_Succeeds_ReturnsTrue)
{
    EXPECT_CALL(mock(), FetchValueFromRamtable(ara::core::StringView("test_key"), _))
        .WillOnce(Return(
            ara::core::Result<ara::core::Vector<uint8_t>>(SerializeString("stored_value"))));

    const bool result = ReadFromDatabase("DB1_R_PORT", "test_key");

    EXPECT_TRUE(result);
}

/// TC-9: GetValue succeeds with an empty string value – true-branch still taken
TEST_F(ReadFromDatabaseTest, GetValue_Succeeds_EmptyValue_ReturnsTrue)
{
    EXPECT_CALL(mock(), FetchValueFromRamtable(_, _))
        .WillOnce(Return(
            ara::core::Result<ara::core::Vector<uint8_t>>(SerializeString(""))));

    const bool result = ReadFromDatabase("DB1_R_PORT", "test_key");

    EXPECT_TRUE(result);
}

// ===========================================================================
// Tests for Executable::PersistencyApp
//
// PersistencyApp orchestrates all four persistence operations:
//
//   PersistencyApp(ctx)  — constructor (logs the context string)
//   Init()               — logs an initialisation message (no return value)
//   Run()                — calls WriteToDatabase → ReadFromDatabase →
//                          UpdateSparePartNumber → WriteToFile in sequence;
//                          aborts the sequence on any failure.
//
// All underlying persistence calls are intercepted via MockPerApi.
// which routes to the per-fixture MockKeyValueStorage / MockFileStorage instances.
// ===========================================================================

class PersistencyAppTest : public ::testing::Test
{
protected:
    std::unique_ptr<ScopedPerApiMockBinding> perApiBinding_;
    NiceMock<MockPerApi>          perApi_;
    NiceMock<MockKeyValueStorage> mock_kvs_;
    NiceMock<MockFileStorage>     mock_fs_;

    void SetUp() override
    {
        perApiBinding_ = std::make_unique<ScopedPerApiMockBinding>(perApi_);

        ON_CALL(perApi_, OpenKeyValueStorage(_))
            .WillByDefault([this](const ara::core::InstanceSpecifier&) {
                auto sp = std::shared_ptr<ara::per::KeyValueStorage>(&mock_kvs_, [](ara::per::KeyValueStorage*){});
                return ara::core::Result<ara::per::SharedHandle<ara::per::KeyValueStorage>>(
                    ara::per::HandleFactory::MakeSharedHandle<ara::per::KeyValueStorage>(std::move(sp)));
            });

        ON_CALL(perApi_, OpenFileStorage(_))
            .WillByDefault([this](const ara::core::InstanceSpecifier&) {
                auto sp = std::shared_ptr<ara::per::FileStorage>(&mock_fs_, [](ara::per::FileStorage*){});
                return ara::core::Result<ara::per::SharedHandle<ara::per::FileStorage>>(
                    ara::per::HandleFactory::MakeSharedHandle<ara::per::FileStorage>(std::move(sp)));
            });

        ON_CALL(mock_kvs_, IsWritable()).WillByDefault(Return(true));
    }

    void TearDown() override { perApiBinding_.reset(); }

    static ara::core::Result<void> VoidOk()
    {
        return ara::core::Result<void>{};
    }

    static ara::core::Result<void> VoidErr(ara::per::PerErrc errc)
    {
        return ara::core::Result<void>::FromError(
            ara::per::MakeErrorCode(errc, 0));
    }

    // Build serialised bytes for GetValue<String> via FetchValueFromRamtable
    static ara::core::Result<ara::core::Vector<uint8_t>>
    FetchOk(const std::string& value)
    {
        return ara::core::Result<ara::core::Vector<uint8_t>>{
            SerializeString(value)};
    }

    // Set up full happy-path expectations for WriteToDatabase
    void ExpectWriteToDatabaseSuccess()
    {
        EXPECT_CALL(mock_kvs_, RemoveAllKeys()).WillOnce(Return(VoidOk()));
        EXPECT_CALL(mock_kvs_, SetValueAny(_, _)).WillOnce(Return(VoidOk()));
        EXPECT_CALL(mock_kvs_, SyncToStorage()).WillOnce(Return(VoidOk()));
    }

    // Set up full happy-path expectations for ReadFromDatabase
    void ExpectReadFromDatabaseSuccess()
    {
        EXPECT_CALL(mock_kvs_, FetchValueFromRamtable(_, _))
            .WillOnce(Return(FetchOk("Hello This is persistency app")));
    }

    // Set up full happy-path expectations for UpdateSparePartNumber
    void ExpectUpdateSparePartNumberSuccess()
    {
        EXPECT_CALL(mock_kvs_, SetValueAny(_, _)).WillOnce(Return(VoidOk()));
        EXPECT_CALL(mock_kvs_, SyncToStorage()).WillOnce(Return(VoidOk()));
    }

    // Set up full happy-path expectations for WriteToFile
    MockReadWriteAccessor* ExpectWriteToFileSuccess()
    {
        auto* rw = new NiceMock<MockReadWriteAccessor>();
        EXPECT_CALL(mock_fs_, OpenFileReadWrite(
                ::testing::An<ara::core::StringView>(),
                ::testing::An<ara::per::OpenMode>()))
            .WillOnce(::testing::Invoke(
                [rw](ara::core::StringView, ara::per::OpenMode)
                    -> ara::core::Result<ara::per::UniqueHandle<ara::per::ReadWriteAccessor>>
                {
                    return ara::core::Result<ara::per::UniqueHandle<ara::per::ReadWriteAccessor>>(
                        MakeAccessorHandle(rw));
                }));
        EXPECT_CALL(*rw, WriteText(_)).WillOnce(Return(VoidOk()));
        EXPECT_CALL(*rw, SyncToFile()).WillOnce(Return(VoidOk()));
        return rw;
    }
};

// ---------------------------------------------------------------------------
// TC-01: Constructor — object can be created without crash
// ---------------------------------------------------------------------------
TEST_F(PersistencyAppTest, ConstructorDoesNotCrash)
{
    EXPECT_NO_THROW(Executable::PersistencyApp app(
        ara::core::StringView("persistency_manager/app")));
}

// ---------------------------------------------------------------------------
// TC-02: Init() — can be called without crash
// ---------------------------------------------------------------------------
TEST_F(PersistencyAppTest, InitDoesNotCrash)
{
    Executable::PersistencyApp app(
        ara::core::StringView("persistency_manager/app"));
    EXPECT_NO_THROW(app.Init());
}

// ---------------------------------------------------------------------------
// TC-03: Run() — all steps succeed → full pipeline executes without crash
// ---------------------------------------------------------------------------
TEST_F(PersistencyAppTest, RunAllStepsSucceedNoException)
{
    // WriteToDatabase: RemoveAllKeys + SetValue + SyncToStorage
    EXPECT_CALL(mock_kvs_, RemoveAllKeys()).WillOnce(Return(VoidOk()));
    // ReadFromDatabase and UpdateSparePartNumber also call SetValueAny/Sync;
    // use InSequence to separate the two KVS sessions.
    {
        ::testing::InSequence seq;
        // WriteToDatabase — SetValue + SyncToStorage
        EXPECT_CALL(mock_kvs_, SetValueAny(_, _)).WillOnce(Return(VoidOk()));
        EXPECT_CALL(mock_kvs_, SyncToStorage()).WillOnce(Return(VoidOk()));
        // ReadFromDatabase — GetValue<String>
        EXPECT_CALL(mock_kvs_, FetchValueFromRamtable(_, _))
            .WillOnce(Return(FetchOk("Hello This is persistency app")));
        // UpdateSparePartNumber — SetValue + SyncToStorage
        EXPECT_CALL(mock_kvs_, SetValueAny(_, _)).WillOnce(Return(VoidOk()));
        EXPECT_CALL(mock_kvs_, SyncToStorage()).WillOnce(Return(VoidOk()));
    }
    // WriteToFile
    ExpectWriteToFileSuccess();

    Executable::PersistencyApp app(
        ara::core::StringView("persistency_manager/app"));
    app.Run();
}

// ---------------------------------------------------------------------------
// TC-04: Run() — WriteToDatabase fails → ReadFromDatabase is never called
// ---------------------------------------------------------------------------
TEST_F(PersistencyAppTest, RunWriteToDatabaseFailsAbortsSequence)
{
    // Make OpenKeyValueStorage fail for all calls
    EXPECT_CALL(perApi_, OpenKeyValueStorage(_))
        .WillRepeatedly(Return(ara::core::Result<ara::per::SharedHandle<ara::per::KeyValueStorage>>::FromError(
            ara::core::ErrorCode(ara::per::PerErrc::kStorageNotFound))));

    // ReadFromDatabase, UpdateSparePartNumber, WriteToFile must NOT be called
    EXPECT_CALL(mock_fs_, OpenFileReadWrite(_, _)).Times(0);

    Executable::PersistencyApp app(
        ara::core::StringView("persistency_manager/app"));
    app.Run();
}

// ---------------------------------------------------------------------------
// TC-05: Run() — WriteToDatabase succeeds but ReadFromDatabase
//         GetValue fails → ReadFromDatabase still returns true,
//         so UpdateSparePartNumber and WriteToFile are still reached
// ---------------------------------------------------------------------------
TEST_F(PersistencyAppTest, RunReadFromDatabaseFailsAbortsSequence)
{
    EXPECT_CALL(mock_kvs_, RemoveAllKeys()).WillOnce(Return(VoidOk()));
    {
        ::testing::InSequence seq;
        // WriteToDatabase: SetValue + SyncToStorage
        EXPECT_CALL(mock_kvs_, SetValueAny(_, _)).WillOnce(Return(VoidOk()));
        EXPECT_CALL(mock_kvs_, SyncToStorage()).WillOnce(Return(VoidOk()));
        // ReadFromDatabase: FetchValueFromRamtable fails
        // ReadFromDatabase logs "GetValue failure" but still returns true
        EXPECT_CALL(mock_kvs_, FetchValueFromRamtable(_, _))
            .WillOnce(Return(
                ara::core::Result<ara::core::Vector<uint8_t>>::FromError(
                    ara::per::MakeErrorCode(ara::per::PerErrc::kKeyNotFound, 0))));
        // UpdateSparePartNumber is still called (ReadFromDatabase returned true)
        EXPECT_CALL(mock_kvs_, SetValueAny(_, _)).WillOnce(Return(VoidOk()));
        EXPECT_CALL(mock_kvs_, SyncToStorage()).WillOnce(Return(VoidOk()));
    }
    ExpectWriteToFileSuccess();

    Executable::PersistencyApp app(
        ara::core::StringView("persistency_manager/app"));
    app.Run();
}

// ---------------------------------------------------------------------------
// TC-06: Run() — UpdateSparePartNumber fails → WriteToFile is never called
// ---------------------------------------------------------------------------
TEST_F(PersistencyAppTest, RunUpdateSparePartNumberFailsAbortsSequence)
{
    // WriteToDatabase succeeds
    EXPECT_CALL(mock_kvs_, RemoveAllKeys()).WillOnce(Return(VoidOk()));
    {
        ::testing::InSequence seq;
        EXPECT_CALL(mock_kvs_, SetValueAny(_, _)).WillOnce(Return(VoidOk()));
        EXPECT_CALL(mock_kvs_, SyncToStorage()).WillOnce(Return(VoidOk()));
        // ReadFromDatabase succeeds
        EXPECT_CALL(mock_kvs_, FetchValueFromRamtable(_, _))
            .WillOnce(Return(FetchOk("Hello This is persistency app")));
        // UpdateSparePartNumber: SetValue fails
        EXPECT_CALL(mock_kvs_, SetValueAny(_, _))
            .WillOnce(Return(VoidErr(ara::per::PerErrc::kPhysicalStorageFailure)));
    }
    // WriteToFile must NOT be called
    EXPECT_CALL(mock_fs_, OpenFileReadWrite(_, _)).Times(0);

    Executable::PersistencyApp app(
        ara::core::StringView("persistency_manager/app"));
    app.Run();
}

// ---------------------------------------------------------------------------
// TC-07: Run() executes the full pipeline on every invocation
//        (firstRun is a local variable — it resets to true each call)
// ---------------------------------------------------------------------------
TEST_F(PersistencyAppTest, RunSecondCallAlsoExecutesFullPipeline)
{
    // Both Run() calls must execute the full pipeline.
    // Two full happy-path cycles expected.
    EXPECT_CALL(mock_kvs_, RemoveAllKeys())
        .Times(2)
        .WillRepeatedly(Return(VoidOk()));
    {
        ::testing::InSequence seq;
        // ---- first Run() ----
        EXPECT_CALL(mock_kvs_, SetValueAny(_, _)).WillOnce(Return(VoidOk()));
        EXPECT_CALL(mock_kvs_, SyncToStorage()).WillOnce(Return(VoidOk()));
        EXPECT_CALL(mock_kvs_, FetchValueFromRamtable(_, _))
            .WillOnce(Return(FetchOk("Hello This is persistency app")));
        EXPECT_CALL(mock_kvs_, SetValueAny(_, _)).WillOnce(Return(VoidOk()));
        EXPECT_CALL(mock_kvs_, SyncToStorage()).WillOnce(Return(VoidOk()));
        // ---- second Run() ----
        EXPECT_CALL(mock_kvs_, SetValueAny(_, _)).WillOnce(Return(VoidOk()));
        EXPECT_CALL(mock_kvs_, SyncToStorage()).WillOnce(Return(VoidOk()));
        EXPECT_CALL(mock_kvs_, FetchValueFromRamtable(_, _))
            .WillOnce(Return(FetchOk("Hello This is persistency app")));
        EXPECT_CALL(mock_kvs_, SetValueAny(_, _)).WillOnce(Return(VoidOk()));
        EXPECT_CALL(mock_kvs_, SyncToStorage()).WillOnce(Return(VoidOk()));
    }

    // WriteToFile is called twice — set up two accessor mocks.
    // Each OpenFileReadWrite call consumes one WillOnce in sequence.
    auto* rw1 = new NiceMock<MockReadWriteAccessor>();
    auto* rw2 = new NiceMock<MockReadWriteAccessor>();
    {
        ::testing::InSequence seq;
        EXPECT_CALL(mock_fs_, OpenFileReadWrite(
                ::testing::An<ara::core::StringView>(),
                ::testing::An<ara::per::OpenMode>()))
            .WillOnce(::testing::Invoke(
                [rw1](ara::core::StringView, ara::per::OpenMode)
                    -> ara::core::Result<ara::per::UniqueHandle<ara::per::ReadWriteAccessor>>
                {
                    return ara::core::Result<ara::per::UniqueHandle<ara::per::ReadWriteAccessor>>(
                        MakeAccessorHandle(rw1));
                }));
        EXPECT_CALL(mock_fs_, OpenFileReadWrite(
                ::testing::An<ara::core::StringView>(),
                ::testing::An<ara::per::OpenMode>()))
            .WillOnce(::testing::Invoke(
                [rw2](ara::core::StringView, ara::per::OpenMode)
                    -> ara::core::Result<ara::per::UniqueHandle<ara::per::ReadWriteAccessor>>
                {
                    return ara::core::Result<ara::per::UniqueHandle<ara::per::ReadWriteAccessor>>(
                        MakeAccessorHandle(rw2));
                }));
    }
    EXPECT_CALL(*rw1, WriteText(_)).WillOnce(Return(VoidOk()));
    EXPECT_CALL(*rw1, SyncToFile()).WillOnce(Return(VoidOk()));
    EXPECT_CALL(*rw2, WriteText(_)).WillOnce(Return(VoidOk()));
    EXPECT_CALL(*rw2, SyncToFile()).WillOnce(Return(VoidOk()));

    Executable::PersistencyApp app(
        ara::core::StringView("persistency_manager/app"));
    app.Run();
    app.Run();
}
// ---------------------------------------------------------------------------
// TC-08: Run() — WriteToDatabase succeeds, but OpenKeyValueStorage fails
//        inside ReadFromDatabase → ReadFromDatabase returns false →
//        the else branch is reached and Run() returns early.
//
// Strategy: OpenKeyValueStorage succeeds on the first call (WriteToDatabase)
// and returns an error on the second call (ReadFromDatabase) by using
// WillOnce + WillOnce on the MockPerApi expectation.
// ---------------------------------------------------------------------------
TEST_F(PersistencyAppTest, RunReadFromDatabaseReturnsFalseAbortsSequence)
{
    // First call (WriteToDatabase) succeeds; second (ReadFromDatabase) fails.
    {
        ::testing::InSequence seq;
        EXPECT_CALL(perApi_, OpenKeyValueStorage(_))
            .WillOnce([this](const ara::core::InstanceSpecifier&) {
                auto sp = std::shared_ptr<ara::per::KeyValueStorage>(&mock_kvs_, [](ara::per::KeyValueStorage*){});
                return ara::core::Result<ara::per::SharedHandle<ara::per::KeyValueStorage>>(
                    ara::per::HandleFactory::MakeSharedHandle<ara::per::KeyValueStorage>(std::move(sp)));
            });
        EXPECT_CALL(perApi_, OpenKeyValueStorage(_))
            .WillOnce(Return(ara::core::Result<ara::per::SharedHandle<ara::per::KeyValueStorage>>::FromError(
                ara::core::ErrorCode(ara::per::PerErrc::kStorageNotFound))));
    }

    EXPECT_CALL(mock_kvs_, RemoveAllKeys()).WillOnce(Return(VoidOk()));
    EXPECT_CALL(mock_kvs_, SetValueAny(_, _)).WillOnce(Return(VoidOk()));
    EXPECT_CALL(mock_kvs_, SyncToStorage()).WillOnce(Return(VoidOk()));

    // UpdateSparePartNumber and WriteToFile must NOT be called
    EXPECT_CALL(mock_fs_, OpenFileReadWrite(_, _)).Times(0);

    Executable::PersistencyApp app(
        ara::core::StringView("persistency_manager/app"));
    app.Run();
}
// ===========================================================================
// Tests for main_ut()
//
// main_ut() is the UNIT_TEST-mode entry point of persistency.cpp.  It wires
// together the AUTOSAR middleware lifecycle with PersistencyApp:
//
//   1. ara::core::Initialize()
//   2. Register SIGINT / SIGTERM signal handlers
//   3. Construct Executable::PersistencyApp and call Init()
//   4. ara::exec::ExecutionClient::ReportExecutionState(kRunning)
//   5. Main loop: Run() → sleep_for(200s)   [exits when stopMain is true]
//   6. ara::core::Deinitialize()
//
// The three stubs in persistency_stubs.cpp are made controllable so we can
// drive the early-return paths (steps 1 and 4) without entering the 200-second
// main loop.  The loop-dependent paths (steps 5–6) require signal delivery to
// set Executable::stopMain and are therefore not covered here; they are
// exercised at the integration level.
// ===========================================================================

// ─────────────────────────────────────────────────────────────────────────────
// Controllable-stub globals defined in persistency_stubs.cpp
// ─────────────────────────────────────────────────────────────────────────────
extern bool g_core_init_should_fail;
extern bool g_exec_report_should_fail;
extern bool g_deinit_should_fail;
extern int  g_deinit_call_count;
extern bool g_raise_sigterm_on_sleep;
extern int  g_sleep_call_count;
extern bool g_signal_sigint_should_fail;
extern bool g_signal_sigterm_should_fail;

// Forward declaration — main_ut is defined in persistency.cpp (UNIT_TEST build)
extern int main_ut(int argc, char* argv[]);

// ─────────────────────────────────────────────────────────────────────────────
// Test fixture for main_ut
// ─────────────────────────────────────────────────────────────────────────────
class MainUtTest : public ::testing::Test
{
protected:
    std::unique_ptr<ScopedPerApiMockBinding> perApiBinding_;
    NiceMock<MockPerApi>          perApi_;
    NiceMock<MockKeyValueStorage> mock_kvs_;
    NiceMock<MockFileStorage>     mock_fs_;

    void SetUp() override
    {
        perApiBinding_ = std::make_unique<ScopedPerApiMockBinding>(perApi_);

        ON_CALL(perApi_, OpenKeyValueStorage(_))
            .WillByDefault([this](const ara::core::InstanceSpecifier&) {
                auto sp = std::shared_ptr<ara::per::KeyValueStorage>(&mock_kvs_, [](ara::per::KeyValueStorage*){});
                return ara::core::Result<ara::per::SharedHandle<ara::per::KeyValueStorage>>(
                    ara::per::HandleFactory::MakeSharedHandle<ara::per::KeyValueStorage>(std::move(sp)));
            });

        ON_CALL(perApi_, OpenFileStorage(_))
            .WillByDefault([this](const ara::core::InstanceSpecifier&) {
                auto sp = std::shared_ptr<ara::per::FileStorage>(&mock_fs_, [](ara::per::FileStorage*){});
                return ara::core::Result<ara::per::SharedHandle<ara::per::FileStorage>>(
                    ara::per::HandleFactory::MakeSharedHandle<ara::per::FileStorage>(std::move(sp)));
            });

        ON_CALL(mock_kvs_, IsWritable()).WillByDefault(Return(true));
        // When Run() executes inside the loop, WriteToFile must not crash.
        // Return a storage-not-found error so WriteToFile takes its silent
        // else-branch; Run() does not abort on file-access errors.
        ON_CALL(mock_fs_, OpenFileReadWrite(_, _))
            .WillByDefault(::testing::Invoke(
                [](ara::core::StringView, ara::per::OpenMode)
                    -> ara::core::Result<ara::per::UniqueHandle<ara::per::ReadWriteAccessor>>
                {
                    return ara::core::Result<ara::per::UniqueHandle<ara::per::ReadWriteAccessor>>::FromError(
                        ara::per::MakeErrorCode(ara::per::PerErrc::kStorageNotFound, 0));
                }));
        g_core_init_should_fail      = false;
        g_exec_report_should_fail    = false;
        g_deinit_should_fail         = false;
        g_deinit_call_count          = 0;
        g_raise_sigterm_on_sleep     = false;
        g_sleep_call_count           = 0;
        g_signal_sigint_should_fail  = false;
        g_signal_sigterm_should_fail = false;
    }

    void TearDown() override
    {
        perApiBinding_.reset();
        g_core_init_should_fail      = false;
        g_exec_report_should_fail    = false;
        g_deinit_should_fail         = false;
        g_deinit_call_count          = 0;
        g_raise_sigterm_on_sleep     = false;
        g_sleep_call_count           = 0;
        g_signal_sigint_should_fail  = false;
        g_signal_sigterm_should_fail = false;
    }
};

// ---------------------------------------------------------------------------
// TC-1: ara::core::Initialize() fails → main_ut returns EXIT_FAILURE
//        immediately without constructing PersistencyApp or entering the loop.
// ---------------------------------------------------------------------------
TEST_F(MainUtTest, Initialize_Fails_ReturnsExitFailure)
{
    g_core_init_should_fail = true;

    // No KVS / FS operations should occur — the application never starts
    EXPECT_CALL(mock_kvs_, RemoveAllKeys()).Times(0);
    EXPECT_CALL(mock_fs_,  OpenFileReadWrite(_, _)).Times(0);

    const int result = main_ut(0, nullptr);

    EXPECT_EQ(result, EXIT_FAILURE);
}

// ---------------------------------------------------------------------------
// TC-2: When Initialize() fails, ara::core::Deinitialize() must NOT be called.
//        (The code returns before reaching any Deinitialize call site.)
// ---------------------------------------------------------------------------
TEST_F(MainUtTest, Initialize_Fails_DeinitializeIsNotCalled)
{
    g_core_init_should_fail = true;

    main_ut(0, nullptr);

    EXPECT_EQ(g_deinit_call_count, 0);
}

// ---------------------------------------------------------------------------
// TC-3: argc and argv are both ignored (std::ignore) — passing non-zero argc
//        and a non-null argv must not alter the return code.
// ---------------------------------------------------------------------------
TEST_F(MainUtTest, ArgcArgv_AreIgnored_OutcomeIsUnchanged)
{
    g_core_init_should_fail = true;  // keep the test fast (no loop)

    char  arg0[] = "app";
    char  arg1[] = "--extra";
    char* fake_argv[] = {arg0, arg1, nullptr};

    const int result = main_ut(2, fake_argv);

    EXPECT_EQ(result, EXIT_FAILURE);
}

// ---------------------------------------------------------------------------
// TC-4: ExecutionClient::ReportExecutionState() fails →
//        main_ut must call ara::core::Deinitialize() and return EXIT_FAILURE.
// ---------------------------------------------------------------------------
TEST_F(MainUtTest, ReportExecutionState_Fails_ReturnsExitFailure)
{
    g_exec_report_should_fail = true;

    // Run() is never reached — no KVS / FS calls expected
    EXPECT_CALL(mock_kvs_, RemoveAllKeys()).Times(0);
    EXPECT_CALL(mock_fs_,  OpenFileReadWrite(_, _)).Times(0);

    const int result = main_ut(0, nullptr);

    EXPECT_EQ(result, EXIT_FAILURE);
}

// ---------------------------------------------------------------------------
// TC-5: When ReportExecutionState() fails, Deinitialize() is called exactly
//        once (neither skipped nor called twice).
// ---------------------------------------------------------------------------
TEST_F(MainUtTest, ReportExecutionState_Fails_DeinitializeCalledExactlyOnce)
{
    g_exec_report_should_fail = true;

    main_ut(0, nullptr);

    EXPECT_EQ(g_deinit_call_count, 1);
}

// ---------------------------------------------------------------------------
// TC-6: Happy path — loop body executes once, Deinitialize succeeds.
//        Covers C0 (while-body, shutdown print, Deinitialize call,
//        HasValue success branch, return EXIT_SUCCESS) and
//        C1 (while condition = true AND while condition = false).
//
// Mechanism: nanosleep stub (persistency_stubs.cpp) calls raise(SIGTERM)
// when g_raise_sigterm_on_sleep is true.  main_ut registers
// Executable::signalHandler for SIGTERM before entering the loop, so raise()
// is synchronous and sets stopMain = true before nanosleep returns.  On the
// next while-condition evaluation the loop exits and the cleanup path runs.
// ---------------------------------------------------------------------------
TEST_F(MainUtTest, MainLoop_RunsOnce_DeinitSucceeds_ReturnsSuccess)
{
    g_raise_sigterm_on_sleep = true;  // SIGTERM in sleep → stopMain=true → loop exits

    const int result = main_ut(0, nullptr);

    EXPECT_EQ(result, EXIT_SUCCESS);
    EXPECT_EQ(g_sleep_call_count, 1);   // sleep_for(200s) reached exactly once
    EXPECT_EQ(g_deinit_call_count, 1);  // cleanup Deinitialize called once
}

// ---------------------------------------------------------------------------
// TC-7: Deinitialize() fails after the loop exits → EXIT_FAILURE.
//        Covers C1 false-branch of `if (deinit_ret.HasValue() == false)` and
//        the final return EXIT_FAILURE in the cleanup section.
//
// Note on stopMain state: GTest runs tests in definition order within a
// fixture, so TC-6 executes before TC-7.  After TC-6, stopMain is already
// true, meaning the while loop is skipped in TC-7 and sleep is not called.
// This is intentional: the while-body coverage is provided by TC-6; TC-7
// focuses exclusively on the Deinitialize-failure branch.
// When TC-7 is run in isolation (--gtest_filter) stopMain is false;
// g_raise_sigterm_on_sleep=true ensures the loop still exits via SIGTERM.
// ---------------------------------------------------------------------------
TEST_F(MainUtTest, MainLoop_DeinitFails_ReturnsFailure)
{
    g_raise_sigterm_on_sleep = true;  // ensures loop exits when run in isolation
    g_deinit_should_fail     = true;

    const int result = main_ut(0, nullptr);

    EXPECT_EQ(result, EXIT_FAILURE);
    EXPECT_EQ(g_deinit_call_count, 1);  // cleanup Deinitialize called exactly once
}

// ---------------------------------------------------------------------------
// TC-8: signal(SIGINT, ...) returns SIG_ERR → main_ut returns EXIT_FAILURE
//        immediately.  Deinitialize() must NOT be called because the code
//        exits before ever reaching a Deinitialize call site.
// ---------------------------------------------------------------------------
TEST_F(MainUtTest, SigInt_RegistrationFails_ReturnsExitFailure)
{
    g_signal_sigint_should_fail = true;

    const int result = main_ut(0, nullptr);

    EXPECT_EQ(result, EXIT_FAILURE);
    EXPECT_EQ(g_deinit_call_count, 0);  // no Deinitialize on signal-registration failure
}

// ---------------------------------------------------------------------------
// TC-9: signal(SIGTERM, ...) returns SIG_ERR → main_ut returns EXIT_FAILURE.
//        SIGINT was registered successfully; SIGTERM is the one that fails.
//        Deinitialize() must still NOT be called.
// ---------------------------------------------------------------------------
TEST_F(MainUtTest, SigTerm_RegistrationFails_ReturnsExitFailure)
{
    g_signal_sigterm_should_fail = true;

    const int result = main_ut(0, nullptr);

    EXPECT_EQ(result, EXIT_FAILURE);
    EXPECT_EQ(g_deinit_call_count, 0);  // no Deinitialize on signal-registration failure
}
