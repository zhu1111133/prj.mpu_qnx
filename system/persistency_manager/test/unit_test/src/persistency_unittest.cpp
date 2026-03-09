/// ==============================================================================
/// Unit tests for WriteToDatabase() in persistency.cpp
/// ==============================================================================

#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include <ara/per/key_value_storage.h>
#include <ara/per/file_storage.h>
#include <ara/per/read_write_accessor.h>
#include <ara/per/read_accessor.h>
#include <ara/per/shared_handle.h>
#include <ara/per/unique_handle.h>
#include <ara/per/per_error_domain.h>
#include <ara/core/instance_specifier.h>
#include <ara/core/result.h>
#include <ara/core/string.h>
#include <ara/core/vector.h>
#include <ara/core/span.h>

#include <cstdlib>

using ::testing::_;
using ::testing::Return;
using ::testing::NiceMock;

// ---------------------------------------------------------------------------
// Forward declaration of the function under test (defined in persistency.cpp)
// ---------------------------------------------------------------------------
int WriteToDatabase(const ara::core::String& database,
                    const ara::core::String& key,
                    const ara::core::String& value);

int UpdateSparePartNumber(const ara::core::String& database,
                          const ara::core::String& sparePartNumber);

void WriteToFile(const ara::core::StringView shortName,
                 const ara::core::StringView filename,
                 const ara::core::StringView message,
                 const ara::per::OpenMode mode);

bool ReadFromDatabase(const ara::core::StringView database,
                      ara::core::StringView key);

// ---------------------------------------------------------------------------
// PersistencyApp class declaration (header shared with persistency.cpp)
// ---------------------------------------------------------------------------
#include "persistency_app.h"

// ---------------------------------------------------------------------------
// Mock for ara::per::KeyValueStorage (abstract class)
// ---------------------------------------------------------------------------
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

// ---------------------------------------------------------------------------
// Mock for ara::per::ReadWriteAccessor
// ---------------------------------------------------------------------------
class MockReadWriteAccessor : public ara::per::ReadWriteAccessor
{
public:
    // ReadWriteAccessor methods
    MOCK_METHOD(ara::core::Result<void>, SyncToFile, (), (noexcept, override));
    MOCK_METHOD(ara::core::Result<void>, SetFileSize, (std::uint64_t size), (noexcept, override));
    MOCK_METHOD(ara::core::Result<void>, WriteText, (ara::core::StringView s), (noexcept, override));
    MOCK_METHOD(ara::core::Result<void>,
                WriteBinary, (ara::core::Span<const ara::core::Byte> b), (noexcept, override));
    // operator<< returns a reference — provide a concrete implementation instead of mocking
    ara::per::ReadWriteAccessor& operator<<(ara::core::StringView /*s*/) noexcept override
    {
        return *this;
    }
    // ReadAccessor methods
    MOCK_METHOD(ara::core::Result<char>, PeekChar, (), (const, noexcept, override));
    MOCK_METHOD(ara::core::Result<ara::core::Byte>, PeekByte, (), (const, noexcept, override));
    MOCK_METHOD(ara::core::Result<char>, GetChar, (), (noexcept, override));
    MOCK_METHOD(ara::core::Result<ara::core::Byte>, GetByte, (), (noexcept, override));
    MOCK_METHOD(ara::core::Result<ara::core::String>, ReadText, (), (noexcept, override));
    MOCK_METHOD(ara::core::Result<ara::core::String>, ReadText, (std::uint64_t n), (noexcept, override));
    MOCK_METHOD(ara::core::Result<ara::core::Vector<ara::core::Byte>>, ReadBinary, (), (noexcept, override));
    MOCK_METHOD((ara::core::Result<ara::core::Vector<ara::core::Byte>>),
                ReadBinary, (std::uint64_t n), (noexcept, override));
    MOCK_METHOD(ara::core::Result<ara::core::String>,
                ReadLine, (char delimiter), (noexcept, override));
    MOCK_METHOD(std::uint64_t, GetSize, (), (const, noexcept, override));
    MOCK_METHOD(std::uint64_t, GetPosition, (), (const, noexcept, override));
    MOCK_METHOD(ara::core::Result<void>, SetPosition, (std::uint64_t position), (noexcept, override));
    MOCK_METHOD(ara::core::Result<std::uint64_t>,
                MovePosition,
                (ara::per::Origin origin, std::int64_t offset),
                (noexcept, override));
    MOCK_METHOD(bool, IsEof, (), (const, noexcept, override));
};

// ---------------------------------------------------------------------------
// Mock for ara::per::FileStorage (abstract class)
// ---------------------------------------------------------------------------
class MockFileStorage : public ara::per::FileStorage
{
public:
    MOCK_METHOD((ara::core::Result<ara::core::Vector<ara::core::String>>),
                GetAllFileNames, (), (const, noexcept, override));
    MOCK_METHOD(ara::core::Result<bool>,
                FileExists, (ara::core::StringView fileName), (const, noexcept, override));
    MOCK_METHOD((ara::core::Result<ara::per::UniqueHandle<ara::per::ReadWriteAccessor>>),
                OpenFileReadWrite, (ara::core::StringView fileName), (noexcept, override));
    MOCK_METHOD((ara::core::Result<ara::per::UniqueHandle<ara::per::ReadWriteAccessor>>),
                OpenFileReadWrite,
                (ara::core::StringView fileName, ara::per::OpenMode mode),
                (noexcept, override));
    MOCK_METHOD((ara::core::Result<ara::per::UniqueHandle<ara::per::ReadWriteAccessor>>),
                OpenFileReadWrite,
                (ara::core::StringView fileName, ara::per::OpenMode mode,
                 ara::core::Span<ara::core::Byte> buffer),
                (noexcept, override));
    MOCK_METHOD((ara::core::Result<ara::per::UniqueHandle<ara::per::ReadAccessor>>),
                OpenFileReadOnly, (ara::core::StringView fileName), (noexcept, override));
    MOCK_METHOD((ara::core::Result<ara::per::UniqueHandle<ara::per::ReadAccessor>>),
                OpenFileReadOnly,
                (ara::core::StringView fileName, ara::per::OpenMode mode),
                (noexcept, override));
    MOCK_METHOD((ara::core::Result<ara::per::UniqueHandle<ara::per::ReadAccessor>>),
                OpenFileReadOnly,
                (ara::core::StringView fileName, ara::per::OpenMode mode,
                 ara::core::Span<ara::core::Byte> buffer),
                (noexcept, override));
    MOCK_METHOD((ara::core::Result<ara::per::UniqueHandle<ara::per::ReadWriteAccessor>>),
                OpenFileWriteOnly, (ara::core::StringView fileName), (noexcept, override));
    MOCK_METHOD((ara::core::Result<ara::per::UniqueHandle<ara::per::ReadWriteAccessor>>),
                OpenFileWriteOnly,
                (ara::core::StringView fileName, ara::per::OpenMode mode),
                (noexcept, override));
    MOCK_METHOD((ara::core::Result<ara::per::UniqueHandle<ara::per::ReadWriteAccessor>>),
                OpenFileWriteOnly,
                (ara::core::StringView fileName, ara::per::OpenMode mode,
                 ara::core::Span<ara::core::Byte> buffer),
                (noexcept, override));
    MOCK_METHOD(ara::core::Result<void>,
                DeleteFile, (ara::core::StringView fileName), (noexcept, override));
    MOCK_METHOD(ara::core::Result<void>,
                RecoverFile, (ara::core::StringView fileName), (noexcept, override));
    MOCK_METHOD(ara::core::Result<void>,
                ResetFile, (ara::core::StringView fileName), (noexcept, override));
    MOCK_METHOD(ara::core::Result<std::uint64_t>,
                GetCurrentFileSize, (ara::core::StringView fileName), (const, noexcept, override));
    MOCK_METHOD(ara::core::Result<ara::per::FileInfo>,
                GetFileInfo, (ara::core::StringView fileName), (const, noexcept, override));
};

// ---------------------------------------------------------------------------
// Test-controlled stub for ara::per::OpenKeyValueStorage
//
// The production code calls this free function. We replace it here in the
// test binary with a version that delegates to a global pointer so each test
// case can inject its own SharedHandle.
// ---------------------------------------------------------------------------
namespace ara {
namespace per {

// HandleFactory is the friend of SharedHandle that can call the private
// shared_ptr constructor. We define it here so our stub can build handles.
class HandleFactory
{
public:
    static SharedHandle<KeyValueStorage> Make(std::shared_ptr<KeyValueStorage> ptr)
    {
        return SharedHandle<KeyValueStorage>{std::move(ptr)};
    }

    static SharedHandle<FileStorage> Make(std::shared_ptr<FileStorage> ptr)
    {
        return SharedHandle<FileStorage>{std::move(ptr)};
    }

    static UniqueHandle<ReadWriteAccessor> MakeUnique(
        std::unique_ptr<ReadWriteAccessor> ptr)
    {
        return UniqueHandle<ReadWriteAccessor>{std::move(ptr)};
    }
};

// Global pointer manipulated by each test to control OpenKeyValueStorage behaviour.
// nullptr means "return an error result".
static MockKeyValueStorage* g_mock_kvs = nullptr;

ara::core::Result<SharedHandle<KeyValueStorage>>
OpenKeyValueStorage(const ara::core::InstanceSpecifier& /*kvs*/) noexcept
{
    if (g_mock_kvs == nullptr)
    {
        return ara::core::Result<SharedHandle<KeyValueStorage>>::FromError(
            MakeErrorCode(PerErrc::kStorageNotFound, 0));
    }
    // Wrap the raw pointer in a shared_ptr with a no-op deleter so the mock
    // object (owned by the test fixture) is not deleted by the handle.
    auto shared = std::shared_ptr<KeyValueStorage>(g_mock_kvs, [](KeyValueStorage*){});
    return ara::core::Result<SharedHandle<KeyValueStorage>>{
        HandleFactory::Make(std::move(shared))};
}

// Global pointer for FileStorage mock — nullptr means "return kStorageNotFound".
static MockFileStorage* g_mock_fs = nullptr;

ara::core::Result<SharedHandle<FileStorage>>
OpenFileStorage(const ara::core::InstanceSpecifier& /*fs*/) noexcept
{
    if (g_mock_fs == nullptr)
    {
        return ara::core::Result<SharedHandle<FileStorage>>::FromError(
            MakeErrorCode(PerErrc::kStorageNotFound, 0));
    }
    auto shared = std::shared_ptr<FileStorage>(
        static_cast<FileStorage*>(g_mock_fs), [](FileStorage*) {});
    return ara::core::Result<SharedHandle<FileStorage>>{
        HandleFactory::Make(std::move(shared))};
}

}  // namespace per
}  // namespace ara

// ---------------------------------------------------------------------------
// Test fixture
// ---------------------------------------------------------------------------
class WriteToDatabaseTest : public ::testing::Test
{
protected:
    NiceMock<MockKeyValueStorage> mock_kvs_;

    void SetUp() override
    {
        ara::per::g_mock_kvs = &mock_kvs_;
        // Default: storage is writable
        ON_CALL(mock_kvs_, IsWritable()).WillByDefault(Return(true));
    }

    void TearDown() override
    {
        ara::per::g_mock_kvs = nullptr;
    }

    // Helper: create a void success result
    static ara::core::Result<void> VoidOk()
    {
        return ara::core::Result<void>{};
    }

    // Helper: create a void error result
    static ara::core::Result<void> VoidErr(ara::per::PerErrc errc)
    {
        return ara::core::Result<void>::FromError(
            ara::per::MakeErrorCode(errc, 0));
    }
};

// ---------------------------------------------------------------------------
// TC-01: OpenKeyValueStorage fails → function returns EXIT_FAILURE
// ---------------------------------------------------------------------------
TEST_F(WriteToDatabaseTest, OpenKeyValueStorageFailsReturnsExitFailure)
{
    // Simulate storage not found by clearing the global mock pointer
    ara::per::g_mock_kvs = nullptr;

    int result = WriteToDatabase("DB1_R_PORT", "test_key", "test_value");

    EXPECT_EQ(result, EXIT_FAILURE);
}

// ---------------------------------------------------------------------------
// TC-02: RemoveAllKeys fails → function returns EXIT_FAILURE
// ---------------------------------------------------------------------------
TEST_F(WriteToDatabaseTest, RemoveAllKeysFailsReturnsExitFailure)
{
    EXPECT_CALL(mock_kvs_, RemoveAllKeys())
        .WillOnce(Return(VoidErr(ara::per::PerErrc::kPhysicalStorageFailure)));

    int result = WriteToDatabase("DB1_R_PORT", "test_key", "test_value");

    EXPECT_EQ(result, EXIT_FAILURE);
}

// ---------------------------------------------------------------------------
// TC-03: SetValue (SetValueAny) fails → function returns EXIT_FAILURE
// ---------------------------------------------------------------------------
TEST_F(WriteToDatabaseTest, SetValueFailsReturnsExitFailure)
{
    EXPECT_CALL(mock_kvs_, RemoveAllKeys())
        .WillOnce(Return(VoidOk()));
    // SetValue<T> ultimately calls SetValueAny through the template chain
    EXPECT_CALL(mock_kvs_, SetValueAny(_, _))
        .WillOnce(Return(VoidErr(ara::per::PerErrc::kOutOfStorageSpace)));

    int result = WriteToDatabase("DB1_R_PORT", "test_key", "test_value");

    EXPECT_EQ(result, EXIT_FAILURE);
}

// ---------------------------------------------------------------------------
// TC-04: SyncToStorage fails → function returns EXIT_FAILURE
// ---------------------------------------------------------------------------
TEST_F(WriteToDatabaseTest, SyncToStorageFailsReturnsExitFailure)
{
    EXPECT_CALL(mock_kvs_, RemoveAllKeys())
        .WillOnce(Return(VoidOk()));
    EXPECT_CALL(mock_kvs_, SetValueAny(_, _))
        .WillOnce(Return(VoidOk()));
    EXPECT_CALL(mock_kvs_, SyncToStorage())
        .WillOnce(Return(VoidErr(ara::per::PerErrc::kPhysicalStorageFailure)));

    int result = WriteToDatabase("DB1_R_PORT", "test_key", "test_value");

    EXPECT_EQ(result, EXIT_FAILURE);
}

// ---------------------------------------------------------------------------
// TC-05: All steps succeed → function returns EXIT_SUCCESS
// ---------------------------------------------------------------------------
TEST_F(WriteToDatabaseTest, AllStepsSucceedReturnsExitSuccess)
{
    EXPECT_CALL(mock_kvs_, RemoveAllKeys())
        .WillOnce(Return(VoidOk()));
    EXPECT_CALL(mock_kvs_, SetValueAny(_, _))
        .WillOnce(Return(VoidOk()));
    EXPECT_CALL(mock_kvs_, SyncToStorage())
        .WillOnce(Return(VoidOk()));

    int result = WriteToDatabase("DB1_R_PORT", "test_key", "Hello persistency");

    EXPECT_EQ(result, EXIT_SUCCESS);
}

// ---------------------------------------------------------------------------
// TC-06: Empty key and value strings are handled without crash
// ---------------------------------------------------------------------------
TEST_F(WriteToDatabaseTest, EmptyKeyAndValueSucceeds)
{
    EXPECT_CALL(mock_kvs_, RemoveAllKeys())
        .WillOnce(Return(VoidOk()));
    EXPECT_CALL(mock_kvs_, SetValueAny(_, _))
        .WillOnce(Return(VoidOk()));
    EXPECT_CALL(mock_kvs_, SyncToStorage())
        .WillOnce(Return(VoidOk()));

    int result = WriteToDatabase("DB1_R_PORT", "", "");

    EXPECT_EQ(result, EXIT_SUCCESS);
}

// ---------------------------------------------------------------------------
// TC-07: Storage marked as non-writable → SetValue returns kIllegalWriteAccess
//        → function returns EXIT_FAILURE
// ---------------------------------------------------------------------------
TEST_F(WriteToDatabaseTest, NonWritableStorageReturnsExitFailure)
{
    ON_CALL(mock_kvs_, IsWritable()).WillByDefault(Return(false));

    EXPECT_CALL(mock_kvs_, RemoveAllKeys())
        .WillOnce(Return(VoidOk()));
    // SetValue checks IsWritable() and returns kIllegalWriteAccess without
    // forwarding to SetValueAny, so SetValueAny should NOT be called.
    EXPECT_CALL(mock_kvs_, SetValueAny(_, _)).Times(0);

    int result = WriteToDatabase("DB1_R_PORT", "key", "value");

    EXPECT_EQ(result, EXIT_FAILURE);
}

// ===========================================================================
// Tests for UpdateSparePartNumber()
//
// Function logic:
//   1. OpenKeyValueStorage(instSpec)  → failure → EXIT_FAILURE
//   2. SetValue<String>("sparePartNumber", sparePartNumber)
//                                     → failure → EXIT_FAILURE
//   3. SyncToStorage()                → failure → EXIT_FAILURE
//   4. All succeed                    → EXIT_SUCCESS
//
// ===========================================================================
class UpdateSparePartNumberTest : public ::testing::Test
{
protected:
    NiceMock<MockKeyValueStorage> mock_kvs_;

    void SetUp() override
    {
        ara::per::g_mock_kvs = &mock_kvs_;
        // Default: storage is writable so SetValue goes through SetValueAny
        ON_CALL(mock_kvs_, IsWritable()).WillByDefault(Return(true));
    }

    void TearDown() override
    {
        ara::per::g_mock_kvs = nullptr;
    }

    static ara::core::Result<void> VoidOk()
    {
        return ara::core::Result<void>{};
    }

    static ara::core::Result<void> VoidErr(ara::per::PerErrc errc)
    {
        return ara::core::Result<void>::FromError(
            ara::per::MakeErrorCode(errc, 0));
    }
};

// ---------------------------------------------------------------------------
// TC-01: OpenKeyValueStorage fails → EXIT_FAILURE
// ---------------------------------------------------------------------------
TEST_F(UpdateSparePartNumberTest, OpenKeyValueStorageFailsReturnsExitFailure)
{
    ara::per::g_mock_kvs = nullptr;   // force the stub to return an error

    int result = UpdateSparePartNumber("DB2_R_PORT", "702000381AA");

    EXPECT_EQ(result, EXIT_FAILURE);
}

// ---------------------------------------------------------------------------
// TC-02: SetValue fails (e.g. kOutOfStorageSpace) → EXIT_FAILURE
// ---------------------------------------------------------------------------
TEST_F(UpdateSparePartNumberTest, SetValueFailsReturnsExitFailure)
{
    EXPECT_CALL(mock_kvs_, SetValueAny(_, _))
        .WillOnce(Return(VoidErr(ara::per::PerErrc::kOutOfStorageSpace)));

    int result = UpdateSparePartNumber("DB2_R_PORT", "702000381AA");

    EXPECT_EQ(result, EXIT_FAILURE);
}

// ---------------------------------------------------------------------------
// TC-03: SyncToStorage fails → EXIT_FAILURE
// ---------------------------------------------------------------------------
TEST_F(UpdateSparePartNumberTest, SyncToStorageFailsReturnsExitFailure)
{
    EXPECT_CALL(mock_kvs_, SetValueAny(_, _))
        .WillOnce(Return(VoidOk()));
    EXPECT_CALL(mock_kvs_, SyncToStorage())
        .WillOnce(Return(VoidErr(ara::per::PerErrc::kPhysicalStorageFailure)));

    int result = UpdateSparePartNumber("DB2_R_PORT", "702000381AA");

    EXPECT_EQ(result, EXIT_FAILURE);
}

// ---------------------------------------------------------------------------
// TC-04: All steps succeed → EXIT_SUCCESS
// ---------------------------------------------------------------------------
TEST_F(UpdateSparePartNumberTest, AllStepsSucceedReturnsExitSuccess)
{
    EXPECT_CALL(mock_kvs_, SetValueAny(_, _))
        .WillOnce(Return(VoidOk()));
    EXPECT_CALL(mock_kvs_, SyncToStorage())
        .WillOnce(Return(VoidOk()));

    int result = UpdateSparePartNumber("DB2_R_PORT", "702000381AA");

    EXPECT_EQ(result, EXIT_SUCCESS);
}

// ---------------------------------------------------------------------------
// TC-05: Non-writable storage → SetValue returns kIllegalWriteAccess
//        → EXIT_FAILURE, SyncToStorage is never called
// ---------------------------------------------------------------------------
TEST_F(UpdateSparePartNumberTest, NonWritableStorageReturnsExitFailure)
{
    ON_CALL(mock_kvs_, IsWritable()).WillByDefault(Return(false));

    // SetValueAny must NOT be called (SetValue<T> guards on IsWritable())
    EXPECT_CALL(mock_kvs_, SetValueAny(_, _)).Times(0);
    EXPECT_CALL(mock_kvs_, SyncToStorage()).Times(0);

    int result = UpdateSparePartNumber("DB2_R_PORT", "702000381AA");

    EXPECT_EQ(result, EXIT_FAILURE);
}

// ---------------------------------------------------------------------------
// TC-06: Empty spare-part number string is stored under the fixed key
//        "sparePartNumber" without a crash → EXIT_SUCCESS
// ---------------------------------------------------------------------------
TEST_F(UpdateSparePartNumberTest, EmptySparePartNumberSucceeds)
{
    EXPECT_CALL(mock_kvs_, SetValueAny(_, _))
        .WillOnce(Return(VoidOk()));
    EXPECT_CALL(mock_kvs_, SyncToStorage())
        .WillOnce(Return(VoidOk()));

    int result = UpdateSparePartNumber("DB2_R_PORT", "");

    EXPECT_EQ(result, EXIT_SUCCESS);
}

// ---------------------------------------------------------------------------
// TC-07: Verify the key used is always "sparePartNumber" regardless of the
//        sparePartNumber value (key must match the HADL definition)
// ---------------------------------------------------------------------------
TEST_F(UpdateSparePartNumberTest, AlwaysUsesSparePartNumberKey)
{
    EXPECT_CALL(mock_kvs_, SetValueAny(
        ::testing::Eq(ara::core::StringView("sparePartNumber")), _))
        .WillOnce(Return(VoidOk()));
    EXPECT_CALL(mock_kvs_, SyncToStorage())
        .WillOnce(Return(VoidOk()));

    int result = UpdateSparePartNumber("DB2_R_PORT", "SOME_PART_XYZ");

    EXPECT_EQ(result, EXIT_SUCCESS);
}

// ===========================================================================
// Tests for WriteToFile()
//
// Function logic:
//   1. OpenFileStorage(instSpec)           → failure → logs error, returns (void)
//   2. fsh->OpenFileReadWrite(name, mode)  → failure → logs error, returns (void)
//   3. file_w->WriteText(message)          → failure → logs error, returns (void)
//   4. file_w->SyncToFile()               → failure → logs error, returns (void)
//   5. All succeed                         → no crash, logs "Success"
//
// WriteToFile has a void return type, so tests verify that:
//   - Mock methods are called the expected number of times with correct args.
//   - No crash occurs for all error and success paths.
// ===========================================================================

// Helper factory – wraps a heap-allocated MockReadWriteAccessor* in a UniqueHandle.
// The UniqueHandle takes ownership and will delete the mock when it goes out of scope.
static ara::per::UniqueHandle<ara::per::ReadWriteAccessor>
MakeAccessorHandle(MockReadWriteAccessor* raw)
{
    return ara::per::HandleFactory::MakeUnique(
        std::unique_ptr<ara::per::ReadWriteAccessor>(raw));
}

class WriteToFileTest : public ::testing::Test
{
protected:
    NiceMock<MockFileStorage> mock_fs_;

    void SetUp() override
    {
        ara::per::g_mock_fs = &mock_fs_;
    }

    void TearDown() override
    {
        ara::per::g_mock_fs = nullptr;
    }

    // Helper: create a void success result
    static ara::core::Result<void> VoidOk()
    {
        return ara::core::Result<void>{};
    }

    // Helper: create a void error result
    static ara::core::Result<void> VoidErr(ara::per::PerErrc errc)
    {
        return ara::core::Result<void>::FromError(
            ara::per::MakeErrorCode(errc, 0));
    }

    // Helper: set up OpenFileReadWrite to return a fresh heap-allocated mock
    // accessor.  The returned raw pointer can be used to set expectations;
    // its lifetime is managed by the UniqueHandle returned to production code.
    MockReadWriteAccessor* ExpectOpenFileReadWriteSuccess()
    {
        auto* rw = new NiceMock<MockReadWriteAccessor>();
        EXPECT_CALL(mock_fs_, OpenFileReadWrite(
                ::testing::An<ara::core::StringView>(),
                ::testing::An<ara::per::OpenMode>()))
            .WillOnce([rw](ara::core::StringView, ara::per::OpenMode) {
                return ara::core::Result<ara::per::UniqueHandle<ara::per::ReadWriteAccessor>>{
                    MakeAccessorHandle(rw)};
            });
        return rw;
    }
};

// ---------------------------------------------------------------------------
// TC-01: OpenFileStorage fails → function returns without calling any file API
// ---------------------------------------------------------------------------
TEST_F(WriteToFileTest, OpenFileStorageFailsExitsEarly)
{
    ara::per::g_mock_fs = nullptr;   // force kStorageNotFound

    EXPECT_CALL(mock_fs_, OpenFileReadWrite(_, _)).Times(0);

    // Must not crash
    WriteToFile("File_R_Port", "TestFile", "Hello", ara::per::OpenMode::kTruncate);
}

// ---------------------------------------------------------------------------
// TC-02: OpenFileReadWrite fails → WriteText and SyncToFile are never called
// ---------------------------------------------------------------------------
TEST_F(WriteToFileTest, OpenFileReadWriteFailsExitsEarly)
{
    EXPECT_CALL(mock_fs_, OpenFileReadWrite(
            ::testing::An<ara::core::StringView>(),
            ::testing::An<ara::per::OpenMode>()))
        .WillOnce(Return(
            ara::core::Result<ara::per::UniqueHandle<ara::per::ReadWriteAccessor>>::FromError(
                ara::per::MakeErrorCode(ara::per::PerErrc::kPhysicalStorageFailure, 0))));

    WriteToFile("File_R_Port", "TestFile", "Hello", ara::per::OpenMode::kTruncate);
}

// ---------------------------------------------------------------------------
// TC-03: WriteText fails → SyncToFile is never called
// ---------------------------------------------------------------------------
TEST_F(WriteToFileTest, WriteTextFailsSyncToFileNotCalled)
{
    auto* rw = ExpectOpenFileReadWriteSuccess();

    EXPECT_CALL(*rw, WriteText(_))
        .WillOnce(Return(VoidErr(ara::per::PerErrc::kOutOfStorageSpace)));
    EXPECT_CALL(*rw, SyncToFile()).Times(0);

    WriteToFile("File_R_Port", "TestFile", "Hello", ara::per::OpenMode::kTruncate);
}

// ---------------------------------------------------------------------------
// TC-04: SyncToFile fails → function completes (void return), logs an error
// ---------------------------------------------------------------------------
TEST_F(WriteToFileTest, SyncToFileFailsLogsError)
{
    auto* rw = ExpectOpenFileReadWriteSuccess();

    EXPECT_CALL(*rw, WriteText(_))
        .WillOnce(Return(VoidOk()));
    EXPECT_CALL(*rw, SyncToFile())
        .WillOnce(Return(VoidErr(ara::per::PerErrc::kPhysicalStorageFailure)));

    // Must not crash despite the error
    WriteToFile("File_R_Port", "TestFile", "Hello", ara::per::OpenMode::kTruncate);
}

// ---------------------------------------------------------------------------
// TC-05: All steps succeed → WriteText and SyncToFile each called exactly once
// ---------------------------------------------------------------------------
TEST_F(WriteToFileTest, AllStepsSucceedNoException)
{
    auto* rw = ExpectOpenFileReadWriteSuccess();

    EXPECT_CALL(*rw, WriteText(_))
        .WillOnce(Return(VoidOk()));
    EXPECT_CALL(*rw, SyncToFile())
        .WillOnce(Return(VoidOk()));

    // Must not crash
    WriteToFile("File_R_Port", "TestFile", "Hello World", ara::per::OpenMode::kTruncate);
}

// ---------------------------------------------------------------------------
// TC-06: Correct filename is passed to OpenFileReadWrite
// ---------------------------------------------------------------------------
TEST_F(WriteToFileTest, CorrectFileNamePassedToOpenFileReadWrite)
{
    auto* rw = new NiceMock<MockReadWriteAccessor>();
    EXPECT_CALL(mock_fs_, OpenFileReadWrite(
            ::testing::Eq(ara::core::StringView("MyTargetFile")),
            ::testing::An<ara::per::OpenMode>()))
        .WillOnce([rw](ara::core::StringView, ara::per::OpenMode) {
            return ara::core::Result<ara::per::UniqueHandle<ara::per::ReadWriteAccessor>>{
                MakeAccessorHandle(rw)};
        });
    EXPECT_CALL(*rw, WriteText(_)).WillOnce(Return(VoidOk()));
    EXPECT_CALL(*rw, SyncToFile()).WillOnce(Return(VoidOk()));

    WriteToFile("File_R_Port", "MyTargetFile", "data", ara::per::OpenMode::kTruncate);
}

// ---------------------------------------------------------------------------
// TC-07: Correct message content is passed to WriteText
// ---------------------------------------------------------------------------
TEST_F(WriteToFileTest, CorrectMessagePassedToWriteText)
{
    auto* rw = ExpectOpenFileReadWriteSuccess();

    EXPECT_CALL(*rw, WriteText(
            ::testing::Eq(ara::core::StringView("ExpectedMessage"))))
        .WillOnce(Return(VoidOk()));
    EXPECT_CALL(*rw, SyncToFile()).WillOnce(Return(VoidOk()));

    WriteToFile("File_R_Port", "TestFile", "ExpectedMessage", ara::per::OpenMode::kTruncate);
}

// ---------------------------------------------------------------------------
// TC-08: Empty message string is handled without crash → EXIT_SUCCESS path
// ---------------------------------------------------------------------------
TEST_F(WriteToFileTest, EmptyMessageSucceeds)
{
    auto* rw = ExpectOpenFileReadWriteSuccess();

    EXPECT_CALL(*rw, WriteText(::testing::Eq(ara::core::StringView(""))))
        .WillOnce(Return(VoidOk()));
    EXPECT_CALL(*rw, SyncToFile()).WillOnce(Return(VoidOk()));

    WriteToFile("File_R_Port", "TestFile", "", ara::per::OpenMode::kTruncate);
}

// ---------------------------------------------------------------------------
// TC-09: kTruncate open mode is forwarded to OpenFileReadWrite
// ---------------------------------------------------------------------------
TEST_F(WriteToFileTest, TruncateModeForwardedToOpenFileReadWrite)
{
    auto* rw = new NiceMock<MockReadWriteAccessor>();
    EXPECT_CALL(mock_fs_, OpenFileReadWrite(
            ::testing::An<ara::core::StringView>(),
            ::testing::Eq(ara::per::OpenMode::kTruncate)))
        .WillOnce([rw](ara::core::StringView, ara::per::OpenMode) {
            return ara::core::Result<ara::per::UniqueHandle<ara::per::ReadWriteAccessor>>{
                MakeAccessorHandle(rw)};
        });
    EXPECT_CALL(*rw, WriteText(_)).WillOnce(Return(VoidOk()));
    EXPECT_CALL(*rw, SyncToFile()).WillOnce(Return(VoidOk()));

    WriteToFile("File_R_Port", "TestFile", "msg", ara::per::OpenMode::kTruncate);
}

// ===========================================================================
// Tests for ReadFromDatabase()
//
// Function logic:
//   1. OpenKeyValueStorage(instSpec)     → failure → returns false
//   2. kvs->GetValue<String>(key)        → failure → logs error, returns true
//                                          (note: the function only sets
//                                          successful=false when OpenKVS fails;
//                                          a GetValue failure still returns true)
//   3. GetValue succeeds                 → logs value, returns true
// ===========================================================================

// ---------------------------------------------------------------------------
// Helper: build the serialized byte representation of an ara::core::String
// as expected by FetchValueFromRamtable (Serde<String> format):
//   [uint64_t length (LE)] [string bytes]
// ---------------------------------------------------------------------------
static ara::core::Vector<uint8_t>
SerializeString(const std::string& s)
{
    ara::core::Vector<uint8_t> buf;
    const uint64_t len = s.size();
    const auto* lenBytes = reinterpret_cast<const uint8_t*>(&len);
    buf.insert(buf.end(), lenBytes, lenBytes + sizeof(uint64_t));
    buf.insert(buf.end(),
               reinterpret_cast<const uint8_t*>(s.data()),
               reinterpret_cast<const uint8_t*>(s.data()) + s.size());
    return buf;
}

class ReadFromDatabaseTest : public ::testing::Test
{
protected:
    NiceMock<MockKeyValueStorage> mock_kvs_;

    void SetUp() override
    {
        ara::per::g_mock_kvs = &mock_kvs_;
    }

    void TearDown() override
    {
        ara::per::g_mock_kvs = nullptr;
    }

    // Helper: success result carrying serialized bytes for the given string
    static ara::core::Result<ara::core::Vector<uint8_t>> FetchOk(const std::string& value)
    {
        return ara::core::Result<ara::core::Vector<uint8_t>>{SerializeString(value)};
    }

    // Helper: error result for FetchValueFromRamtable
    static ara::core::Result<ara::core::Vector<uint8_t>> FetchErr(ara::per::PerErrc errc)
    {
        return ara::core::Result<ara::core::Vector<uint8_t>>::FromError(
            ara::per::MakeErrorCode(errc, 0));
    }
};

// ---------------------------------------------------------------------------
// TC-01: OpenKeyValueStorage fails → returns false
// ---------------------------------------------------------------------------
TEST_F(ReadFromDatabaseTest, OpenKeyValueStorageFailsReturnsFalse)
{
    ara::per::g_mock_kvs = nullptr;   // force kStorageNotFound

    bool result = ReadFromDatabase("DB1_R_PORT", "test_key");

    EXPECT_FALSE(result);
}

// ---------------------------------------------------------------------------
// TC-02: GetValue (FetchValueFromRamtable) fails → logs failure, returns true
//        (the function only sets successful=false on OpenKVS failure)
// ---------------------------------------------------------------------------
TEST_F(ReadFromDatabaseTest, GetValueFailsReturnsTrueWithLog)
{
    EXPECT_CALL(mock_kvs_, FetchValueFromRamtable(_, _))
        .WillOnce(Return(FetchErr(ara::per::PerErrc::kKeyNotFound)));

    bool result = ReadFromDatabase("DB1_R_PORT", "test_key");

    EXPECT_TRUE(result);
}

// ---------------------------------------------------------------------------
// TC-03: GetValue succeeds → logs the stored value, returns true
// ---------------------------------------------------------------------------
TEST_F(ReadFromDatabaseTest, GetValueSucceedsReturnsTrue)
{
    EXPECT_CALL(mock_kvs_, FetchValueFromRamtable(_, _))
        .WillOnce(Return(FetchOk("Hello This is persistency app")));

    bool result = ReadFromDatabase("DB1_R_PORT", "test_key");

    EXPECT_TRUE(result);
}

// ---------------------------------------------------------------------------
// TC-04: GetValue succeeds with an empty string value → returns true
// ---------------------------------------------------------------------------
TEST_F(ReadFromDatabaseTest, GetValueEmptyStringReturnsTrue)
{
    EXPECT_CALL(mock_kvs_, FetchValueFromRamtable(_, _))
        .WillOnce(Return(FetchOk("")));

    bool result = ReadFromDatabase("DB1_R_PORT", "test_key");

    EXPECT_TRUE(result);
}

// ---------------------------------------------------------------------------
// TC-05: Correct key string is forwarded to FetchValueFromRamtable
// ---------------------------------------------------------------------------
TEST_F(ReadFromDatabaseTest, CorrectKeyForwardedToGetValue)
{
    EXPECT_CALL(mock_kvs_,
        FetchValueFromRamtable(
            ::testing::Eq(ara::core::StringView("my_specific_key")), _))
        .WillOnce(Return(FetchOk("some_value")));

    bool result = ReadFromDatabase("DB1_R_PORT", "my_specific_key");

    EXPECT_TRUE(result);
}

// ---------------------------------------------------------------------------
// TC-06: OpenKeyValueStorage fails for an unknown database name → returns false
// ---------------------------------------------------------------------------
TEST_F(ReadFromDatabaseTest, UnknownDatabaseNameFailsReturnsFalse)
{
    ara::per::g_mock_kvs = nullptr;

    bool result = ReadFromDatabase("UNKNOWN_DB_PORT", "test_key");

    EXPECT_FALSE(result);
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
// All underlying persistence calls are intercepted via the existing global
// mock pointers (g_mock_kvs / g_mock_fs).  A NiceMock is used so that
// unexpected calls on mocks that are not the focus of a test do not fail.
// ===========================================================================

class PersistencyAppTest : public ::testing::Test
{
protected:
    NiceMock<MockKeyValueStorage> mock_kvs_;
    NiceMock<MockFileStorage>     mock_fs_;

    void SetUp() override
    {
        ara::per::g_mock_kvs = &mock_kvs_;
        ara::per::g_mock_fs  = &mock_fs_;
        ON_CALL(mock_kvs_, IsWritable()).WillByDefault(Return(true));
    }

    void TearDown() override
    {
        ara::per::g_mock_kvs = nullptr;
        ara::per::g_mock_fs  = nullptr;
    }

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
            .WillOnce([rw](ara::core::StringView, ara::per::OpenMode) {
                return ara::core::Result<ara::per::UniqueHandle<ara::per::ReadWriteAccessor>>{
                    MakeAccessorHandle(rw)};
            });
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
    // OpenKeyValueStorage fails for WriteToDatabase
    ara::per::g_mock_kvs = nullptr;

    // ReadFromDatabase, UpdateSparePartNumber, WriteToFile must NOT be called
    EXPECT_CALL(mock_fs_, OpenFileReadWrite(_, _)).Times(0);

    Executable::PersistencyApp app(
        ara::core::StringView("persistency_manager/app"));
    app.Run();

    // Restore mock for TearDown
    ara::per::g_mock_kvs = &mock_kvs_;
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
            .WillOnce([rw1](ara::core::StringView, ara::per::OpenMode) {
                return ara::core::Result<ara::per::UniqueHandle<ara::per::ReadWriteAccessor>>{
                    MakeAccessorHandle(rw1)};
            });
        EXPECT_CALL(mock_fs_, OpenFileReadWrite(
                ::testing::An<ara::core::StringView>(),
                ::testing::An<ara::per::OpenMode>()))
            .WillOnce([rw2](ara::core::StringView, ara::per::OpenMode) {
                return ara::core::Result<ara::per::UniqueHandle<ara::per::ReadWriteAccessor>>{
                    MakeAccessorHandle(rw2)};
            });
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
//        the else branch (lines 266-267) is reached and Run() returns early.
//
// Strategy: on WriteToDatabase's SyncToStorage call, use a side-effect lambda
// to set g_mock_kvs = nullptr.  The very next OpenKeyValueStorage call
// (inside ReadFromDatabase) then returns kStorageNotFound, making
// ReadFromDatabase return false and triggering the target else branch.
// ---------------------------------------------------------------------------
TEST_F(PersistencyAppTest, RunReadFromDatabaseReturnsFalseAbortsSequence)
{
    // WriteToDatabase succeeds fully
    EXPECT_CALL(mock_kvs_, RemoveAllKeys()).WillOnce(Return(VoidOk()));
    {
        ::testing::InSequence seq;
        EXPECT_CALL(mock_kvs_, SetValueAny(_, _)).WillOnce(Return(VoidOk()));
        // After SyncToStorage, nullify g_mock_kvs so the next
        // OpenKeyValueStorage call (inside ReadFromDatabase) returns an error.
        EXPECT_CALL(mock_kvs_, SyncToStorage())
            .WillOnce([this]() -> ara::core::Result<void> {
                ara::per::g_mock_kvs = nullptr;
                return VoidOk();
            });
    }
    // UpdateSparePartNumber and WriteToFile must NOT be called
    EXPECT_CALL(mock_fs_, OpenFileReadWrite(_, _)).Times(0);

    Executable::PersistencyApp app(
        ara::core::StringView("persistency_manager/app"));
    app.Run();
}
