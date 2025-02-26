/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "ara/per/file_storage.h"

#include "ara/core/initialization.h"
#include "ara/core/result.h"
#include "ara/core/string.h"
#include "ara/core/string_view.h"

#include "tests/common/PersistencyElementSetup.h"
#include "tests/common/TestUtils.h"
#include "tests/common/filesystem.h"

#include <gtest/gtest.h>

using namespace std;
using namespace ara::per;
using namespace ara::core;

const ara::core::String portName("FS_R_Port1");

// files present in manifest
const std::string file1Name("File1");
const std::string file2Name("File2");
const std::string file3Name("File3");
const std::string file4Name("File4");

const std::string file1Path("/opt/vrte/share/demo/str-aap-ara-per/update-install/fs1/user_data/File1");
const std::string file2Path("/opt/vrte/share/demo/str-aap-ara-per/update-install/fs1/user_data/File2");
const std::string file3Path("/opt/vrte/share/demo/str-aap-ara-per/update-install/fs1/user_data/File3");
const std::string file4Path("/opt/vrte/share/demo/str-aap-ara-per/update-install/fs1/user_data/File4");

// random test file names

const std::string testFile("testFile");
const std::string testFilePath("/opt/vrte/share/demo/str-aap-ara-per/update-install/fs1/user_data/testFile");

//-----------------------------------------------------------------------------------------------------------------------------------

class fs_read_QT : public ::testing::Test
{
public:
    static void
    SetUpTestSuite()
    { }

    static void
    TearDownTestSuite()
    { }

    void
    SetUp() override
    { }

    void
    TearDown() override
    { }
};

// ReadText_ReadEmptyFile
// read from a empty  file
// returns an empty string
TEST_F(fs_read_QT, ReadText_ReadEmptyFile)
{
    auto fsHdlRes = ara::per::OpenFileStorage(ara::core::InstanceSpecifier(portName));
    ASSERT_TRUE(fsHdlRes);

    auto fs = fsHdlRes.Value();

    // write some data file1Name of FS
    {
        auto fileWriteAccessorRes = fs->OpenFileWriteOnly(testFile);
        ASSERT_TRUE(fileWriteAccessorRes);
    }

    ASSERT_TRUE(Filesystem::PathExists(testFilePath.c_str()));

    auto fileReadAccessorRes = fs->OpenFileReadOnly(testFile);
    ASSERT_TRUE(fileReadAccessorRes);

    auto fileReadAccessor = std::move(fileReadAccessorRes).Value();

    auto getText = fileReadAccessor->ReadText();
    ASSERT_FALSE(getText);

    ASSERT_EQ(getText.Error().Value(), static_cast<ara::per::PerErrorDomain::CodeType>(PerErrc::kIsEof));
}

// ReadText_ReadMultipleLine
// read all char till eof
// from a File with multiple lines
TEST_F(fs_read_QT, ReadText_ReadMultipleLine)
{
    auto fsHdlRes = ara::per::OpenFileStorage(ara::core::InstanceSpecifier(portName));
    ASSERT_TRUE(fsHdlRes);

    auto fs = fsHdlRes.Value();

    // write some data file1Name of FS
    ASSERT_TRUE(TestUtils::writeToFileUsingPersistency(fs, file1Name, "Random Data for File1\nTo be read till end"));

    ASSERT_TRUE(Filesystem::PathExists(file1Path.c_str()));

    auto fileReadAccessorRes = fs->OpenFileReadOnly(file1Name);
    ASSERT_TRUE(fileReadAccessorRes);

    auto fileReadAccessor = std::move(fileReadAccessorRes).Value();

    auto getText = fileReadAccessor->ReadText();
    ASSERT_TRUE(getText) << getText.Error().Message();

    ASSERT_EQ(getText.Value(), "Random Data for File1\nTo be read till end");
}

// ReadText_Working
// tests ReadText functionality
// ReadText read all char till eof
TEST_F(fs_read_QT, ReadText_Working)
{
    auto fsHdlRes = ara::per::OpenFileStorage(ara::core::InstanceSpecifier(portName));
    ASSERT_TRUE(fsHdlRes);

    auto fs = fsHdlRes.Value();

    // write some data file1Name of FS
    ASSERT_TRUE(TestUtils::writeToFileUsingPersistency(fs, file1Name, "Random Data for File1 To be read till end"));

    ASSERT_TRUE(Filesystem::PathExists(file1Path.c_str()));

    // Check that the data was stored
    ASSERT_FILE_CONTENT_AND_STRING_EQ(file1Path + "/master", "Random Data for File1 To be read till end");

    auto fileReadAccessorRes = fs->OpenFileReadOnly(file1Name);
    ASSERT_TRUE(fileReadAccessorRes);

    auto fileReadAccessor = std::move(fileReadAccessorRes).Value();
    fileReadAccessor->SetPosition(16);

    auto getText = fileReadAccessor->ReadText();
    ASSERT_TRUE(getText);

    ASSERT_EQ(getText.Value(), "File1 To be read till end");

    getText = fileReadAccessor->ReadText();
    ASSERT_FALSE(getText);

    ASSERT_EQ(getText.Error().Value(), static_cast<ara::per::PerErrorDomain::CodeType>(PerErrc::kIsEof));
}

// Read_n_Text_notExceeding_FileSize
// test that ReadText(n) successfully read all n characters
// where n is less than file size
TEST_F(fs_read_QT, Read_n_Text_notExceeding_FileSize)
{
    auto fsHdlRes = ara::per::OpenFileStorage(ara::core::InstanceSpecifier(portName));
    ASSERT_TRUE(fsHdlRes);

    auto fs = fsHdlRes.Value();

    // write some data file1Name of FS
    ASSERT_TRUE(TestUtils::writeToFileUsingPersistency(fs, testFile, "Data To be read from a testFile"));

    ASSERT_TRUE(Filesystem::PathExists(testFilePath.c_str()));

    auto fileReadAccessorRes = fs->OpenFileReadOnly(testFile);
    ASSERT_TRUE(fileReadAccessorRes);

    auto fileReadAccessor = std::move(fileReadAccessorRes).Value();

    auto getText = fileReadAccessor->ReadText(15);
    ASSERT_TRUE(getText);

    ASSERT_EQ(getText.Value(), "Data To be read");

    ASSERT_EQ(fileReadAccessor->GetPosition(), 15);

    ASSERT_FALSE(fileReadAccessor->IsEof());
}

// Read_n_Text_Exceeding_FileSize
// test that ReadText(n) successfully read all charachters till eof
// where n is greater than the  file size
TEST_F(fs_read_QT, Read_n_Text_Exceeding_FileSize)
{
    auto fsHdlRes = ara::per::OpenFileStorage(ara::core::InstanceSpecifier(portName));
    ASSERT_TRUE(fsHdlRes);

    auto fs = fsHdlRes.Value();

    // write some data file1Name of FS
    ASSERT_TRUE(TestUtils::writeToFileUsingPersistency(fs, testFile, "Data To be read from a testFile"));

    ASSERT_TRUE(Filesystem::PathExists(testFilePath.c_str()));

    auto fileReadAccessorRes = fs->OpenFileReadOnly(testFile);
    ASSERT_TRUE(fileReadAccessorRes);

    auto fileReadAccessor = std::move(fileReadAccessorRes).Value();

    auto getText = fileReadAccessor->ReadText(34);
    ASSERT_TRUE(getText);

    ASSERT_EQ(getText.Value(), "Data To be read from a testFile");

    ASSERT_TRUE(fileReadAccessor->IsEof());

    getText = fileReadAccessor->ReadText();
    ASSERT_FALSE(getText);
    ASSERT_EQ(getText.Error().Value(), static_cast<ara::per::PerErrorDomain::CodeType>(PerErrc::kIsEof));
}

// ReadBinary
// test that ReadBinary() successfully read all bytes till eof
TEST_F(fs_read_QT, ReadBinary)
{
    auto fsHdlRes = ara::per::OpenFileStorage(ara::core::InstanceSpecifier(portName));
    ASSERT_TRUE(fsHdlRes);

    auto fs = fsHdlRes.Value();

    // write some data file1Name of FS

    ara::core::String str("Data To be read from a testFile");
    ara::core::Byte bufferToWrite[str.length()];
    ::memcpy(bufferToWrite, str.c_str(), str.length());

    {
        auto fileWriteAccessorRes = fs->OpenFileWriteOnly(testFile);
        ASSERT_TRUE(fileWriteAccessorRes);
        auto file_w = std::move(fileWriteAccessorRes).Value();

        ara::core::Span<ara::core::Byte> writeSpanByte1(bufferToWrite, 31);

        ASSERT_TRUE(file_w->WriteBinary(writeSpanByte1));
        file_w->SyncToFile();
    }

    ASSERT_TRUE(Filesystem::PathExists(testFilePath.c_str()));

    auto fileReadAccessorRes = fs->OpenFileReadOnly(testFile);
    ASSERT_TRUE(fileReadAccessorRes);

    auto fileReadAccessor = std::move(fileReadAccessorRes).Value();

    auto getText = fileReadAccessor->ReadBinary();
    ASSERT_TRUE(getText);

    ara::core::Vector<ara::core::Byte> readVecByte;
    readVecByte = getText.Value();
    auto readRet1 = readVecByte.size();

    EXPECT_EQ(readRet1, 31) << "Expected length is " << 31;

    EXPECT_EQ(std::memcmp(&bufferToWrite[0], readVecByte.data(), 31), 0)
        << "Read from position 0 of size " << 31 << " content is not as expected";

    ASSERT_TRUE(fileReadAccessor->IsEof());
}

// Read_n_Binary_notExceeding_FileSize
// test that ReadBinary(n) successfully read all n Bytes from file
// where n is less than file size
TEST_F(fs_read_QT, Read_n_Binary_notExceeding_FileSize)
{
    auto fsHdlRes = ara::per::OpenFileStorage(ara::core::InstanceSpecifier(portName));
    ASSERT_TRUE(fsHdlRes);

    auto fs = fsHdlRes.Value();

    // write some data file1Name of FS

    ara::core::String str("Data To be read from a testFile");
    ara::core::Byte bufferToWrite[str.length()];
    ::memcpy(&bufferToWrite[0], str.c_str(), str.length());

    {
        auto fileWriteAccessorRes = fs->OpenFileWriteOnly(testFile);
        ASSERT_TRUE(fileWriteAccessorRes);
        auto file_w = std::move(fileWriteAccessorRes).Value();

        ara::core::Span<ara::core::Byte> writeSpanByte1(bufferToWrite, 31);

        ASSERT_TRUE(file_w->WriteBinary(writeSpanByte1));
        file_w->SyncToFile();
    }

    ASSERT_TRUE(Filesystem::PathExists(testFilePath.c_str()));

    auto fileReadAccessorRes = fs->OpenFileReadOnly(testFile);
    ASSERT_TRUE(fileReadAccessorRes);

    auto fileReadAccessor = std::move(fileReadAccessorRes).Value();

    auto getText = fileReadAccessor->ReadBinary(15);
    ASSERT_TRUE(getText);

    ara::core::Vector<ara::core::Byte> readVecByte;
    readVecByte = getText.Value();
    auto readRet1 = readVecByte.size();

    EXPECT_EQ(readRet1, 15) << "Expected length is " << 15;

    EXPECT_EQ(std::memcmp(&bufferToWrite[0], readVecByte.data(), 15), 0)
        << "Read from position 15 of size " << 15 << " content is not as expected";

    ASSERT_EQ(fileReadAccessor->GetPosition(), 15);

    ASSERT_FALSE(fileReadAccessor->IsEof());
}

// Read_n_Binary_Exceeding_FileSize
// test that ReadText(n) successfully read all Bytes till eof
// where n is greater than the  file size
TEST_F(fs_read_QT, Read_n_Binary_Exceeding_FileSize)
{
    auto fsHdlRes = ara::per::OpenFileStorage(ara::core::InstanceSpecifier(portName));
    ASSERT_TRUE(fsHdlRes);

    auto fs = fsHdlRes.Value();

    // write some data file1Name of FS

    ara::core::String str("Data To be read from a testFile");
    ara::core::Byte bufferToWrite[str.length()];
    ::memcpy(&bufferToWrite[0], str.c_str(), str.length());

    {
        auto fileWriteAccessorRes = fs->OpenFileWriteOnly(testFile);
        ASSERT_TRUE(fileWriteAccessorRes);
        auto file_w = std::move(fileWriteAccessorRes).Value();

        ara::core::Span<ara::core::Byte> writeSpanByte1(bufferToWrite, 31);

        ASSERT_TRUE(file_w->WriteBinary(writeSpanByte1));
        file_w->SyncToFile();
    }

    ASSERT_TRUE(Filesystem::PathExists(testFilePath.c_str()));

    auto fileReadAccessorRes = fs->OpenFileReadOnly(testFile);
    ASSERT_TRUE(fileReadAccessorRes);

    auto fileReadAccessor = std::move(fileReadAccessorRes).Value();

    auto getText = fileReadAccessor->ReadBinary(34);
    ASSERT_TRUE(getText);

    ara::core::Vector<ara::core::Byte> readVecByte;
    readVecByte = getText.Value();
    auto readRet1 = readVecByte.size();

    EXPECT_EQ(readRet1, 31);

    EXPECT_EQ(std::memcmp(&bufferToWrite[0], readVecByte.data(), 31), 0);

    ASSERT_TRUE(fileReadAccessor->IsEof());

    getText = fileReadAccessor->ReadBinary(3);
    ASSERT_FALSE(getText);
    ASSERT_EQ(getText.Error().Value(), static_cast<ara::per::PerErrorDomain::CodeType>(PerErrc::kIsEof));
}

/// @brief Test scenario 9: Test Read/Modify/Write operations without reopening of the file
/// 1. Preparation step is done in test FW (Install manifest, create initial files, etc.)
/// 2. Open storage and file
/// 3. Read and verify the initial content
/// 4. Set cursor to the beginning
/// 5. Write new content
/// 6. Move cursor to the beginning
/// 7. Read and verify the new content
TEST_F(fs_read_QT, Read_Modify_Write)
{
    // 2. Open storage and File
    auto fsHdlRes = ara::per::OpenFileStorage(ara::core::InstanceSpecifier("FS_R_Port1"));
    ASSERT_TRUE(fsHdlRes);

    auto fs = fsHdlRes.Value();

    auto fileReadWriteAccessorRes = fs->OpenFileReadWrite("File2");
    ASSERT_TRUE(fileReadWriteAccessorRes);

    auto fileReadWriteAccessor = std::move(fileReadWriteAccessorRes).Value();

    const std::string initialContent("Installed content for initial content File 2");

    // 3. Read and verify initial content
    auto getText = fileReadWriteAccessor->ReadBinary();

    ara::core::Vector<ara::core::Byte> readVecByte;
    readVecByte = getText.Value();
    auto readInitialResult = readVecByte.size();

    EXPECT_EQ(readInitialResult, 45);

    // Exclude line ending by comparision
    EXPECT_EQ(std::memcmp(initialContent.c_str(), readVecByte.data(), 44), 0);

    ASSERT_TRUE(fileReadWriteAccessor->IsEof());

    // 4. Move to beginning
    auto setPositionResult = fileReadWriteAccessor->SetPosition(0);
    ASSERT_TRUE(setPositionResult);

    // 5. Write new content
    const std::string newContent("New content written during runtime. This text must be longer as initial content, "
                                 "because setFileSize is not yet implemented.");

    ara::core::Byte bufferToWrite[newContent.length()];
    ::memcpy(&bufferToWrite[0], newContent.c_str(), newContent.length());

    {
        ara::core::Span<ara::core::Byte> writeSpanByte(bufferToWrite, 124);

        auto writeResult = fileReadWriteAccessor->WriteBinary(writeSpanByte);
        ASSERT_TRUE(writeResult);
        fileReadWriteAccessor->SyncToFile();
    }

    // 6. Move to beginning
    auto movePositionResult = fileReadWriteAccessor->MovePosition(ara::per::Origin::kBeginning, 0);
    ASSERT_TRUE(movePositionResult);

    // 7. Read and verify new content
    auto getNewText = fileReadWriteAccessor->ReadBinary();
    ASSERT_TRUE(getNewText);

    ara::core::Vector<ara::core::Byte> readNewVecByte;
    readNewVecByte = getNewText.Value();
    auto readNewResult = readNewVecByte.size();

    EXPECT_EQ(readNewResult, 124);

    // Exclude line ending by comparision
    EXPECT_EQ(std::memcmp(newContent.c_str(), readNewVecByte.data(), 124), 0);

    ASSERT_TRUE(fileReadWriteAccessor->IsEof());
}

/// @brief Test scenario 10: ReadBinary is called on a file which contains line end characters
/// 1. Preparation step is done in test FW (Install manifest, create initial files, etc.)
/// 2. Create various buffers of bytes terminated with line end character and write them to the single file
/// 3. Open storage and file
/// 4. Write the buffers into file
/// 5. Sync the buffered data to storage
/// 6. Set cursor to the beginning of the file
/// 7. Read and verify content of the file

TEST_F(fs_read_QT, ReadBinary_EOL)
{
    // 2. Create various buffers of bytes terminated with line end character and write them to the single file
    ara::core::Vector<ara::core::Byte> buffers[] = {
        { Byte(0x1), Byte(0x2), Byte(0x3), Byte(0xa) },
        { Byte(0x11), Byte(0x12), Byte(0x13), Byte(0xd), Byte(0xa) },
        { Byte(0x21), Byte(0x22), Byte(0x23), Byte(0xd) },
        { Byte(0x31), Byte(0x32), Byte(0x33), Byte(0x15) }
    };

    // 3. Open storage and File
    auto fsHdlRes = ara::per::OpenFileStorage(InstanceSpecifier("FS_R_Port1"));
    ASSERT_TRUE(fsHdlRes);

    auto fs = fsHdlRes.Value();

    auto fileReadWriteAccessorRes = fs->OpenFileReadWrite("BinFileWithEOL");
    ASSERT_TRUE(fileReadWriteAccessorRes);

    auto fileReadWriteAccessor = std::move(fileReadWriteAccessorRes).Value();

    // 4. Write buffers into the file
    for (Vector<Byte> buffer : buffers)
    {
        Span<Byte> writeSpanByte(buffer.data(), buffer.size());
        auto writeResult = fileReadWriteAccessor->WriteBinary(writeSpanByte);
        ASSERT_TRUE(writeResult);
    }

    // 5. Sync the buffered data to storage
    auto syncResult = fileReadWriteAccessor->SyncToFile();
    ASSERT_TRUE(syncResult);

    // 6. Set cursor to the beginning of the file
    auto setPositionResult = fileReadWriteAccessor->SetPosition(0);
    ASSERT_TRUE(setPositionResult);

    // 7. Read and verify content of the file
    auto readResult = fileReadWriteAccessor->ReadBinary();
    ASSERT_TRUE(readResult);

    Vector<Byte> readBuffer { readResult.Value() };
    EXPECT_EQ(readBuffer.size(), 17);

    Vector<Byte> expectedBuffer = { Byte(0x1),  Byte(0x2),  Byte(0x3),  Byte(0xa),  Byte(0x11), Byte(0x12),
                                    Byte(0x13), Byte(0xd),  Byte(0xa),  Byte(0x21), Byte(0x22), Byte(0x23),
                                    Byte(0xd),  Byte(0x31), Byte(0x32), Byte(0x33), Byte(0x15) };

    // Compare with expected content
    EXPECT_TRUE(readBuffer == expectedBuffer);
}

int
main(int argc, char** argv)
{
    /* Set env variables for logging parameters */
    setenv("LOGTRACEDEFAULTLOGLEVEL", "info", 1);
    setenv("LOGTRACELOGMODE", "network", 1);
    setenv("LOGTRACEPROCESSDESC", "installation_cfg_preference_QT", 1);
    setenv("LOGTRACEPROCESSID", "IN-I", 1);

    ara::core::Result<void> rt;

    // ara::core::Initialize() SHALL be called before all other ARA APIs,
    // according to the ADAPTIVE AUTOSAR specification.
    rt = ara::core::Initialize();
    if (rt.HasValue() == false)
    {
        ara::core::ErrorCode ec = rt.Error();
        // An error in Initialize is according to specification not
        // recoverable, we are in an undefined state and ARA APIs SHALL not be
        // called.
        std::cerr << "init error: " << ec.Message() << "[" << ec.SupportData() << "]\n";
        return 1;
    }

    ::testing::InitGoogleTest(&argc, argv);
    auto gtest_rt = RUN_ALL_TESTS();

    rt = ara::core::Deinitialize();
    if (rt.HasValue() == false)
    {
        ara::core::ErrorCode ec = rt.Error();
        std::cerr << "deinit error: " << ec.Message() << "[" << ec.SupportData() << "]\n";
        return 1;
    }

    return gtest_rt;
}
