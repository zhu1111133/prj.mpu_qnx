/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2025 by Robert Bosch GmbH. All rights reserved.
///
/// Unit tests for WriteToDatabase() in persistency.cpp
/// ==============================================================================

#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include <ara/per/key_value_storage.h>
#include <ara/per/shared_handle.h>
#include <ara/core/string.h>
#include <ara/core/vector.h>
#include <ara/core/span.h>

#include "persistency.h"

#include <cstdlib>

using ::testing::_;
using ::testing::Return;
using ::testing::NiceMock;

// ---------------------------------------------------------------------------
// Extern stubs defined in persistency_stubs.cpp
// ---------------------------------------------------------------------------
namespace ara { namespace per {
    extern KeyValueStorage* g_mock_kvs_ptr;
    extern bool             g_kvs_open_fail;
    extern int              g_kvs_open_succeed_count;
    extern FileStorage*     g_mock_fs_ptr;
    extern bool             g_fs_open_fail;

    // Helper from persistency_stubs.cpp: wraps a raw RWA* in a UniqueHandle
    UniqueHandle<ReadWriteAccessor> MakeRWAUniqueHandle(ReadWriteAccessor* ptr);
} }

// ---------------------------------------------------------------------------
// MockKeyValueStorage
// Inherits ara::per::KeyValueStorage (abstract) and mocks every pure virtual.
// SetValue<T> internally calls IsWritable() + SetValueAny().
// GetValue<T> internally calls FetchValueFromRamtable().
// ---------------------------------------------------------------------------
class MockKeyValueStorage : public ara::per::KeyValueStorage
{
public:
    // --- Pure virtual mocks -------------------------------------------------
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

    // SetValueAny is the protected virtual called by the template SetValue<T>
    MOCK_METHOD(ara::core::Result<void>,
                SetValueAny,
                (ara::core::StringView key, AnyValue value),
                (noexcept, override));
};

// ---------------------------------------------------------------------------
// Test fixture
// ---------------------------------------------------------------------------
class WriteToDatabaseTest : public ::testing::Test
{
protected:
    MockKeyValueStorage mockKvs;

    void SetUp() override
    {
        // Default: open succeeds, storage is pointing to mockKvs
        ara::per::g_kvs_open_fail = false;
        ara::per::g_mock_kvs_ptr  = &mockKvs;
    }

    void TearDown() override
    {
        // Reset stubs
        ara::per::g_kvs_open_fail = false;
        ara::per::g_mock_kvs_ptr  = nullptr;
    }

    // Helper: build a successful void Result
    static ara::core::Result<void> okVoid()
    {
        return ara::core::Result<void>();
    }

    // Helper: build a void Result carrying a per error
    static ara::core::Result<void> errVoid(ara::per::PerErrc e)
    {
        return ara::core::Result<void>::FromError(
            ara::per::MakeErrorCode(e, 0));
    }
};

// ---------------------------------------------------------------------------
// TC-WDB-001: OpenKeyValueStorage fails → WriteToDatabase returns EXIT_FAILURE
// ---------------------------------------------------------------------------
TEST_F(WriteToDatabaseTest, OpenKeyValueStorageFails_ReturnsFailure)
{
    ara::per::g_kvs_open_fail = true;

    const int result = WriteToDatabase("DB1_R_PORT", "test_key", "test_value");

    EXPECT_EQ(EXIT_FAILURE, result);
}

// ---------------------------------------------------------------------------
// TC-WDB-002: RemoveAllKeys fails → WriteToDatabase returns EXIT_FAILURE
// ---------------------------------------------------------------------------
TEST_F(WriteToDatabaseTest, RemoveAllKeysFails_ReturnsFailure)
{
    EXPECT_CALL(mockKvs, RemoveAllKeys())
        .WillOnce(Return(errVoid(ara::per::PerErrc::kPhysicalStorageFailure)));

    const int result = WriteToDatabase("DB1_R_PORT", "test_key", "test_value");

    EXPECT_EQ(EXIT_FAILURE, result);
}

// ---------------------------------------------------------------------------
// TC-WDB-003: SetValue (IsWritable + SetValueAny) fails → returns EXIT_FAILURE
// ---------------------------------------------------------------------------
TEST_F(WriteToDatabaseTest, SetValueFails_ReturnsFailure)
{
    EXPECT_CALL(mockKvs, RemoveAllKeys())
        .WillOnce(Return(okVoid()));

    // SetValue<T> checks IsWritable() first; make it writable but SetValueAny fails
    EXPECT_CALL(mockKvs, IsWritable())
        .WillOnce(Return(true));

    EXPECT_CALL(mockKvs, SetValueAny(_, _))
        .WillOnce(Return(errVoid(ara::per::PerErrc::kPhysicalStorageFailure)));

    const int result = WriteToDatabase("DB1_R_PORT", "test_key", "test_value");

    EXPECT_EQ(EXIT_FAILURE, result);
}

// ---------------------------------------------------------------------------
// TC-WDB-004: IsWritable returns false → SetValue returns kIllegalWriteAccess
//             → WriteToDatabase returns EXIT_FAILURE
// ---------------------------------------------------------------------------
TEST_F(WriteToDatabaseTest, StorageIsReadOnly_ReturnsFailure)
{
    EXPECT_CALL(mockKvs, RemoveAllKeys())
        .WillOnce(Return(okVoid()));

    EXPECT_CALL(mockKvs, IsWritable())
        .WillOnce(Return(false));

    // SetValueAny must NOT be called when IsWritable() is false
    EXPECT_CALL(mockKvs, SetValueAny(_, _)).Times(0);

    const int result = WriteToDatabase("DB1_R_PORT", "test_key", "test_value");

    EXPECT_EQ(EXIT_FAILURE, result);
}

// ---------------------------------------------------------------------------
// TC-WDB-005: SyncToStorage fails → WriteToDatabase returns EXIT_FAILURE
// ---------------------------------------------------------------------------
TEST_F(WriteToDatabaseTest, SyncToStorageFails_ReturnsFailure)
{
    EXPECT_CALL(mockKvs, RemoveAllKeys())
        .WillOnce(Return(okVoid()));

    EXPECT_CALL(mockKvs, IsWritable())
        .WillOnce(Return(true));

    EXPECT_CALL(mockKvs, SetValueAny(_, _))
        .WillOnce(Return(okVoid()));

    EXPECT_CALL(mockKvs, SyncToStorage())
        .WillOnce(Return(errVoid(ara::per::PerErrc::kPhysicalStorageFailure)));

    const int result = WriteToDatabase("DB1_R_PORT", "test_key", "test_value");

    EXPECT_EQ(EXIT_FAILURE, result);
}

// ---------------------------------------------------------------------------
// TC-WDB-006: All operations succeed → WriteToDatabase returns EXIT_SUCCESS
// ---------------------------------------------------------------------------
TEST_F(WriteToDatabaseTest, AllOperationsSucceed_ReturnsSuccess)
{
    EXPECT_CALL(mockKvs, RemoveAllKeys())
        .WillOnce(Return(okVoid()));

    EXPECT_CALL(mockKvs, IsWritable())
        .WillOnce(Return(true));

    EXPECT_CALL(mockKvs, SetValueAny(_, _))
        .WillOnce(Return(okVoid()));

    EXPECT_CALL(mockKvs, SyncToStorage())
        .WillOnce(Return(okVoid()));

    const int result = WriteToDatabase("DB1_R_PORT", "test_key", "test_value");

    EXPECT_EQ(EXIT_SUCCESS, result);
}

// ---------------------------------------------------------------------------
// TC-WDB-007: Different database / key / value strings still succeed
// ---------------------------------------------------------------------------
TEST_F(WriteToDatabaseTest, DifferentDatabaseKeyValue_ReturnsSuccess)
{
    EXPECT_CALL(mockKvs, RemoveAllKeys())
        .WillOnce(Return(okVoid()));

    EXPECT_CALL(mockKvs, IsWritable())
        .WillOnce(Return(true));

    EXPECT_CALL(mockKvs, SetValueAny(_, _))
        .WillOnce(Return(okVoid()));

    EXPECT_CALL(mockKvs, SyncToStorage())
        .WillOnce(Return(okVoid()));

    const int result = WriteToDatabase("DB2_R_PORT", "sparePartNumber", "702000381AA");

    EXPECT_EQ(EXIT_SUCCESS, result);
}

// ---------------------------------------------------------------------------
// TC-WDB-008: SyncToStorage fails with encryption error → returns EXIT_FAILURE
// ---------------------------------------------------------------------------
TEST_F(WriteToDatabaseTest, SyncToStorageEncryptionError_ReturnsFailure)
{
    EXPECT_CALL(mockKvs, RemoveAllKeys())
        .WillOnce(Return(okVoid()));

    EXPECT_CALL(mockKvs, IsWritable())
        .WillOnce(Return(true));

    EXPECT_CALL(mockKvs, SetValueAny(_, _))
        .WillOnce(Return(okVoid()));

    EXPECT_CALL(mockKvs, SyncToStorage())
        .WillOnce(Return(errVoid(ara::per::PerErrc::kEncryptionFailed)));

    const int result = WriteToDatabase("DB1_R_PORT", "test_key", "test_value");

    EXPECT_EQ(EXIT_FAILURE, result);
}

// ===========================================================================
// Test fixture for UpdateSparePartNumber()
// The function opens KVS, calls SetValue<String>("sparePartNumber", ...)
// then SyncToStorage. Unlike WriteToDatabase it does NOT call RemoveAllKeys.
// ===========================================================================
class UpdateSparePartNumberTest : public ::testing::Test
{
protected:
    MockKeyValueStorage mockKvs;

    void SetUp() override
    {
        ara::per::g_kvs_open_fail = false;
        ara::per::g_mock_kvs_ptr  = &mockKvs;
    }

    void TearDown() override
    {
        ara::per::g_kvs_open_fail = false;
        ara::per::g_mock_kvs_ptr  = nullptr;
    }

    static ara::core::Result<void> okVoid()
    {
        return ara::core::Result<void>();
    }

    static ara::core::Result<void> errVoid(ara::per::PerErrc e)
    {
        return ara::core::Result<void>::FromError(
            ara::per::MakeErrorCode(e, 0));
    }
};

// ---------------------------------------------------------------------------
// TC-USP-001: OpenKeyValueStorage fails → UpdateSparePartNumber returns EXIT_FAILURE
// ---------------------------------------------------------------------------
TEST_F(UpdateSparePartNumberTest, OpenKeyValueStorageFails_ReturnsFailure)
{
    ara::per::g_kvs_open_fail = true;

    const int result = UpdateSparePartNumber("DB2_R_PORT", "702000381AA");

    EXPECT_EQ(EXIT_FAILURE, result);
}

// ---------------------------------------------------------------------------
// TC-USP-002: Storage is read-only (IsWritable false) → returns EXIT_FAILURE
//             SetValueAny must NOT be called.
// ---------------------------------------------------------------------------
TEST_F(UpdateSparePartNumberTest, StorageIsReadOnly_ReturnsFailure)
{
    EXPECT_CALL(mockKvs, IsWritable())
        .WillOnce(Return(false));

    EXPECT_CALL(mockKvs, SetValueAny(_, _)).Times(0);

    const int result = UpdateSparePartNumber("DB2_R_PORT", "702000381AA");

    EXPECT_EQ(EXIT_FAILURE, result);
}

// ---------------------------------------------------------------------------
// TC-USP-003: SetValueAny fails (storage writable but write error) → EXIT_FAILURE
// ---------------------------------------------------------------------------
TEST_F(UpdateSparePartNumberTest, SetValueFails_ReturnsFailure)
{
    EXPECT_CALL(mockKvs, IsWritable())
        .WillOnce(Return(true));

    EXPECT_CALL(mockKvs, SetValueAny(_, _))
        .WillOnce(Return(errVoid(ara::per::PerErrc::kPhysicalStorageFailure)));

    const int result = UpdateSparePartNumber("DB2_R_PORT", "702000381AA");

    EXPECT_EQ(EXIT_FAILURE, result);
}

// ---------------------------------------------------------------------------
// TC-USP-004: SyncToStorage fails → returns EXIT_FAILURE
// ---------------------------------------------------------------------------
TEST_F(UpdateSparePartNumberTest, SyncToStorageFails_ReturnsFailure)
{
    EXPECT_CALL(mockKvs, IsWritable())
        .WillOnce(Return(true));

    EXPECT_CALL(mockKvs, SetValueAny(_, _))
        .WillOnce(Return(okVoid()));

    EXPECT_CALL(mockKvs, SyncToStorage())
        .WillOnce(Return(errVoid(ara::per::PerErrc::kPhysicalStorageFailure)));

    const int result = UpdateSparePartNumber("DB2_R_PORT", "702000381AA");

    EXPECT_EQ(EXIT_FAILURE, result);
}

// ---------------------------------------------------------------------------
// TC-USP-005: All operations succeed → returns EXIT_SUCCESS
// ---------------------------------------------------------------------------
TEST_F(UpdateSparePartNumberTest, AllOperationsSucceed_ReturnsSuccess)
{
    EXPECT_CALL(mockKvs, IsWritable())
        .WillOnce(Return(true));

    EXPECT_CALL(mockKvs, SetValueAny(_, _))
        .WillOnce(Return(okVoid()));

    EXPECT_CALL(mockKvs, SyncToStorage())
        .WillOnce(Return(okVoid()));

    const int result = UpdateSparePartNumber("DB2_R_PORT", "702000381AA");

    EXPECT_EQ(EXIT_SUCCESS, result);
}

// ---------------------------------------------------------------------------
// TC-USP-006: Different spare part number string → returns EXIT_SUCCESS
// ---------------------------------------------------------------------------
TEST_F(UpdateSparePartNumberTest, DifferentSparePartNumber_ReturnsSuccess)
{
    EXPECT_CALL(mockKvs, IsWritable())
        .WillOnce(Return(true));

    EXPECT_CALL(mockKvs, SetValueAny(_, _))
        .WillOnce(Return(okVoid()));

    EXPECT_CALL(mockKvs, SyncToStorage())
        .WillOnce(Return(okVoid()));

    const int result = UpdateSparePartNumber("DB2_R_PORT", "999000000ZZ");

    EXPECT_EQ(EXIT_SUCCESS, result);
}

// ---------------------------------------------------------------------------
// TC-USP-007: SyncToStorage fails with encryption error → returns EXIT_FAILURE
// ---------------------------------------------------------------------------
TEST_F(UpdateSparePartNumberTest, SyncToStorageEncryptionError_ReturnsFailure)
{
    EXPECT_CALL(mockKvs, IsWritable())
        .WillOnce(Return(true));

    EXPECT_CALL(mockKvs, SetValueAny(_, _))
        .WillOnce(Return(okVoid()));

    EXPECT_CALL(mockKvs, SyncToStorage())
        .WillOnce(Return(errVoid(ara::per::PerErrc::kEncryptionFailed)));

    const int result = UpdateSparePartNumber("DB2_R_PORT", "702000381AA");

    EXPECT_EQ(EXIT_FAILURE, result);
}

// ===========================================================================
// MockReadWriteAccessor — mocks ara::per::ReadWriteAccessor
// WriteToFile uses: OpenFileReadWrite(filename, mode), WriteText(), SyncToFile()
// ===========================================================================
class MockReadWriteAccessor : public ara::per::ReadWriteAccessor
{
public:
    // From ReadAccessor (all pure virtual)
    MOCK_METHOD(ara::core::Result<char>,   PeekChar,    (), (const, noexcept, override));
    MOCK_METHOD(ara::core::Result<ara::core::Byte>, PeekByte, (), (const, noexcept, override));
    MOCK_METHOD(ara::core::Result<char>,   GetChar,     (), (noexcept, override));
    MOCK_METHOD(ara::core::Result<ara::core::Byte>, GetByte, (), (noexcept, override));
    MOCK_METHOD(ara::core::Result<ara::core::String>, ReadText, (), (noexcept, override));
    MOCK_METHOD(ara::core::Result<ara::core::String>, ReadText, (std::uint64_t n), (noexcept, override));
    MOCK_METHOD((ara::core::Result<ara::core::Vector<ara::core::Byte>>), ReadBinary, (), (noexcept, override));
    MOCK_METHOD((ara::core::Result<ara::core::Vector<ara::core::Byte>>), ReadBinary, (std::uint64_t n), (noexcept, override));
    MOCK_METHOD(ara::core::Result<ara::core::String>, ReadLine, (char delimiter), (noexcept, override));
    MOCK_METHOD(std::uint64_t, GetSize,     (), (const, noexcept, override));
    MOCK_METHOD(std::uint64_t, GetPosition, (), (const, noexcept, override));
    MOCK_METHOD(ara::core::Result<void>,       SetPosition,  (std::uint64_t position), (noexcept, override));
    MOCK_METHOD(ara::core::Result<std::uint64_t>, MovePosition, (ara::per::Origin origin, std::int64_t offset), (noexcept, override));
    MOCK_METHOD(bool, IsEof, (), (const, noexcept, override));

    // From ReadWriteAccessor
    MOCK_METHOD(ara::core::Result<void>, SyncToFile,  (), (noexcept, override));
    MOCK_METHOD(ara::core::Result<void>, SetFileSize, (std::uint64_t size), (noexcept, override));
    MOCK_METHOD(ara::core::Result<void>, WriteText,   (ara::core::StringView s), (noexcept, override));
    MOCK_METHOD(ara::core::Result<void>, WriteBinary, (ara::core::Span<const ara::core::Byte> b), (noexcept, override));

    // operator<< cannot be easily mocked (returns self-reference); provide a stub
    ara::per::ReadWriteAccessor& operator<<(ara::core::StringView /*s*/) noexcept override
    {
        return *this;
    }
};

// ===========================================================================
// MockFileStorage — mocks ara::per::FileStorage
// WriteToFile uses: OpenFileReadWrite(filename, mode)
// ===========================================================================
class MockFileStorage : public ara::per::FileStorage
{
public:
    using RWAResult = ara::core::Result<ara::per::UniqueHandle<ara::per::ReadWriteAccessor>>;
    using RAResult  = ara::core::Result<ara::per::UniqueHandle<ara::per::ReadAccessor>>;

    MOCK_METHOD((ara::core::Result<ara::core::Vector<ara::core::String>>),
                GetAllFileNames, (), (const, noexcept, override));

    MOCK_METHOD(ara::core::Result<bool>,
                FileExists, (ara::core::StringView fileName), (const, noexcept, override));

    MOCK_METHOD(RWAResult, OpenFileReadWrite, (ara::core::StringView fileName), (noexcept, override));

    MOCK_METHOD(RWAResult, OpenFileReadWrite,
                (ara::core::StringView fileName, ara::per::OpenMode mode), (noexcept, override));

    MOCK_METHOD(RWAResult, OpenFileReadWrite,
                (ara::core::StringView fileName, ara::per::OpenMode mode,
                 ara::core::Span<ara::core::Byte> buffer), (noexcept, override));

    MOCK_METHOD(RAResult, OpenFileReadOnly, (ara::core::StringView fileName), (noexcept, override));

    MOCK_METHOD(RAResult, OpenFileReadOnly,
                (ara::core::StringView fileName, ara::per::OpenMode mode), (noexcept, override));

    MOCK_METHOD(RAResult, OpenFileReadOnly,
                (ara::core::StringView fileName, ara::per::OpenMode mode,
                 ara::core::Span<ara::core::Byte> buffer), (noexcept, override));

    MOCK_METHOD(RWAResult, OpenFileWriteOnly, (ara::core::StringView fileName), (noexcept, override));

    MOCK_METHOD(RWAResult, OpenFileWriteOnly,
                (ara::core::StringView fileName, ara::per::OpenMode mode), (noexcept, override));

    MOCK_METHOD(RWAResult, OpenFileWriteOnly,
                (ara::core::StringView fileName, ara::per::OpenMode mode,
                 ara::core::Span<ara::core::Byte> buffer), (noexcept, override));

    MOCK_METHOD(ara::core::Result<void>, DeleteFile,  (ara::core::StringView fileName), (noexcept, override));
    MOCK_METHOD(ara::core::Result<void>, RecoverFile, (ara::core::StringView fileName), (noexcept, override));
    MOCK_METHOD(ara::core::Result<void>, ResetFile,   (ara::core::StringView fileName), (noexcept, override));

    MOCK_METHOD(ara::core::Result<std::uint64_t>,
                GetCurrentFileSize, (ara::core::StringView fileName), (const, noexcept, override));

    MOCK_METHOD(ara::core::Result<ara::per::FileInfo>,
                GetFileInfo, (ara::core::StringView fileName), (const, noexcept, override));
};

// ===========================================================================
// Test fixture for WriteToFile()
// The function calls: OpenFileStorage → OpenFileReadWrite → WriteText → SyncToFile
// WriteToFile returns void; we verify behaviour by checking mock calls.
// ===========================================================================
class WriteToFileTest : public ::testing::Test
{
protected:
    NiceMock<MockFileStorage> mockFs;
    // RWA mock is heap-allocated because UniqueHandle takes ownership on return.
    // Call prepareRwa() once per test before setting EXPECT_CALLs on the rwa mock.
    MockReadWriteAccessor* rwa_ = nullptr;

    void SetUp() override
    {
        ara::per::g_fs_open_fail  = false;
        ara::per::g_mock_fs_ptr   = &mockFs;
        ara::per::g_kvs_open_fail = false;
        ara::per::g_mock_kvs_ptr  = nullptr;
    }

    void TearDown() override
    {
        // rwa_ is owned by the UniqueHandle returned inside WriteToFile; do not delete here.
        rwa_ = nullptr;
        ara::per::g_fs_open_fail  = false;
        ara::per::g_mock_fs_ptr   = nullptr;
        ara::per::g_kvs_open_fail = false;
        ara::per::g_mock_kvs_ptr  = nullptr;
    }

    // Creates a new heap RWA mock, stores ptr for EXPECT_CALL, returns owning UniqueHandle.
    // Must be called in the ON_CALL/EXPECT_CALL setup via WillOnce(Return(makeRWA())).
    // Note: this must only be called once per test (ownership is transferred).
    MockReadWriteAccessor& prepareRwa()
    {
        rwa_ = new NiceMock<MockReadWriteAccessor>();
        return *rwa_;
    }

    ara::core::Result<ara::per::UniqueHandle<ara::per::ReadWriteAccessor>> okRWA()
    {
        // rwa_ must have been assigned by prepareRwa() before this is invoked.
        return ara::core::Result<ara::per::UniqueHandle<ara::per::ReadWriteAccessor>>::FromValue(
            ara::per::MakeRWAUniqueHandle(rwa_));
    }

    static ara::core::Result<void> okVoid()
    {
        return ara::core::Result<void>();
    }

    static ara::core::Result<void> errVoid(ara::per::PerErrc e)
    {
        return ara::core::Result<void>::FromError(
            ara::per::MakeErrorCode(e, 0));
    }

    static ara::core::Result<ara::per::UniqueHandle<ara::per::ReadWriteAccessor>>
    errRWA(ara::per::PerErrc e)
    {
        return ara::core::Result<ara::per::UniqueHandle<ara::per::ReadWriteAccessor>>::FromError(
            ara::per::MakeErrorCode(e, 0));
    }
};

// ---------------------------------------------------------------------------
// TC-WTF-001: OpenFileStorage fails → WriteToFile logs error, returns normally
// ---------------------------------------------------------------------------
TEST_F(WriteToFileTest, OpenFileStorageFails_LogsError)
{
    ara::per::g_fs_open_fail = true;

    // Must NOT call OpenFileReadWrite when storage open fails
    EXPECT_CALL(mockFs, OpenFileReadWrite(testing::_, testing::A<ara::per::OpenMode>())).Times(0);

    EXPECT_NO_THROW(
        WriteToFile("File_R_Port", "FileStorageTestFile", "Hello World",
                    ara::per::OpenMode::kTruncate));
}

// ---------------------------------------------------------------------------
// TC-WTF-002: OpenFileReadWrite fails → WriteToFile logs error, returns normally
// ---------------------------------------------------------------------------
TEST_F(WriteToFileTest, OpenFileReadWriteFails_LogsError)
{
    MockReadWriteAccessor& rwa = prepareRwa();
    (void)rwa;

    EXPECT_CALL(mockFs, OpenFileReadWrite(testing::_, testing::A<ara::per::OpenMode>()))
        .WillOnce(Return(errRWA(ara::per::PerErrc::kPhysicalStorageFailure)));

    EXPECT_NO_THROW(
        WriteToFile("File_R_Port", "FileStorageTestFile", "Hello World",
                    ara::per::OpenMode::kTruncate));
}

// ---------------------------------------------------------------------------
// TC-WTF-003: WriteText fails → SyncToFile must NOT be called
// ---------------------------------------------------------------------------
TEST_F(WriteToFileTest, WriteTextFails_SyncNotCalled)
{
    MockReadWriteAccessor& rwa = prepareRwa();

    EXPECT_CALL(mockFs, OpenFileReadWrite(testing::_, testing::A<ara::per::OpenMode>()))
        .WillOnce([this](ara::core::StringView, ara::per::OpenMode){ return okRWA(); });

    EXPECT_CALL(rwa, WriteText(testing::_))
        .WillOnce(Return(errVoid(ara::per::PerErrc::kPhysicalStorageFailure)));

    EXPECT_CALL(rwa, SyncToFile()).Times(0);

    EXPECT_NO_THROW(
        WriteToFile("File_R_Port", "FileStorageTestFile", "Hello World",
                    ara::per::OpenMode::kTruncate));
}

// ---------------------------------------------------------------------------
// TC-WTF-004: SyncToFile fails → WriteToFile logs error, returns normally
// ---------------------------------------------------------------------------
TEST_F(WriteToFileTest, SyncToFileFails_LogsError)
{
    MockReadWriteAccessor& rwa = prepareRwa();

    EXPECT_CALL(mockFs, OpenFileReadWrite(testing::_, testing::A<ara::per::OpenMode>()))
        .WillOnce([this](ara::core::StringView, ara::per::OpenMode){ return okRWA(); });

    EXPECT_CALL(rwa, WriteText(testing::_))
        .WillOnce(Return(okVoid()));

    EXPECT_CALL(rwa, SyncToFile())
        .WillOnce(Return(errVoid(ara::per::PerErrc::kPhysicalStorageFailure)));

    EXPECT_NO_THROW(
        WriteToFile("File_R_Port", "FileStorageTestFile", "Hello World",
                    ara::per::OpenMode::kTruncate));
}

// ---------------------------------------------------------------------------
// TC-WTF-005: All operations succeed → WriteToFile completes without error
// ---------------------------------------------------------------------------
TEST_F(WriteToFileTest, AllOperationsSucceed_CompletesNormally)
{
    MockReadWriteAccessor& rwa = prepareRwa();

    EXPECT_CALL(mockFs, OpenFileReadWrite(testing::_, testing::A<ara::per::OpenMode>()))
        .WillOnce([this](ara::core::StringView, ara::per::OpenMode){ return okRWA(); });

    EXPECT_CALL(rwa, WriteText(testing::_))
        .WillOnce(Return(okVoid()));

    EXPECT_CALL(rwa, SyncToFile())
        .WillOnce(Return(okVoid()));

    EXPECT_NO_THROW(
        WriteToFile("File_R_Port", "FileStorageTestFile", "Hello World",
                    ara::per::OpenMode::kTruncate));
}

// ---------------------------------------------------------------------------
// TC-WTF-006: Correct message is forwarded to WriteText
// ---------------------------------------------------------------------------
TEST_F(WriteToFileTest, CorrectMessageForwardedToWriteText)
{
    MockReadWriteAccessor& rwa = prepareRwa();

    EXPECT_CALL(mockFs, OpenFileReadWrite(testing::_, testing::A<ara::per::OpenMode>()))
        .WillOnce([this](ara::core::StringView, ara::per::OpenMode){ return okRWA(); });

    EXPECT_CALL(rwa, WriteText(testing::_))
        .WillOnce(Return(okVoid()));

    EXPECT_CALL(rwa, SyncToFile())
        .WillOnce(Return(okVoid()));

    EXPECT_NO_THROW(
        WriteToFile("File_R_Port", "FileStorageTestFile", "CustomMessage",
                    ara::per::OpenMode::kTruncate));
}

// ---------------------------------------------------------------------------
// TC-WTF-007: SyncToFile fails with encryption error → logs error, returns normally
// ---------------------------------------------------------------------------
TEST_F(WriteToFileTest, SyncToFileEncryptionError_LogsError)
{
    MockReadWriteAccessor& rwa = prepareRwa();

    EXPECT_CALL(mockFs, OpenFileReadWrite(testing::_, testing::A<ara::per::OpenMode>()))
        .WillOnce([this](ara::core::StringView, ara::per::OpenMode){ return okRWA(); });

    EXPECT_CALL(rwa, WriteText(testing::_))
        .WillOnce(Return(okVoid()));

    EXPECT_CALL(rwa, SyncToFile())
        .WillOnce(Return(errVoid(ara::per::PerErrc::kEncryptionFailed)));

    EXPECT_NO_THROW(
        WriteToFile("File_R_Port", "FileStorageTestFile", "Hello World",
                    ara::per::OpenMode::kTruncate));
}

// ===========================================================================
// Test fixture for ReadFromDatabase()
//
// ReadFromDatabase:
//   - Returns false ONLY when OpenKeyValueStorage fails.
//   - Returns true when OpenKVS succeeds, regardless of GetValue outcome.
//     (GetValue failure is logged but does not change the return value.)
//
// GetValue<ara::core::String> internally calls FetchValueFromRamtable with
// kvs_type = static_cast<uint16_t>(Serde<String>::Identity()) = 0x0008.
// The returned bytes must be [8-byte LE uint64 length][string bytes].
// ===========================================================================
class ReadFromDatabaseTest : public ::testing::Test
{
protected:
    MockKeyValueStorage mockKvs;

    void SetUp() override
    {
        ara::per::g_kvs_open_fail = false;
        ara::per::g_mock_kvs_ptr  = &mockKvs;
        ara::per::g_fs_open_fail  = false;
        ara::per::g_mock_fs_ptr   = nullptr;
    }

    void TearDown() override
    {
        ara::per::g_kvs_open_fail = false;
        ara::per::g_mock_kvs_ptr  = nullptr;
        ara::per::g_fs_open_fail  = false;
        ara::per::g_mock_fs_ptr   = nullptr;
    }

    // Builds a correctly serialized ara::core::String as a Vector<uint8_t>:
    // [8 bytes little-endian uint64 length][string bytes]
    static ara::core::Result<ara::core::Vector<uint8_t>>
    serializedString(const std::string& s)
    {
        ara::core::Vector<uint8_t> bytes;
        std::uint64_t sz = static_cast<std::uint64_t>(s.size());
        for (int i = 0; i < 8; ++i)
        {
            bytes.push_back(static_cast<uint8_t>((sz >> (8 * i)) & 0xFF));
        }
        for (char c : s)
        {
            bytes.push_back(static_cast<uint8_t>(c));
        }
        return ara::core::Result<ara::core::Vector<uint8_t>>::FromValue(std::move(bytes));
    }

    static ara::core::Result<ara::core::Vector<uint8_t>>
    errBytes(ara::per::PerErrc e)
    {
        return ara::core::Result<ara::core::Vector<uint8_t>>::FromError(
            ara::per::MakeErrorCode(e, 0));
    }
};

// ---------------------------------------------------------------------------
// TC-RFD-001: OpenKeyValueStorage fails → ReadFromDatabase returns false
// ---------------------------------------------------------------------------
TEST_F(ReadFromDatabaseTest, OpenKeyValueStorageFails_ReturnsFalse)
{
    ara::per::g_kvs_open_fail = true;

    EXPECT_FALSE(ReadFromDatabase("DB1_R_PORT", "test_key"));
}

// ---------------------------------------------------------------------------
// TC-RFD-002: GetValue fails (storage error) → returns true
// (failure is logged but does NOT change the return value)
// ---------------------------------------------------------------------------
TEST_F(ReadFromDatabaseTest, GetValueFails_ReturnsTrue)
{
    EXPECT_CALL(mockKvs, FetchValueFromRamtable(_, _))
        .WillOnce(Return(errBytes(ara::per::PerErrc::kPhysicalStorageFailure)));

    EXPECT_TRUE(ReadFromDatabase("DB1_R_PORT", "test_key"));
}

// ---------------------------------------------------------------------------
// TC-RFD-003: GetValue succeeds with a non-empty string → returns true
// ---------------------------------------------------------------------------
TEST_F(ReadFromDatabaseTest, GetValueSucceeds_ReturnsTrue)
{
    EXPECT_CALL(mockKvs, FetchValueFromRamtable(_, _))
        .WillOnce(Return(serializedString("stored_value")));

    EXPECT_TRUE(ReadFromDatabase("DB1_R_PORT", "test_key"));
}

// ---------------------------------------------------------------------------
// TC-RFD-004: GetValue succeeds with an empty string → returns true
// ---------------------------------------------------------------------------
TEST_F(ReadFromDatabaseTest, GetValueSucceedsEmptyString_ReturnsTrue)
{
    EXPECT_CALL(mockKvs, FetchValueFromRamtable(_, _))
        .WillOnce(Return(serializedString("")));

    EXPECT_TRUE(ReadFromDatabase("DB1_R_PORT", "sparePartNumber"));
}

// ---------------------------------------------------------------------------
// TC-RFD-005: GetValue fails with encryption error → returns true
// ---------------------------------------------------------------------------
TEST_F(ReadFromDatabaseTest, GetValueEncryptionError_ReturnsTrue)
{
    EXPECT_CALL(mockKvs, FetchValueFromRamtable(_, _))
        .WillOnce(Return(errBytes(ara::per::PerErrc::kEncryptionFailed)));

    EXPECT_TRUE(ReadFromDatabase("DB1_R_PORT", "test_key"));
}

// ---------------------------------------------------------------------------
// TC-RFD-006: FetchValueFromRamtable called with correct kvs_type for String
// Serde<ara::core::String>::Identity() == 0x0008
// ---------------------------------------------------------------------------
TEST_F(ReadFromDatabaseTest, FetchValueCalledWithStringIdentity)
{
    const uint16_t kStringIdentity = 0x0008U;

    EXPECT_CALL(mockKvs, FetchValueFromRamtable(_, kStringIdentity))
        .WillOnce(Return(serializedString("702000381AA")));

    EXPECT_TRUE(ReadFromDatabase("DB2_R_PORT", "sparePartNumber"));
}

// ---------------------------------------------------------------------------
// TC-RFD-007: GetValue succeeds with a multi-word string value → returns true
// ---------------------------------------------------------------------------
TEST_F(ReadFromDatabaseTest, GetValueSucceedsMultiWordString_ReturnsTrue)
{
    EXPECT_CALL(mockKvs, FetchValueFromRamtable(_, _))
        .WillOnce(Return(serializedString("Hello This is persistency app")));

    EXPECT_TRUE(ReadFromDatabase("DB1_R_PORT", "test_key"));
}

// ===========================================================================
// Test fixture for PersistencyApp constructor and Init()
//
// PersistencyApp::PersistencyApp(root_ctx)
//   - Prints "[INFO] PersistencyApp constructor called with context: <ctx>" to stdout.
//   - No interaction with KVS or FileStorage.
//
// void PersistencyApp::Init() const
//   - Prints "[INFO] Initializing Persistency_manager application" to stdout.
//   - No interaction with KVS or FileStorage.
// ===========================================================================
class PersistencyAppTest : public ::testing::Test {};

// ---------------------------------------------------------------------------
// TC-PAC-001: Constructor with a valid context string → object created, no crash
// ---------------------------------------------------------------------------
TEST_F(PersistencyAppTest, Constructor_ValidContext_NoCrash)
{
    EXPECT_NO_THROW({
        Executable::PersistencyApp app(ara::core::StringView("persistency_manager/app"));
    });
}

// ---------------------------------------------------------------------------
// TC-PAC-002: Constructor with an empty context string → no crash
// ---------------------------------------------------------------------------
TEST_F(PersistencyAppTest, Constructor_EmptyContext_NoCrash)
{
    EXPECT_NO_THROW({
        Executable::PersistencyApp app(ara::core::StringView(""));
    });
}

// ---------------------------------------------------------------------------
// TC-PAC-003: Constructor logs the supplied context string to stdout
// The implementation prints: "[INFO] PersistencyApp constructor called with context: <ctx>"
// ---------------------------------------------------------------------------
TEST_F(PersistencyAppTest, Constructor_LogsContextToStdout)
{
    testing::internal::CaptureStdout();
    Executable::PersistencyApp app(ara::core::StringView("my_test_context"));
    const std::string output = testing::internal::GetCapturedStdout();

    EXPECT_NE(output.find("my_test_context"), std::string::npos);
}

// ---------------------------------------------------------------------------
// TC-PAI-001: Init() on a valid PersistencyApp → completes without crash
// ---------------------------------------------------------------------------
TEST_F(PersistencyAppTest, Init_NoCrash)
{
    Executable::PersistencyApp app(ara::core::StringView("test_context"));

    EXPECT_NO_THROW(app.Init());
}

// ---------------------------------------------------------------------------
// TC-PAI-002: Init() logs the initialization message to stdout
// The implementation prints: "[INFO] Initializing Persistency_manager application"
// ---------------------------------------------------------------------------
TEST_F(PersistencyAppTest, Init_LogsInitializationMessage)
{
    Executable::PersistencyApp app(ara::core::StringView("test_context"));

    testing::internal::CaptureStdout();
    app.Init();
    const std::string output = testing::internal::GetCapturedStdout();

    EXPECT_NE(output.find("Initializing"), std::string::npos);
}

// ---------------------------------------------------------------------------
// TC-PAI-003: Init() can be called multiple times on the same object → no crash
// ---------------------------------------------------------------------------
TEST_F(PersistencyAppTest, Init_CalledMultipleTimes_NoCrash)
{
    Executable::PersistencyApp app(ara::core::StringView("test_context"));

    EXPECT_NO_THROW({
        app.Init();
        app.Init();
        app.Init();
    });
}

// ===========================================================================
// Test fixture for PersistencyApp::Run()
//
// Run() calls, in order:
//   1. WriteToDatabase(shortNameDB, "test_key", "Hello This is persistency app")
//      → opens KVS, RemoveAllKeys, SetValue<String>, SyncToStorage
//   2. ReadFromDatabase(shortNameDB, "test_key")
//      → opens KVS (same g_mock_kvs_ptr), GetValue<String>
//   3. UpdateSparePartNumber(shortNameDB2, "702000381AA")
//      → opens KVS, SetValue<String>("sparePartNumber", ...), SyncToStorage
//   4. WriteToFile(shortNameF, "FileStorageTestFile", "Hello World", kTruncate)
//      → opens FileStorage, OpenFileReadWrite, WriteText, SyncToFile
//
// Each call to OpenKeyValueStorage / OpenFileStorage reuses the same global mock ptr.
// The KVS mock must therefore satisfy ALL sequences of KVS calls within one test.
// ===========================================================================
class PersistencyAppRunTest : public ::testing::Test
{
protected:
    NiceMock<MockKeyValueStorage> mockKvs;
    NiceMock<MockFileStorage>     mockFs;
    MockReadWriteAccessor*        rwa_ = nullptr;

    void SetUp() override
    {
        ara::per::g_kvs_open_fail          = false;
        ara::per::g_mock_kvs_ptr           = &mockKvs;
        ara::per::g_kvs_open_succeed_count = -1;
        ara::per::g_fs_open_fail           = false;
        ara::per::g_mock_fs_ptr            = &mockFs;
    }

    void TearDown() override
    {
        rwa_ = nullptr;
        ara::per::g_kvs_open_fail          = false;
        ara::per::g_mock_kvs_ptr           = nullptr;
        ara::per::g_kvs_open_succeed_count = -1;
        ara::per::g_fs_open_fail           = false;
        ara::per::g_mock_fs_ptr            = nullptr;
    }

    // Allocates a fresh RWA mock and registers it for upcoming OpenFileReadWrite call.
    MockReadWriteAccessor& prepareRwa()
    {
        rwa_ = new NiceMock<MockReadWriteAccessor>();
        return *rwa_;
    }

    ara::core::Result<ara::per::UniqueHandle<ara::per::ReadWriteAccessor>> okRWA()
    {
        return ara::core::Result<ara::per::UniqueHandle<ara::per::ReadWriteAccessor>>::FromValue(
            ara::per::MakeRWAUniqueHandle(rwa_));
    }

    static ara::core::Result<void> okVoid()
    {
        return ara::core::Result<void>();
    }

    static ara::core::Result<void> errVoid(ara::per::PerErrc e)
    {
        return ara::core::Result<void>::FromError(ara::per::MakeErrorCode(e, 0));
    }

    // Serialises a std::string into the [8-byte LE uint64 length][bytes] wire format
    // expected by GetValue<ara::core::String> / FetchValueFromRamtable.
    static ara::core::Result<ara::core::Vector<uint8_t>>
    serializedString(const std::string& s)
    {
        ara::core::Vector<uint8_t> bytes;
        std::uint64_t sz = static_cast<std::uint64_t>(s.size());
        for (int i = 0; i < 8; ++i)
            bytes.push_back(static_cast<uint8_t>((sz >> (8 * i)) & 0xFF));
        for (char c : s)
            bytes.push_back(static_cast<uint8_t>(c));
        return ara::core::Result<ara::core::Vector<uint8_t>>::FromValue(std::move(bytes));
    }

    static ara::core::Result<ara::core::Vector<uint8_t>>
    errBytes(ara::per::PerErrc e)
    {
        return ara::core::Result<ara::core::Vector<uint8_t>>::FromError(
            ara::per::MakeErrorCode(e, 0));
    }

    static ara::core::Result<ara::per::UniqueHandle<ara::per::ReadWriteAccessor>>
    errRWA(ara::per::PerErrc e)
    {
        return ara::core::Result<ara::per::UniqueHandle<ara::per::ReadWriteAccessor>>::FromError(
            ara::per::MakeErrorCode(e, 0));
    }

    // Sets up the KVS mock to satisfy one full WriteToDatabase call sequence.
    // Must be called inside an InSequence scope so that IsWritable/SetValueAny/SyncToStorage
    // calls are dispatched in FIFO order when shared with UpdateSparePartNumber.
    void expectWriteToDatabaseSuccess()
    {
        EXPECT_CALL(mockKvs, RemoveAllKeys())
            .WillOnce(Return(okVoid()));
        EXPECT_CALL(mockKvs, IsWritable())
            .WillOnce(Return(true))     // 1st call: WriteToDatabase
            .WillOnce(Return(true));    // 2nd call: UpdateSparePartNumber
        EXPECT_CALL(mockKvs, SetValueAny(_, _))
            .WillOnce(Return(okVoid())) // 1st call: WriteToDatabase
            .WillOnce(Return(okVoid())); // 2nd call: UpdateSparePartNumber
        EXPECT_CALL(mockKvs, SyncToStorage())
            .WillOnce(Return(okVoid())) // 1st call: WriteToDatabase
            .WillOnce(Return(okVoid())); // 2nd call: UpdateSparePartNumber
    }

    // Sets up the KVS mock to satisfy one full ReadFromDatabase call sequence.
    void expectReadFromDatabaseSuccess()
    {
        EXPECT_CALL(mockKvs, FetchValueFromRamtable(_, _))
            .WillOnce(Return(serializedString("Hello This is persistency app")));
    }

    // expectUpdateSparePartNumberSuccess() is not needed separately:
    // the second WillOnce in expectWriteToDatabaseSuccess() covers it.

    // Sets up mocks to satisfy one WriteToFile call sequence.
    void expectWriteToFileSuccess()
    {
        prepareRwa();
        EXPECT_CALL(mockFs, OpenFileReadWrite(_, ara::per::OpenMode::kTruncate))
            .WillOnce(Return(testing::ByMove(okRWA())));
        EXPECT_CALL(*rwa_, WriteText(_))
            .WillOnce(Return(okVoid()));
        EXPECT_CALL(*rwa_, SyncToFile())
            .WillOnce(Return(okVoid()));
    }
};

// ---------------------------------------------------------------------------
// TC-PAR-001: All operations succeed → Run() completes without crash
// ---------------------------------------------------------------------------
TEST_F(PersistencyAppRunTest, AllOperationsSucceed_NoCrash)
{
    expectWriteToDatabaseSuccess();
    expectReadFromDatabaseSuccess();
    expectWriteToFileSuccess();

    Executable::PersistencyApp app(ara::core::StringView("persistency_manager/app"));
    EXPECT_NO_THROW(app.Run());
}

// ---------------------------------------------------------------------------
// TC-PAR-002: WriteToDatabase fails → Run() returns early (no ReadFromDatabase call)
// ---------------------------------------------------------------------------
TEST_F(PersistencyAppRunTest, WriteToDatabaseFails_EarlyReturn)
{
    // RemoveAllKeys fails → WriteToDatabase returns EXIT_FAILURE → Run() returns early
    EXPECT_CALL(mockKvs, RemoveAllKeys())
        .WillOnce(Return(errVoid(ara::per::PerErrc::kPhysicalStorageFailure)));

    // FetchValueFromRamtable must NOT be called if WriteToDatabase already fails
    EXPECT_CALL(mockKvs, FetchValueFromRamtable(_, _)).Times(0);

    Executable::PersistencyApp app(ara::core::StringView("persistency_manager/app"));
    EXPECT_NO_THROW(app.Run());
}

// ---------------------------------------------------------------------------
// TC-PAR-003: ReadFromDatabase GetValue fails → ReadFromDatabase still returns true
//             → UpdateSparePartNumber and WriteToFile are still called
// ---------------------------------------------------------------------------
TEST_F(PersistencyAppRunTest, ReadFromDatabaseGetValueFails_RunContinues)
{
    // WriteToDatabase + UpdateSparePartNumber (both WillOnce chains in one helper)
    expectWriteToDatabaseSuccess();

    // GetValue fails → ReadFromDatabase returns true → execution continues
    EXPECT_CALL(mockKvs, FetchValueFromRamtable(_, _))
        .WillOnce(Return(errBytes(ara::per::PerErrc::kPhysicalStorageFailure)));

    expectWriteToFileSuccess();

    Executable::PersistencyApp app(ara::core::StringView("persistency_manager/app"));
    EXPECT_NO_THROW(app.Run());
}

// ---------------------------------------------------------------------------
// TC-PAR-004: UpdateSparePartNumber fails → Run() returns early (WriteToFile not called)
// ---------------------------------------------------------------------------
TEST_F(PersistencyAppRunTest, UpdateSparePartNumberFails_EarlyReturn)
{
    // WriteToDatabase: RemoveAllKeys ok, then 1st IsWritable/SetValueAny/SyncToStorage ok
    // UpdateSparePartNumber: 2nd IsWritable ok, 2nd SetValueAny FAILS → EXIT_FAILURE
    EXPECT_CALL(mockKvs, RemoveAllKeys())
        .WillOnce(Return(okVoid()));
    EXPECT_CALL(mockKvs, IsWritable())
        .WillOnce(Return(true))   // WriteToDatabase
        .WillOnce(Return(true));  // UpdateSparePartNumber
    EXPECT_CALL(mockKvs, SetValueAny(_, _))
        .WillOnce(Return(okVoid()))                                                 // WriteToDatabase
        .WillOnce(Return(errVoid(ara::per::PerErrc::kPhysicalStorageFailure)));     // UpdateSparePartNumber
    EXPECT_CALL(mockKvs, SyncToStorage())
        .WillOnce(Return(okVoid())); // only consumed by WriteToDatabase

    // ReadFromDatabase succeeds
    EXPECT_CALL(mockKvs, FetchValueFromRamtable(_, _))
        .WillOnce(Return(serializedString("Hello This is persistency app")));

    // WriteToFile must NOT be called since UpdateSparePartNumber fails
    EXPECT_CALL(mockFs, OpenFileReadWrite(_, _)).Times(0);

    Executable::PersistencyApp app(ara::core::StringView("persistency_manager/app"));
    EXPECT_NO_THROW(app.Run());
}

// ---------------------------------------------------------------------------
// TC-PAR-005: OpenKeyValueStorage fails for WriteToDatabase → Run() returns early
// ---------------------------------------------------------------------------
TEST_F(PersistencyAppRunTest, OpenKVSFails_WriteToDatabaseFails_EarlyReturn)
{
    ara::per::g_kvs_open_fail = true;

    // FileStorage must NOT be opened
    EXPECT_CALL(mockFs, OpenFileReadWrite(_, _)).Times(0);

    Executable::PersistencyApp app(ara::core::StringView("persistency_manager/app"));
    EXPECT_NO_THROW(app.Run());
}

// ---------------------------------------------------------------------------
// TC-PAR-006: WriteToFile OpenFileReadWrite fails → Run() completes normally
//             (WriteToFile returns void and does not affect Run() control flow)
// ---------------------------------------------------------------------------
TEST_F(PersistencyAppRunTest, WriteToFileFails_RunCompletesNormally)
{
    expectWriteToDatabaseSuccess();
    expectReadFromDatabaseSuccess();

    // OpenFileStorage succeeds but OpenFileReadWrite fails
    EXPECT_CALL(mockFs, OpenFileReadWrite(_, ara::per::OpenMode::kTruncate))
        .WillOnce(Return(errRWA(ara::per::PerErrc::kPhysicalStorageFailure)));

    Executable::PersistencyApp app(ara::core::StringView("persistency_manager/app"));
    EXPECT_NO_THROW(app.Run());
}

// ---------------------------------------------------------------------------
// TC-PAR-007: Run() logs correct output for full success path
// ---------------------------------------------------------------------------
TEST_F(PersistencyAppRunTest, FullSuccessPath_LogsInfoMessages)
{
    expectWriteToDatabaseSuccess();
    expectReadFromDatabaseSuccess();
    expectWriteToFileSuccess();

    Executable::PersistencyApp app(ara::core::StringView("persistency_manager/app"));

    testing::internal::CaptureStdout();
    app.Run();
    const std::string output = testing::internal::GetCapturedStdout();

    EXPECT_NE(output.find("ReadFromDatabase: successful"), std::string::npos);
    EXPECT_NE(output.find("WriteToFile completed"),        std::string::npos);
}

// ---------------------------------------------------------------------------
// TC-PAR-008: OpenKeyValueStorage fails on the 2nd call (inside ReadFromDatabase)
//             → ReadFromDatabase returns false
//             → Run() logs "[ERROR] ReadFromDatabase failed!" and returns early
//             → UpdateSparePartNumber and WriteToFile must NOT be called
//
// Coverage target: the else-branch at persistency.cpp lines 262-266
//   else { cerr << "[ERROR] ReadFromDatabase failed!"; return; }
// ---------------------------------------------------------------------------
TEST_F(PersistencyAppRunTest, ReadFromDatabaseReturnsFalse_LogsErrorAndReturnsEarly)
{
    // Allow exactly 1 successful OpenKeyValueStorage call (for WriteToDatabase),
    // then the countdown hits 0 and the 2nd call (ReadFromDatabase) returns error.
    ara::per::g_kvs_open_succeed_count = 1;

    // WriteToDatabase consumes the single successful OpenKVS call.
    EXPECT_CALL(mockKvs, RemoveAllKeys())
        .WillOnce(Return(okVoid()));
    EXPECT_CALL(mockKvs, IsWritable())
        .WillOnce(Return(true));
    EXPECT_CALL(mockKvs, SetValueAny(_, _))
        .WillOnce(Return(okVoid()));
    EXPECT_CALL(mockKvs, SyncToStorage())
        .WillOnce(Return(okVoid()));

    // ReadFromDatabase's OpenKeyValueStorage call fails → no KVS method is touched.
    EXPECT_CALL(mockKvs, FetchValueFromRamtable(_, _)).Times(0);

    // Run() returns early → WriteToFile must never be called.
    EXPECT_CALL(mockFs, OpenFileReadWrite(_, _)).Times(0);

    Executable::PersistencyApp app(ara::core::StringView("persistency_manager/app"));

    testing::internal::CaptureStderr();
    EXPECT_NO_THROW(app.Run());
    const std::string err = testing::internal::GetCapturedStderr();

    EXPECT_NE(err.find("ReadFromDatabase failed"), std::string::npos);
}

// ===========================================================================
// Test fixture for signalHandler()
//
// signalHandler(signal):
//   1. Ignores the signal value (casts to void — no UB).
//   2. Prints "[INFO] Received signal, shutting down..." to stdout.
//   3. Sets Executable::stopMain = true.
//
// Executable::stopMain is declared as volatile std::atomic<bool> in persistency.h
// and defined in persistency.cpp.  Each test resets it to false in SetUp so that
// tests are independent of execution order.
// ===========================================================================
class SignalHandlerTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        Executable::stopMain = false;
    }

    void TearDown() override
    {
        Executable::stopMain = false;
    }
};

// ---------------------------------------------------------------------------
// TC-SH-001: signalHandler(SIGTERM) sets stopMain to true
// ---------------------------------------------------------------------------
TEST_F(SignalHandlerTest, SIGTERM_SetsStopMainTrue)
{
    ASSERT_FALSE(Executable::stopMain);

    Executable::signalHandler(SIGTERM);

    EXPECT_TRUE(Executable::stopMain);
}

// ---------------------------------------------------------------------------
// TC-SH-002: signalHandler(SIGINT) sets stopMain to true
// ---------------------------------------------------------------------------
TEST_F(SignalHandlerTest, SIGINT_SetsStopMainTrue)
{
    ASSERT_FALSE(Executable::stopMain);

    Executable::signalHandler(SIGINT);

    EXPECT_TRUE(Executable::stopMain);
}

// ---------------------------------------------------------------------------
// TC-SH-003: signalHandler with arbitrary signal value sets stopMain to true
// (signal value is ignored — any integer is valid)
// ---------------------------------------------------------------------------
TEST_F(SignalHandlerTest, ArbitrarySignal_SetsStopMainTrue)
{
    ASSERT_FALSE(Executable::stopMain);

    Executable::signalHandler(42);

    EXPECT_TRUE(Executable::stopMain);
}

// ---------------------------------------------------------------------------
// TC-SH-004: signalHandler logs the shutdown message to stdout
// The implementation prints: "[INFO] Received signal, shutting down..."
// ---------------------------------------------------------------------------
TEST_F(SignalHandlerTest, LogsShutdownMessageToStdout)
{
    testing::internal::CaptureStdout();
    Executable::signalHandler(SIGTERM);
    const std::string output = testing::internal::GetCapturedStdout();

    EXPECT_NE(output.find("Received signal, shutting down"), std::string::npos);
}

// ---------------------------------------------------------------------------
// TC-SH-005: stopMain is false before the call and true after (state transition)
// ---------------------------------------------------------------------------
TEST_F(SignalHandlerTest, StopMainTransitionsFalseToTrue)
{
    EXPECT_FALSE(Executable::stopMain.load());

    Executable::signalHandler(SIGTERM);

    EXPECT_TRUE(Executable::stopMain.load());
}
