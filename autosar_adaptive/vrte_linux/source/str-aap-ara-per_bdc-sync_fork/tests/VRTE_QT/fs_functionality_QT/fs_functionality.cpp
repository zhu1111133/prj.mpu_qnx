/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "ara/per/file_storage.h"

#include "ara/core/initialization.h"
#include "ara/core/map.h"
#include "ara/core/result.h"
#include "ara/core/string.h"
#include "ara/core/string_view.h"

#include "tests/common/PersistencyElementSetup.h"
#include "tests/common/filesystem.h"

#include <gtest/gtest.h>

#include <cctype>
#include <numeric>
#include <type_traits>

using namespace std;
using namespace ara::per;
using namespace ara::core;

const std::string fileStoragePath("/opt/vrte/share/demo/str-aap-ara-per/dbfiles/fileaccesstest");
const std::string fileStorageUserDataPath("/opt/vrte/share/demo/str-aap-ara-per/dbfiles/fileaccesstest/user_data/");
constexpr auto testfilename("fileaccesstest");

constexpr auto alphabetsRange(26);
constexpr uint32_t blockSize(4096);
constexpr auto memBlockSize((12 * 1024) - 1);
constexpr auto fullSeqLoop(472);
constexpr auto partialSeqLength(15);

typedef enum
{
    PEEK_GET_BYTE = 0,
    PEEK_GET_CHAR,
} readMode;

#define COMMENT_KNOWN_BUGS  // enable this macro to comment known bugs until they are fixed

//---------------------------------------------------------------------------------------------------------------------

class fs_functionality_QT : public ::testing::Test
{
public:
    fs_functionality_QT() : m_fileStoragePhysicalPath(fileStorageUserDataPath), m_fileStoragePortName("File_R_Port")
    { }

    String m_fileStoragePhysicalPath;
    String m_fileStoragePortName;
    SharedHandle<FileStorage> m_fileStorageHdl;

protected:
    void
    SetUp() override
    {
        auto fileStorageRes = OpenFileStorage(ara::core::InstanceSpecifier(m_fileStoragePortName));
        ASSERT_TRUE(fileStorageRes) << fileStorageRes.Error().Message();

        m_fileStorageHdl = fileStorageRes.Value();
    }

    void
    TearDown() override
    { }

    // helper functions for seek test
    bool
    SeekTestAlphabetPatternFiller(ara::per::UniqueHandle<ara::per::ReadWriteAccessor>& file_rw,
                                  std::vector<char>& memBlock)
    {
        // fill with alphabets for the requested range in the file and memory block
        memBlock.resize(memBlockSize);

        // use Store increasing sequence
        std::vector<char> lowerCaseAlphabets;
        lowerCaseAlphabets.resize(alphabetsRange);  // for a to z
        std::iota(lowerCaseAlphabets.begin(), lowerCaseAlphabets.end(), 'a');

        // write the full sequence 472 times
        ara::core::StringView writeStringFullSeq(lowerCaseAlphabets.data(), lowerCaseAlphabets.size());
        for (auto i = 0; i < fullSeqLoop; ++i)
        {
            EXPECT_TRUE(file_rw->WriteText(writeStringFullSeq)) << "Write result failed for loop: " << i;
#ifndef COMMENT_KNOWN_BUGS
            // FIXME: write is not returning bytes written rather the position
            EXPECT_EQ(writeResult, writeStringFullSeq.size())
                << "Written bytes:" << writeResult << " for loop: " << i
                << " is mismatching with expected bytes:" << writeStringFullSeq.size();
#endif
            // fill the memblock with full sequence
            std::copy(lowerCaseAlphabets.begin(), lowerCaseAlphabets.end(), memBlock.begin() + (i * alphabetsRange));
        }

        // write the partial sequence
        ara::core::StringView writeStringPartialSeq(lowerCaseAlphabets.data(), partialSeqLength);
        EXPECT_TRUE(file_rw->WriteText(writeStringPartialSeq));
#ifndef COMMENT_KNOWN_BUGS
        // FIXME: write is not returning bytes written rather the position
        EXPECT_EQ(writeResult, writeSpanPartialSeq.size())
            << "Written bytes:" << writeResult
            << " for last sequence is mismatching with expected bytes:" << writeSpanPartialSeq.size();
#endif
        // fill the memblock with partial sequence
        std::copy(lowerCaseAlphabets.begin(),
                  lowerCaseAlphabets.begin() + partialSeqLength,
                  memBlock.begin() + (fullSeqLoop * alphabetsRange));

        return true;
    }

    void
    SeekPeekWriteHelper(ara::per::UniqueHandle<ara::per::ReadWriteAccessor>& file_rw,
                        const int64_t seekOffset,
                        Origin seekOrigin,
                        uint64_t absPosToCheck,
                        char& dataToCheckAndConv)
    {
        // seek to position 0, check for expected data and write the data in upper case
        file_rw->MovePosition(seekOrigin, seekOffset);
        auto getCharResult = file_rw->GetChar();
        ASSERT_TRUE(getCharResult);
        ASSERT_EQ(getCharResult.Value(), dataToCheckAndConv);
        // get the position
        auto getPosition = file_rw->GetPosition();
        ASSERT_EQ(getPosition, absPosToCheck);
        // write the upper case for the data
        dataToCheckAndConv = static_cast<char>(toupper(dataToCheckAndConv));
        ara::core::String StrToCheckAndConv;
        StrToCheckAndConv = dataToCheckAndConv;
        ASSERT_TRUE(file_rw->WriteText(StrToCheckAndConv));
    }

    void
    InvalidSeekHelper(ara::per::UniqueHandle<ara::per::ReadWriteAccessor>& file_rw,
                      const int64_t seekOffset,
                      Origin seekOrigin)
    {
        // seek to invalid postion
        auto movePositionResult = file_rw->MovePosition(seekOrigin, seekOffset);
        ASSERT_TRUE(movePositionResult);
    }

    void
    InvalidSeekTellHelper(ara::per::UniqueHandle<ara::per::ReadWriteAccessor>& file_rw,
                          const int64_t seekOffset,
                          Origin seekOrigin,
                          uint64_t absPosToCheck)
    {
        // seek to invalid postion, check for failure flag and clear the error flags
        InvalidSeekHelper(file_rw, seekOffset, seekOrigin);

        // get the position
        auto getPosition = file_rw->GetPosition();
        ASSERT_EQ(getPosition, absPosToCheck);
    }

    void
    ReadAndVerifyContent(ara::per::UniqueHandle<ara::per::ReadWriteAccessor>& file_rw,
                         const int64_t seekOffset,
                         Origin seekOrigin,
                         const char* dataToVerify,
                         const size_t sizeToVerify)
    {
        // read the file content and verify

        // seek to the desired position

        file_rw->MovePosition(seekOrigin, seekOffset);
        // read the data
        ara::core::String readString;
        auto readRes = file_rw->ReadText(sizeToVerify);
        ASSERT_TRUE(readRes);
        readString = readRes.Value();

        // verify read data
        ASSERT_EQ(std::memcmp(dataToVerify, readString.c_str(), sizeToVerify), 0) << "Read data is not as expected";
    }

    // helper for create exist delete test
    void
    FilesExistCheckHelper(SharedHandle<FileStorage>& fileStorageHdl,
                          ara::core::Map<const char* const, bool>& fileExistExpectedMap)
    {
        for (auto& fileItem : fileExistExpectedMap)
        {
            auto fileExistsRes = fileStorageHdl->FileExists(fileItem.first);
            EXPECT_TRUE(fileExistsRes) << "FileExists failed for file \"" << fileItem.first << "\"";
            if (fileExistsRes)
            {
                EXPECT_EQ(fileExistsRes.Value(), fileItem.second)
                    << "File \"" << fileItem.first << "\" exist result:" << fileExistsRes.Value()
                    << " not match expected:" << fileItem.second;
            }
        }
    }

    template <typename fileAccessorTypeResult>
    bool
    WriteAlphabetsToFile(fileAccessorTypeResult& fileAccessorResult)
    {
        // use Store increasing sequence
        std::vector<char> lowerCaseAlphabets;
        lowerCaseAlphabets.resize(alphabetsRange);  // for a to z
        std::iota(lowerCaseAlphabets.begin(), lowerCaseAlphabets.end(), 'a');

        // write the full sequence
        ara::core::StringView writeString(lowerCaseAlphabets.data(), lowerCaseAlphabets.size());
        EXPECT_TRUE(fileAccessorResult) << "fileAccessorResult has error";
        if (fileAccessorResult)
        {
            auto fileAccessor = std::move(fileAccessorResult).Value();
            EXPECT_TRUE(fileAccessor->WriteText(writeString)) << "Write result failed";
#ifndef COMMENT_KNOWN_BUGS
            // FIXME: write is not returning bytes written rather the position
            EXPECT_EQ(writeResult, writeString.size())
                << "Written bytes:" << writeResult << " is mismatching with expected bytes:" << writeString.size();
#endif
            // move the fileaccessor which is a unique handle from input
            fileAccessorResult = fileAccessorTypeResult::FromValue(std::move(fileAccessor));
            return true;
        }
        return false;
    }

    template <typename fileAccessorTypeResult>
    bool
    ReadAlphabetsFromFile(fileAccessorTypeResult& fileAccessorResult)
    {
        bool result(false);

        // necessary helpers to read
        std::string expectedData;
        expectedData.resize(alphabetsRange);
        std::iota(expectedData.begin(), expectedData.end(), 'a');

        EXPECT_TRUE(fileAccessorResult) << "fileAccessorResult has error";
        if (fileAccessorResult)
        {
            auto fileAccessor = std::move(fileAccessorResult).Value();
            auto readRes = fileAccessor->ReadText(alphabetsRange);
            ara::core::String readStr("");
            EXPECT_TRUE(readRes) << "read result failed";
            if (readRes)
            {
                readStr = readRes.Value();
            }
            else
            {
                return result;
            }
            // FIXME: eof() is not reached
#ifndef COMMENT_KNOWN_BUGS
            // FIXME: reading till exact content of file but eof() is not set. Clarify with test script and fix the
            // test
            result = fileAccessor->eof();
            EXPECT_TRUE(result) << "eof not reached after read with Accessor";
#endif
            // verify the read data as expected
            result = (readStr.compare(expectedData) == 0);
            EXPECT_TRUE(result) << " read content:\"" << readStr << "\" not matching with \"" << expectedData << "\"";

            // move the fileaccessor which is a unique handle from input
            fileAccessorResult = fileAccessorTypeResult::FromValue(std::move(fileAccessor));
        }

        return result;
    }

    void
    PeekGetHelper(ara::per::UniqueHandle<ara::per::ReadAccessor>& file_r,
                  const uint64_t setPosition,
                  uint8_t charToCheck,
                  readMode readmode_e)
    {
        // Set position
        file_r->SetPosition(setPosition);
        // get position
        auto getPosition = file_r->GetPosition();
        // check before Peek and Get operation,set and get postion is same
        ASSERT_EQ(getPosition, setPosition);
        if (readmode_e == PEEK_GET_BYTE)
        {
            // peek byte without advancing a position
            auto peekResult = file_r->PeekByte();
            // check after peek, current postion is not advanced
            ASSERT_EQ(getPosition, setPosition);
            ASSERT_TRUE(peekResult);
            // read a byte from file and advancing a file position
            auto getResult = file_r->GetByte();
            ASSERT_TRUE(getResult);

            ASSERT_EQ(std::memcmp(&peekResult.Value(), &charToCheck, 1), 0)
                << " content is not as expected.\nObtained get char content:" << static_cast<uint8_t>(peekResult.Value())
                << "\nExpected content:" << charToCheck;

            ASSERT_EQ(std::memcmp(&getResult.Value(), &charToCheck, 1), 0)
                << " content is not as expected.\nObtained get char content:" << static_cast<uint8_t>(getResult.Value())
                << "\nExpected content:" << charToCheck;
        }
        else if (readmode_e == PEEK_GET_CHAR)
        {
            // peek char without advancing a position
            auto peekResult = file_r->PeekChar();
            // check after peek, current postion is not advanced
            ASSERT_EQ(getPosition, setPosition);
            ASSERT_TRUE(peekResult);
            // read the char from file and advancing a file position
            auto getResult = file_r->GetChar();
            ASSERT_TRUE(getResult);
            EXPECT_EQ(peekResult.Value(), charToCheck)
                << " content is not as expected.\nObtained peek char content:" << peekResult.Value()
                << "\nExpected content:" << charToCheck;
            EXPECT_EQ(getResult.Value(), charToCheck)
                << " content is not as expected.\nObtained get char content:" << getResult.Value()
                << "\nExpected content:" << charToCheck;
        }
        else
        {
            ASSERT_TRUE(1) << "INVALID MODE PASSED";
        }
        getPosition = file_r->GetPosition();
        // check after get,the current postion is advanced by one
        ASSERT_EQ(getPosition, setPosition + 1);
    }
};

//-------------------------------------R E A D W R I T E  T E S T ---------------------------------------
//@=>ReadWrite Test - here read ,write, remove ,resourcebusy func are checked
TEST_F(fs_functionality_QT, RWD_read_write)
{
    constexpr auto SIZEOF_PREFIX_FILLER = 1024;
    constexpr auto SIZEOF_DATA = 36;
    ara::core::Byte bufferToWrite[SIZEOF_PREFIX_FILLER + SIZEOF_DATA];
    std::memset(bufferToWrite, 0x1, SIZEOF_PREFIX_FILLER);
    ara::core::String str("\nHello World!\nThis is the last line\n");
    ::memcpy(&bufferToWrite[SIZEOF_PREFIX_FILLER], str.c_str(), SIZEOF_DATA);

    auto testMasterPath = PersistencyElementSetupHelper::ComputePerMasterFilePath(
        (m_fileStoragePhysicalPath + "/" + testfilename).c_str());
    // write the buffer of '1' to the file via write accessor
    {
        auto fileWriteAccessorRes = m_fileStorageHdl->OpenFileWriteOnly(testfilename);
        ASSERT_TRUE(fileWriteAccessorRes);
        auto file_w = std::move(fileWriteAccessorRes).Value();
        ara::core::Span<ara::core::Byte> writeSpanByte1(bufferToWrite, SIZEOF_PREFIX_FILLER);
        ASSERT_TRUE(file_w->WriteBinary(writeSpanByte1));
        ASSERT_TRUE(file_w->SyncToFile());

        // check if the data is written into the file
        ara::core::Byte verifyBuffer[SIZEOF_PREFIX_FILLER];
        std::memset(verifyBuffer, 0, sizeof(verifyBuffer));
        std::ifstream verifyIfs(testMasterPath.c_str(), std::ifstream::in | std::ifstream::binary);
        ASSERT_TRUE(verifyIfs) << "Master path " << testMasterPath.c_str() << " open failed";
        verifyIfs.read(reinterpret_cast<char*>(verifyBuffer), sizeof(verifyBuffer));
        ASSERT_EQ(std::memcmp(&bufferToWrite[0], verifyBuffer, SIZEOF_PREFIX_FILLER), 0)
            << "First " << SIZEOF_PREFIX_FILLER << " bytes is expected to be \'1\' \nverifyBuffer:\n"
            << verifyBuffer;

        ara::core::String stringToWrite("\nHello World!\nThis is the last line\n");
        ASSERT_TRUE(file_w->WriteText(stringToWrite));  // there is no close API, with this sub block the fileaccessor
                                                        // life cycle ends and the data is flushed
    }
    {
        // verify the data is written into file and is as expected
        ara::core::Byte verifyBuffer[sizeof(bufferToWrite)];
        std::memset(verifyBuffer, 0, sizeof(verifyBuffer));
        std::ifstream verifyIfs(testMasterPath.c_str(), std::ifstream::in | std::ifstream::binary);
        ASSERT_TRUE(verifyIfs) << "Master path " << testMasterPath.c_str() << " open failed";
        verifyIfs.read(reinterpret_cast<char*>(verifyBuffer), sizeof(verifyBuffer));
        ASSERT_EQ(std::memcmp(bufferToWrite, verifyBuffer, sizeof(bufferToWrite)), 0) << "File content is not as "
                                                                                         "expected";
    }
    // read the data via readaccessor and compare written data and read data are same
    {
        auto fileReadAccessorRes = m_fileStorageHdl->OpenFileReadOnly(testfilename);
        ASSERT_TRUE(fileReadAccessorRes);
        auto file_r = std::move(fileReadAccessorRes).Value();

        // read the first 1026 bytes
        // read is reading  '\n' at the end of 1025 data values
        uint64_t SIZEOF_READ1 = 1024U;

        auto readRes = file_r->ReadBinary(SIZEOF_READ1);
        ASSERT_TRUE(readRes);

        ara::core::Vector<ara::core::Byte> readVecByte;
        readVecByte = readRes.Value();
        auto readRet1 = readVecByte.size();
        auto pos = file_r->GetPosition();

        EXPECT_EQ(pos, SIZEOF_READ1) << "Expected position is " << SIZEOF_READ1;
        EXPECT_EQ(readRet1, SIZEOF_READ1) << "Expected length is " << SIZEOF_READ1;
        EXPECT_EQ(std::memcmp(&bufferToWrite[0], readVecByte.data(), SIZEOF_READ1), 0)
            << "Read from position 0 of size " << SIZEOF_READ1 << " content is not as expected";

        // read the next 14 bytes
        constexpr auto SIZEOF_READ2 = 14;
        const std::string expectedData2 = "\nHello World!\n";

        ara::core::String readString2;
        auto readRes2 = file_r->ReadText(SIZEOF_READ2);
        ASSERT_TRUE(readRes2);
        readString2 = readRes2.Value();
        auto readRet2 = readString2.length();

        ASSERT_EQ(readRet2, SIZEOF_READ2) << "Expected length is " << SIZEOF_READ2;
        ASSERT_EQ(expectedData2.compare(0, SIZEOF_READ2, readString2.c_str()), 0)
            << "Read from position " << SIZEOF_READ1 << " of size " << SIZEOF_READ2
            << " content is not as expected.\nObtained content:" << readString2
            << "\nExpected content:" << expectedData2;

        // read the next 22 bytes
        constexpr auto SIZEOF_READ3 = 32;
        constexpr auto EXPECTED_READ3_BYTES = 22;
        const std::string expectedData3 = "This is the last line\n";

        ara::core::String readString3;
        auto readRes3 = file_r->ReadText(SIZEOF_READ3);
        ASSERT_TRUE(readRes3);
        readString3 = readRes3.Value();
        auto readRet3 = readString3.length();

        ASSERT_EQ(readRet3, EXPECTED_READ3_BYTES) << "Expected position is " << EXPECTED_READ3_BYTES;
        ASSERT_EQ(expectedData3.compare(0, EXPECTED_READ3_BYTES, readString3.c_str()), 0)
            << "Read from position " << SIZEOF_READ1 + SIZEOF_READ2 << " of size " << EXPECTED_READ3_BYTES
            << " content is not as expected.\nObtained content:" << readString3
            << "\nExpected content:" << expectedData3;
    }
    ASSERT_TRUE(m_fileStorageHdl->DeleteFile(testfilename));
}

/// @brief Read the file until EOF using PeekByte() and GetByte().
///
/// As a test preparation, write ASCII set to a file then open a file and set the file position to the beginning of the
/// file and in a while loop, call the PeekByte()/GetByte() to read the byte at the current location of the file until
/// EOF. Store the byte value of each iteration of PeekByte() and GetByte() into a buffers and compare it with ASCII
/// set.

TEST_F(fs_functionality_QT, peekbyte_getbyte_until_eof)
{
    ara::core::Byte bufferToWrite[128];
    // Preparation of PeekByte()/GetByte() test.Write ASCII set to a file
    {
        static uint8_t bufferAsciiValue[] = {
            0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f,
            0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x1f,
            0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x2e, 0x2f,
            0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3a, 0x3b, 0x3c, 0x3d, 0x3e, 0x3f,
            0x40, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4a, 0x4b, 0x4c, 0x4d, 0x4e, 0x4f,
            0x50, 0x51, 0x52, 0x53, 0x54, 0x55, 0x56, 0x57, 0x58, 0x59, 0x5a, 0x5b, 0x5c, 0x5d, 0x5e, 0x5f,
            0x60, 0x61, 0x62, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68, 0x69, 0x6a, 0x6b, 0x6c, 0x6d, 0x6e, 0x6f,
            0x70, 0x71, 0x72, 0x73, 0x74, 0x75, 0x76, 0x77, 0x78, 0x79, 0x7a, 0x7b, 0x7c, 0x7d, 0x7e, 0x7f
        };
        ::memcpy(&bufferToWrite[0], &bufferAsciiValue[0], 128);  // prepare the byte array
        auto fileWriteAccessorRes = m_fileStorageHdl->OpenFileWriteOnly(testfilename);
        ASSERT_TRUE(fileWriteAccessorRes);
        auto file_w = std::move(fileWriteAccessorRes).Value();
        ara::core::Span<ara::core::Byte> writeSpanByte1(bufferToWrite, 128);
        ASSERT_TRUE(file_w->WriteBinary(writeSpanByte1));
        file_w->SyncToFile();
    }
    // Open the file and read the file until EOF and verify character is successfully read
    {
        auto fileReadAccessorRes = m_fileStorageHdl->OpenFileReadOnly(testfilename);
        ASSERT_TRUE(fileReadAccessorRes);
        auto file_r = std::move(fileReadAccessorRes).Value();
        uint8_t i = 0;
        ara::core::Byte verifyPeekBuffer[128];
        ara::core::Byte verifyGetBuffer[128];
        while (1)
        {
            auto resultPeekByte = file_r->PeekByte();
            auto resultGetByte = file_r->GetByte();
            ASSERT_TRUE(resultPeekByte);
            ASSERT_TRUE(resultGetByte);
            memcpy(&verifyPeekBuffer[i], &resultPeekByte.Value(), 1);
            memcpy(&verifyGetBuffer[i++], &resultGetByte.Value(), 1);
            if (file_r->IsEof())  // break the loop if EOF is reached
            {
                break;
            }
        }
        EXPECT_EQ(std::memcmp(&bufferToWrite[0], &verifyPeekBuffer[0], 128),
                  0)  // until eof all the bytes are read then compare the read and written content
            << " read and written content is not same";
        EXPECT_EQ(std::memcmp(&bufferToWrite[0], &verifyGetBuffer[0], 128),
                  0)  // until eof all the bytes are read then compare the read and written content
            << " read and written content is not same";
    }
    ASSERT_TRUE(m_fileStorageHdl->DeleteFile(testfilename));
}

/// @brief Read the file randomly using PeekByte() and GetByte().
///
/// As a test preparation write ASCII set to a file then open a file and
/// set the file position to different file positions and  call the PeekByte()/GetByte() to read the byte at the current
/// location of the file. and compare it with the written ASCII value.
TEST_F(fs_functionality_QT, getbyte_peekbyte_randomly)
{
    // Preparation of PeekByte() and GetByte() test.write ASCII set to a file
    {
        {
            ara::core::Byte bufferToWrite[128];
            static uint8_t bufferAsciiValue[] = {
                0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f,
                0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x1f,
                0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x2e, 0x2f,
                0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3a, 0x3b, 0x3c, 0x3d, 0x3e, 0x3f,
                0x40, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4a, 0x4b, 0x4c, 0x4d, 0x4e, 0x4f,
                0x50, 0x51, 0x52, 0x53, 0x54, 0x55, 0x56, 0x57, 0x58, 0x59, 0x5a, 0x5b, 0x5c, 0x5d, 0x5e, 0x5f,
                0x60, 0x61, 0x62, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68, 0x69, 0x6a, 0x6b, 0x6c, 0x6d, 0x6e, 0x6f,
                0x70, 0x71, 0x72, 0x73, 0x74, 0x75, 0x76, 0x77, 0x78, 0x79, 0x7a, 0x7b, 0x7c, 0x7d, 0x7e, 0x7f
            };
            ::memcpy(&bufferToWrite[0], &bufferAsciiValue[0], 128);  // prepare the byte array
            auto fileWriteAccessorRes = m_fileStorageHdl->OpenFileWriteOnly(testfilename);
            ASSERT_TRUE(fileWriteAccessorRes);
            auto file_w = std::move(fileWriteAccessorRes).Value();
            ara::core::Span<ara::core::Byte> writeSpanByte1(bufferToWrite, 128);
            ASSERT_TRUE(file_w->WriteBinary(writeSpanByte1));
            file_w->SyncToFile();
        }
        // Open the file and read the file at the random position and verify character is successfully read and file
        // position is set properly afterwards
        {
            auto fileReadAccessorRes = m_fileStorageHdl->OpenFileReadOnly(testfilename);
            ASSERT_TRUE(fileReadAccessorRes);
            auto file_r = std::move(fileReadAccessorRes).Value();
            {
                SCOPED_TRACE("Peek_Get_Char_from_start, read char from position 0 and verify");
                PeekGetHelper(file_r, 0, 0x00, PEEK_GET_BYTE);
            }
            {
                SCOPED_TRACE("Peek_Get_Char_from_start, read char from position 14 and verify");
                PeekGetHelper(file_r, 31, 0x1f, PEEK_GET_BYTE);
            }
            {
                SCOPED_TRACE("Peek_Get_Char_from_start, read char from position 25 and verify");
                PeekGetHelper(file_r, 63, 0x3f, PEEK_GET_BYTE);
            }
            {
                SCOPED_TRACE("Peek_Get_Char_from_start, read char from position 26 and verify");
                PeekGetHelper(file_r, 95, 0x5f, PEEK_GET_BYTE);
            }
            {
                SCOPED_TRACE("Peek_Get_Char_from_start, read char from position 26 and verify");
                PeekGetHelper(file_r, 127, 0x7f, PEEK_GET_BYTE);
            }
        }
    }
    ASSERT_TRUE(m_fileStorageHdl->DeleteFile(testfilename));
}

/// @brief Read the file until EOF using PeekChar() and GetChar().
///
/// As a test preparation write a string "abcdefghijklmnopqrstuvwxyz\n" to a file then open a file and
/// set the file position to the beginning of the file and in a while loop, call the PeekChar()/GetChar() to read the
/// character at the current location of the file until EOF and store the character value of each iteration of
/// PeekChar() and GetChar() into the buffers and compare it with the written string "abcdefghijklmnopqrstuvwxyz\n".
TEST_F(fs_functionality_QT, peekchar_getchar_until_eof)
{
    ara::core::String StrtoWrite = "abcdefghijklmnopqrstuvwxyz\n";
    // preparation of PeekChar() and GetChar() test.write 27 characters to a file
    {
        {
            auto fileWriteAccessorRes = m_fileStorageHdl->OpenFileWriteOnly(testfilename);
            ASSERT_TRUE(fileWriteAccessorRes);
            auto file_w = std::move(fileWriteAccessorRes).Value();
            ASSERT_TRUE(file_w->WriteText(StrtoWrite));
            file_w->SyncToFile();
        }
        // Open the file and read until EOF and verify character is successfully read
        {
            auto fileReadAccessorRes = m_fileStorageHdl->OpenFileReadOnly(testfilename);
            ASSERT_TRUE(fileReadAccessorRes);
            auto file_r = std::move(fileReadAccessorRes).Value();

            ara::core::String stringFromPeekChar;
            ara::core::String stringFromGetChar;

            while (1)
            {
                auto resultPeekChar = file_r->PeekChar();
                auto resultByte = file_r->GetChar();
                ASSERT_TRUE(resultPeekChar);
                stringFromPeekChar += resultPeekChar.Value();
                ASSERT_TRUE(resultByte);
                stringFromGetChar += resultByte.Value();
                if (file_r->IsEof())
                {
                    break;
                }
            }
            ASSERT_EQ(StrtoWrite, stringFromPeekChar);
            ASSERT_EQ(StrtoWrite, stringFromGetChar);
        }
    }
    ASSERT_TRUE(m_fileStorageHdl->DeleteFile(testfilename));
}

TEST_F(fs_functionality_QT, getchar_until_eof)
{
    ara::core::StringView StrtoWrite { "55984a4e-d3ca-4177-8cdb-27e86659bd3b" };
    {
        {
            auto fileWriteAccessorRes = m_fileStorageHdl->OpenFileWriteOnly(testfilename);
            ASSERT_TRUE(fileWriteAccessorRes);
            auto file_w = std::move(fileWriteAccessorRes).Value();

            *file_w << StrtoWrite;
        }
        // Open the file and read until EOF and verify character is successfully read
        {
            auto fileReadAccessorRes = m_fileStorageHdl->OpenFileReadOnly(testfilename);
            ASSERT_TRUE(fileReadAccessorRes);
            auto file_r = std::move(fileReadAccessorRes).Value();

            ara::core::String stringFromGetChar;

            while (!file_r->IsEof())
            {
                auto resultByte = file_r->GetChar();

                if (resultByte) stringFromGetChar += resultByte.Value();
            }

            std::cout << "Input:  " << StrtoWrite << std::endl;
            std::cout << "Output: " << stringFromGetChar << std::endl;

            ASSERT_EQ(StrtoWrite, stringFromGetChar);
        }
    }
    ASSERT_TRUE(m_fileStorageHdl->DeleteFile(testfilename));
}

/// @brief Read the file randomly using PeekChar() and GetChar().
///
/// As a test preparation write a string "abcdefghijklmnopqrstuvwxyz\n" to a file then open a file and
/// set the file position to the beginning of the file and mid of file and last position of file
/// and  call the PeekChar()/GetChar() to read the character at the current location of the file.
/// and compare it with the written character value.
TEST_F(fs_functionality_QT, getchar_peekchar_randomly)
{
    // preparation of PeekChar() and GetChar() test.write 27 characters to a file
    {
        ara::core::String StrtoWrite = "abcdefghijklmnopqrstuvwxyz\n";
        auto fileWriteAccessorRes = m_fileStorageHdl->OpenFileWriteOnly(testfilename);
        ASSERT_TRUE(fileWriteAccessorRes);
        auto file_w = std::move(fileWriteAccessorRes).Value();
        ASSERT_TRUE(file_w->WriteText(StrtoWrite));
        file_w->SyncToFile();
    }
    // Open file and read from diffrent location and verify character is successfully read and File position is set
    // properly afterwards
    {
        auto fileReadAccessorRes = m_fileStorageHdl->OpenFileReadOnly(testfilename);
        ASSERT_TRUE(fileReadAccessorRes);
        auto file_r = std::move(fileReadAccessorRes).Value();

        {
            SCOPED_TRACE("Peek_Get_Char_from_start, read char from position 0 and verify");
            PeekGetHelper(file_r, 0, 'a', PEEK_GET_CHAR);
        }
        {
            SCOPED_TRACE("Peek_Get_Char_from_start, read char from position 14 and verify");
            PeekGetHelper(file_r, 14, 'o', PEEK_GET_CHAR);
        }
        {
            SCOPED_TRACE("Peek_Get_Char_from_start, read char from position 25 and verify");
            PeekGetHelper(file_r, 25, 'z', PEEK_GET_CHAR);
        }
        {
            SCOPED_TRACE("Peek_Get_Char_from_start, read char from position 26 and verify");
            PeekGetHelper(file_r, 26, '\n', PEEK_GET_CHAR);
        }
    }
    ASSERT_TRUE(m_fileStorageHdl->DeleteFile(testfilename));
}

// NOTE: The test case is disabled intentionally, requirement needs to be updated
TEST_F(fs_functionality_QT, RWD_get_pipe)
{
    auto testMasterPath = PersistencyElementSetupHelper::ComputePerMasterFilePath(
        (m_fileStoragePhysicalPath + "/" + testfilename).c_str());
    {
        // open the read write accessor
        auto fileReadWriteAccessorRes = m_fileStorageHdl->OpenFileReadWrite(testfilename);
        ASSERT_TRUE(fileReadWriteAccessorRes);
        auto file_rw = std::move(fileReadWriteAccessorRes).Value();
        // write the data using insertion operator
        *file_rw << "Hello World!\n";
        *file_rw << "This is the last line\n";
        file_rw->SyncToFile();

        // verify the data is written into file and is as expected
        const std::string dataWritten("Hello World!\nThis is the last line\n");
        char verifyBuffer[dataWritten.length() + 1];
        std::memset(verifyBuffer, 0, sizeof(verifyBuffer));
        std::ifstream verifyIfs(testMasterPath.c_str(), std::ifstream::in);
        ASSERT_TRUE(verifyIfs) << "Master path " << testMasterPath.c_str() << " open failed";
        verifyIfs.read(verifyBuffer, sizeof(verifyBuffer) - 1);
        verifyBuffer[sizeof(verifyBuffer) - 1] = '\0';
        std::string verifyData(verifyBuffer);
        ASSERT_EQ(dataWritten.compare(verifyData), 0)
            << "File content:\"" << verifyData << "\" is mismatching with \"" << dataWritten << "\"";

        // seek to the beginning
        file_rw->MovePosition(Origin::kBeginning, 0);

        // Note: If the delimiter is found, it is extracted and discarded (i.e. it is not stored and the next input
        // operation will begin after it). as per https://www.cplusplus.com/reference/string/string/getline/

        // read first time with delimiter to '!', '!' will be discarded by std::ReadLine
        auto getlineRes1 = file_rw->ReadLine('!');
        ASSERT_TRUE(getlineRes1);
        ara::core::String getline1Str = getlineRes1.Value();
        ara::core::String expectedData1("Hello World");
        EXPECT_EQ(expectedData1.compare(getline1Str), 0)
            << "ReadLine content:\"" << getline1Str << "\" is mismatching with \"" << expectedData1 << "\"";

        // read second time a character, should be '\n'
        auto readCharRes = file_rw->GetChar();
        EXPECT_TRUE(readCharRes);

        if (readCharRes)
        {
            auto readChar = readCharRes.Value();
            EXPECT_EQ(readChar, '\n') << "get content:\'" << readChar << "\' mismatching with \\n";
        }

        // read third time till end of content, '\n' will be discarded by Readline
        auto getlineRes2 = file_rw->ReadLine();
        ASSERT_TRUE(getlineRes2);
        ara::core::String getline2Str = getlineRes2.Value();
        ara::core::String expectedData2("This is the last line");
        EXPECT_EQ(expectedData2.compare(getline2Str), 0)
            << "ReadLine content:\"" << getline2Str << "\" is mismatching with \"" << expectedData2 << "\"";
    }
    ASSERT_TRUE(m_fileStorageHdl->DeleteFile(testfilename));
}

// NOTE: The test case is disabled intentionally, more clarification needed (functioning similar to
// fstream), maybe testcase to be reworked after clarification
TEST_F(fs_functionality_QT, DISABLED_Seek_from_start)
{
    // open the read write accessor
    auto fileReadWriteAccessorRes = m_fileStorageHdl->OpenFileReadWrite(testfilename, OpenMode::kTruncate);
    ASSERT_TRUE(fileReadWriteAccessorRes);
    auto file_rw = std::move(fileReadWriteAccessorRes).Value();

    // memBlock to fill
    std::vector<char> memBlock;

    // write the data and memory with alphabet pattern for desired range
    ASSERT_TRUE(SeekTestAlphabetPatternFiller(file_rw, memBlock)) << "Initialization failed";

    // SCOPED_TRACE aggregates the messages which are in same scope, so the curly braces are added to set the scope
    // reference - https://groups.google.com/g/googletestframework/c/8dfRZXRb4Zg
    {
        SCOPED_TRACE("Seek_from_start, initially read file content and verify");
        ReadAndVerifyContent(file_rw, 0, Origin::kBeginning, memBlock.data(), memBlockSize);
    }
    {
        SCOPED_TRACE("Seek_from_start, invalid position -42");
        InvalidSeekTellHelper(file_rw, -42, Origin::kBeginning, 12287);
    }
    {
        SCOPED_TRACE("Seek_from_start, Position 0");
        SeekPeekWriteHelper(file_rw, 0, Origin::kBeginning, 0, memBlock[0]);
    }
    {
        SCOPED_TRACE("Seek_from_start, Position 42");
        SeekPeekWriteHelper(file_rw, 42, Origin::kBeginning, 42, memBlock[42]);
    }
    {
        SCOPED_TRACE("Seek_from_start, Position 568");
        SeekPeekWriteHelper(file_rw, 568, Origin::kBeginning, 568, memBlock[568]);
    }
    {
        SCOPED_TRACE("Seek_from_start, Position 2697");
        SeekPeekWriteHelper(file_rw, 2697, Origin::kBeginning, 2697, memBlock[2697]);
    }
    {
        SCOPED_TRACE("Seek_from_start, Position 4091");
        SeekPeekWriteHelper(file_rw, 4091, Origin::kBeginning, 4091, memBlock[4091]);
    }
    {
        SCOPED_TRACE("Seek_from_start, Position 4092");
        SeekPeekWriteHelper(file_rw, 4092, Origin::kBeginning, 4092, memBlock[4092]);
    }
    {
        SCOPED_TRACE("Seek_from_start, Position 8191");
        SeekPeekWriteHelper(file_rw, 8191, Origin::kBeginning, 8191, memBlock[8191]);
    }
    {
        SCOPED_TRACE("Seek_from_start, Position 8192");
        SeekPeekWriteHelper(file_rw, 8192, Origin::kBeginning, 8192, memBlock[8192]);
    }
    {
        SCOPED_TRACE("Seek_from_start, Position 12286");
        SeekPeekWriteHelper(file_rw, 12286, Origin::kBeginning, 12286, memBlock[12286]);
    }
    {
        SCOPED_TRACE("Seek_from_start, invalid position 12287");
        InvalidSeekHelper(file_rw, 12287, Origin::kBeginning);
    }
    {
        SCOPED_TRACE("Seek_from_start, invalid position 12330");
        InvalidSeekHelper(file_rw, 12330, Origin::kBeginning);
    }
    {
        SCOPED_TRACE("Seek_from_start, finally read file content and verify");
        ReadAndVerifyContent(file_rw, 0, Origin::kBeginning, memBlock.data(), memBlockSize);
    }
}

// NOTE: The test case is disabled intentionally, more clarification needed (functioning similar to
// fstream), maybe testcase to be reworked after clarification
TEST_F(fs_functionality_QT, DISABLED_Seek_from_current)
{
    // open the read write accessor
    auto fileReadWriteAccessorRes = m_fileStorageHdl->OpenFileReadWrite(testfilename, OpenMode::kTruncate);
    ASSERT_TRUE(fileReadWriteAccessorRes);
    auto file_rw = std::move(fileReadWriteAccessorRes).Value();

    std::vector<char> memBlock;

    // write the data and memory with alphabet pattern for desired range
    ASSERT_TRUE(SeekTestAlphabetPatternFiller(file_rw, memBlock)) << "Initialization failed";

    // SCOPED_TRACE aggregates the messages which are in same scope, so the curly braces are added to set the scope
    // reference - https://groups.google.com/g/googletestframework/c/8dfRZXRb4Zg
    {
        SCOPED_TRACE("Seek_from_current, initially read file content and verify");
        ReadAndVerifyContent(file_rw, 0, Origin::kBeginning, memBlock.data(), memBlockSize);
    }
    {
        SCOPED_TRACE("Seek_from_current, Position 3939");
        SeekPeekWriteHelper(file_rw, 3939, Origin::kBeginning, 3939, memBlock[3939]);
    }
    {
        SCOPED_TRACE("Seek_from_current, Position 2659");
        SeekPeekWriteHelper(file_rw, -1281, Origin::kCurrent, 2659, memBlock[2659]);
    }
    {
        SCOPED_TRACE("Seek_from_current, Position 6901");
        SeekPeekWriteHelper(file_rw, 4241, Origin::kCurrent, 6901, memBlock[6901]);
    }
    {
        SCOPED_TRACE("Seek_from_current, Position 768");
        SeekPeekWriteHelper(file_rw, -6134, Origin::kCurrent, 768, memBlock[768]);
    }
    {
        SCOPED_TRACE("Seek_from_current, invalid position -8");
        InvalidSeekTellHelper(file_rw, -777, Origin::kCurrent, 768);
    }
    {
        SCOPED_TRACE("Seek_from_current, Position 6144");
        SeekPeekWriteHelper(file_rw, 5375, Origin::kCurrent, 6144, memBlock[6144]);
    }
    {
        SCOPED_TRACE("Seek_from_current, invalid position 12330");
        InvalidSeekTellHelper(file_rw, 6185, Origin::kCurrent, 6144);
    }
    {
        SCOPED_TRACE("Seek_from_current, Position 10430");
        SeekPeekWriteHelper(file_rw, 4285, Origin::kCurrent, 10430, memBlock[10430]);
    }
    {
        SCOPED_TRACE("Seek_from_current, finally read file content and verify");
        ReadAndVerifyContent(file_rw, 0, Origin::kBeginning, memBlock.data(), memBlockSize);
    }
}

// NOTE: The test case is disabled intentionally, more clarification needed (functioning similar to
// fstream), maybe testcase to be reworked after clarification
TEST_F(fs_functionality_QT, DISABLED_Seek_from_end)
{
    // open the read write accessor
    auto fileReadWriteAccessorRes = m_fileStorageHdl->OpenFileReadWrite(testfilename, OpenMode::kTruncate);
    ASSERT_TRUE(fileReadWriteAccessorRes);
    auto file_rw = std::move(fileReadWriteAccessorRes).Value();

    std::vector<char> memBlock;

    // write the data and memory with alphabet pattern for desired range
    ASSERT_TRUE(SeekTestAlphabetPatternFiller(file_rw, memBlock)) << "Initialization failed";

    // SCOPED_TRACE aggregates the messages which are in same scope, so the curly braces are added to set the scope
    // reference - https://groups.google.com/g/googletestframework/c/8dfRZXRb4Zg
    {
        SCOPED_TRACE("Seek_from_end, initially read file content and verify");
        ReadAndVerifyContent(file_rw, 0, Origin::kBeginning, memBlock.data(), memBlockSize);
    }
    {
        SCOPED_TRACE("Seek_from_end, invalid position 12329");
        InvalidSeekTellHelper(file_rw, 42, Origin::kEnd, 12287);
    }
    {
        SCOPED_TRACE("Seek_from_end, Position 12287");
        SeekPeekWriteHelper(file_rw, 0, Origin::kEnd, 12287, memBlock[12287]);
    }
    {
        SCOPED_TRACE("Seek_from_end, Position 12245");
        SeekPeekWriteHelper(file_rw, -42, Origin::kEnd, 12245, memBlock[12245]);
    }
    {
        SCOPED_TRACE("Seek_from_end, Position 11719");
        SeekPeekWriteHelper(file_rw, -568, Origin::kEnd, 11719, memBlock[11719]);
    }
    {
        SCOPED_TRACE("Seek_from_end, Position 9590");
        SeekPeekWriteHelper(file_rw, -2697, Origin::kEnd, 9590, memBlock[9590]);
    }
    {
        SCOPED_TRACE("Seek_from_end, Position 8196");
        SeekPeekWriteHelper(file_rw, -4091, Origin::kEnd, 8196, memBlock[8196]);
    }
    {
        SCOPED_TRACE("Seek_from_end, Position 8195");
        SeekPeekWriteHelper(file_rw, -4092, Origin::kEnd, 8195, memBlock[8195]);
    }
    {
        SCOPED_TRACE("Seek_from_end, Position 4096");
        SeekPeekWriteHelper(file_rw, -8191, Origin::kEnd, 4096, memBlock[4096]);
    }
    {
        SCOPED_TRACE("Seek_from_end, Position 4095");
        SeekPeekWriteHelper(file_rw, -8192, Origin::kEnd, 4095, memBlock[4095]);
    }
    {
        SCOPED_TRACE("Seek_from_end, Position 0");
        SeekPeekWriteHelper(file_rw, -12287, Origin::kEnd, 0, memBlock[0]);
    }
    {
        SCOPED_TRACE("Seek_from_end, invalid position -1");
        InvalidSeekTellHelper(file_rw, -12288, Origin::kEnd, 0);
    }
    {
        SCOPED_TRACE("Seek_from_end, invalid position -43");
        InvalidSeekTellHelper(file_rw, -12330, Origin::kEnd, 0);
    }
    {
        SCOPED_TRACE("Seek_from_end, finally read file content and verify");
        ReadAndVerifyContent(file_rw, 0, Origin::kBeginning, memBlock.data(), memBlockSize);
    }
}

// NOTE: The test case is disabled intentionally, bug identified and defect created
TEST_F(fs_functionality_QT, DISABLED_Create_Exists_Delete)
{
    const auto fileA_name("fileA");
    const auto fileB_name("fileB");
    const auto fileC_name("fileC");
    const auto fileD_name("fileD");
    const auto fileE_name("fileE");

    // try opening fileA as read only
    auto fileA_OpenRes = m_fileStorageHdl->OpenFileReadOnly(fileA_name);
    EXPECT_FALSE(fileA_OpenRes) << "Able to open \"" << fileA_name << "\"";
    if (!fileA_OpenRes)
    {
        EXPECT_EQ(fileA_OpenRes.Error(), ara::per::PerErrc::kFileNotFound)
            << "\"" << fileA_name << "\" returned incorrect error code";
    }

    {
        // create files B, C & D in scope so the file is closed

        // create files B & C as OpenFileWriteOnly
        auto fileB_OpenRes = m_fileStorageHdl->OpenFileWriteOnly(fileB_name);
        EXPECT_TRUE(fileB_OpenRes) << "Unable to open \"" << fileB_name << "\", with error: \""
                                   << fileB_OpenRes.Error().Message() << "\"";

        auto fileC_OpenRes = m_fileStorageHdl->OpenFileWriteOnly(fileC_name);
        EXPECT_TRUE(fileC_OpenRes) << "Unable to open \"" << fileC_name << "\", with error: \""
                                   << fileC_OpenRes.Error().Message() << "\"";

        // create files D as OpenFileReadWrite
        auto fileD_OpenRes = m_fileStorageHdl->OpenFileReadWrite(fileD_name, OpenMode::kTruncate);
        EXPECT_TRUE(fileD_OpenRes) << "Unable to open \"" << fileD_name << "\", with error: \""
                                   << fileD_OpenRes.Error().Message() << "\"";
    }

    // create files E as OpenFileReadWrite
    auto fileE_OpenRes = m_fileStorageHdl->OpenFileReadWrite(fileE_name, OpenMode::kTruncate);
    EXPECT_TRUE(fileE_OpenRes) << "Unable to open \"" << fileE_name << "\", with error: \""
                               << fileE_OpenRes.Error().Message() << "\"";

    // check that A does not exist and B, C, D & E files exists
    ara::core::Map<const char* const, bool> fileExistExpectedMap = {
        {fileA_name, false},
        {fileB_name,  true},
        {fileC_name,  true},
        {fileD_name,  true},
        {fileE_name,  true}
    };

    // check for existing after creation
    {
        SCOPED_TRACE("Create_Exists_Delete, check file exist after creation");
        FilesExistCheckHelper(m_fileStorageHdl, fileExistExpectedMap);
    }

    // delete file B & D successfully
    EXPECT_TRUE(m_fileStorageHdl->DeleteFile(fileB_name)) << "Unable to delete file\"" << fileB_name << "\"";
    fileExistExpectedMap[fileB_name] = false;  // update the expected exist result
    EXPECT_TRUE(m_fileStorageHdl->DeleteFile(fileD_name)) << "Unable to delete file\"" << fileD_name << "\"";
    fileExistExpectedMap[fileD_name] = false;  // update the expected exist result

    // try to delete file E, should return resource busy error since it is open
    auto fileE_DeleteRes = m_fileStorageHdl->DeleteFile(fileE_name);
    EXPECT_FALSE(fileE_DeleteRes) << "Able to delete file\"" << fileE_name << "\"";
    if (!fileE_DeleteRes)
    {
        EXPECT_EQ(fileE_DeleteRes.Error(), ara::per::PerErrc::kResourceBusy)
            << "Deletion of \"" << fileE_name << "\", returns incorrect error: \"" << fileE_DeleteRes.Error().Message()
            << "\"";
    }

    // check for existing files after deletion
    {
        SCOPED_TRACE("Create_Exists_Delete, check file exist after deletion");
        FilesExistCheckHelper(m_fileStorageHdl, fileExistExpectedMap);
    }
}

// FIXME:
// 1. Read_from_WriteOnly, written as per test spec. If read() is called first then ReadLine(), both the operation can
//    get the data
// 2. Read_from_WriteOnly_extended, noticed a unique problem while testing. If ReadLine() is called first then read(),
//    ReadLine gets the data but not read
// NOTE: Both the test cases are disabled intentionally, bug identified and defect created
TEST_F(fs_functionality_QT, DISABLED_Read_from_WriteOnly)
{
    // create a file if not exist or truncate it if exist
    auto fileWriteAccessorRes = m_fileStorageHdl->OpenFileWriteOnly(testfilename);
    ASSERT_TRUE(WriteAlphabetsToFile(fileWriteAccessorRes)) << "Unable to write data into file";
    auto file_w = std::move(fileWriteAccessorRes).Value();
    file_w->SyncToFile();

    // create necessary helpers
    std::string expectedData;
    expectedData.resize(alphabetsRange);
    std::iota(expectedData.begin(), expectedData.end(), 'a');
    char readBuffer[alphabetsRange];
    ara::core::Span<char> readSpan(readBuffer, sizeof(readBuffer));

    // try reading with read
    std::memset(readBuffer, 0, sizeof(readBuffer));

    file_w->MovePosition(Origin::kBeginning, 0);

    ara::core::String readString;
    auto readRes = file_w->ReadText(alphabetsRange);
    ASSERT_TRUE(readRes);
    readString = readRes.Value();

    // EXPECT_EQ(readString.find_first_of(expectedData), string::npos)
    //  << "read content:\"" << readString << "\" matches partially or completely with \"" << expectedData << "\"";

    // try reading with ReadLine
    file_w->MovePosition(Origin::kBeginning, 0);
    auto ResultReadLine = file_w->ReadLine();
    ASSERT_FALSE(ResultReadLine);
    // Fetch ara::core::String from ara::core::Result object
    std::string getlineStr(ResultReadLine.Value().c_str());
    EXPECT_EQ(getlineStr.find_first_of(expectedData), string::npos)
        << "ReadLine content:\"" << getlineStr << "\" matches partially or completely with \"" << expectedData << "\"";
}

TEST_F(fs_functionality_QT, DISABLED_Read_from_WriteOnly_extended)
{
    // create a file if not exist or truncate it if exist
    auto fileWriteAccessorRes = m_fileStorageHdl->OpenFileWriteOnly(testfilename);
    ASSERT_TRUE(WriteAlphabetsToFile(fileWriteAccessorRes)) << "Unable to write data into file";
    auto file_w = std::move(fileWriteAccessorRes).Value();
    file_w->SyncToFile();

    // create necessary helpers
    std::string expectedData;
    expectedData.resize(alphabetsRange);
    std::iota(expectedData.begin(), expectedData.end(), 'a');
    char readBuffer[alphabetsRange];
    ara::core::Span<char> readSpan(readBuffer, sizeof(readBuffer));

    // try reading with ReadLine
    file_w->MovePosition(Origin::kBeginning, 0);
    auto resultReadLine = file_w->ReadLine();
    ASSERT_FALSE(resultReadLine);
    std::string getlineStr(resultReadLine.Value().c_str());
    EXPECT_EQ(getlineStr.find_first_of(getlineStr), string::npos)
        << "ReadLine content:\"" << getlineStr << "\" matches partially or completely with \"" << expectedData << "\"";

    // try reading with read
    std::memset(readBuffer, 0, sizeof(readBuffer));

    file_w->MovePosition(Origin::kBeginning, 0);

    ara::core::String readString;
    auto readRes = file_w->ReadText(alphabetsRange);
    ASSERT_TRUE(readRes);
    readString = readRes.Value();

    // EXPECT_EQ(readString.find_first_of(expectedData), string::npos)
    //  << "read content:\"" << readString << "\" matches partially or completely with \"" << expectedData << "\"";
}

// The below macro to uncomment performing write operation on read only file, the compilation is expected to fail
//#define UNCOMMENT_READONLY_WRITE_OPERATION
// SFINAE (Substitution Failure Is Not An Error) tests to check if member function of interest is defined or not

template <typename T>
struct has_write
{
    template <typename U>
    static constexpr decltype(&U::WriteText, bool())
    test(int)
    {
        return true;
    }

    template <typename U>
    static constexpr bool
    test(...)
    {
        return false;
    }

    static constexpr bool value = test<T>(int());
};

template <typename T>
constexpr bool has_write<T>::value;

template <typename, typename T>
struct has_insertion_operator
{
    static_assert(std::integral_constant<T, false>::value, "Second template parameter needs to be of function type.");
};

template <typename C, typename Ret, typename... Args>
struct has_insertion_operator<C, Ret(Args...)>
{
private:
    template <typename T>
    static constexpr auto
    check(T*) -> typename std::is_same<decltype(std::declval<T>().operator<<(std::declval<Args>()...)), Ret>::type;

    template <typename>
    static constexpr std::false_type
    check(...);

    typedef decltype(check<C>(0)) type;

public:
    static constexpr bool value = type::value;
};

TEST_F(fs_functionality_QT, Write_to_ReadOnly)
{
    {
        // create a file if not exist
        auto fileWriteAccessorRes = m_fileStorageHdl->OpenFileWriteOnly(testfilename);
        ASSERT_TRUE(fileWriteAccessorRes) << "Unable to create / truncate a file";
    }

    auto fileReadAccessorRes = m_fileStorageHdl->OpenFileReadOnly(testfilename);
    ASSERT_TRUE(fileReadAccessorRes) << "Unable to reopen in read only mode";
    auto file_r = std::move(fileReadAccessorRes).Value();

#ifdef UNCOMMENT_READONLY_WRITE_OPERATION
    // create necessary helpers
    std::vector<char> dataToWrite;
    dataToWrite.resize(alphabetsRange);  // for a to z
    std::iota(dataToWrite.begin(), dataToWrite.end(), 'a');
    ara::core::Span<char> writeSpan(dataToWrite.data(), dataToWrite.size());

    // try writing with <<
    (*file_r) << ara::core::StringView(dataToWrite.data(), dataToWrite.size());

    // try reading with read
    file_r->WriteText(ara::core::StringView(dataToWrite.data(), dataToWrite.size()));
#else
    std::cout << "Testing write operation on ReadOnly was causing compilation error.\nTo retest enable the macro "
                 "UNCOMMENT_READONLY_WRITE_OPERATION"
              << std::endl;
#endif

    EXPECT_FALSE(has_write<ara::per::ReadAccessor>::value) << "ReadAccessor has write() member function";
    EXPECT_TRUE(has_write<ara::per::ReadWriteAccessor>::value) << "ReadWriteAccessor does not have write() member "
                                                                  "function";
    bool memberFunctionDetected;
    memberFunctionDetected =
        has_insertion_operator<ara::per::ReadAccessor, ara::per::ReadAccessor&(ara::core::StringView string)>::value;
    EXPECT_FALSE(memberFunctionDetected) << "ReadAccessor has ReadAccessor& operator<<(ara::core::StringView string) "
                                            "member function";
    memberFunctionDetected =
        has_insertion_operator<ara::per::ReadWriteAccessor, ara::per::ReadWriteAccessor&(ara::core::StringView string)>::value;
    EXPECT_TRUE(memberFunctionDetected)

        << "ReadWriteAccessor does not have ReadWriteAccessor& operator<<(ara::core::StringView string) member "
           "function";
}

TEST_F(fs_functionality_QT, multi_open_close)
{
    {
        // create a file
        auto fileReadWriteAccessorRes = m_fileStorageHdl->OpenFileReadWrite(testfilename, OpenMode::kTruncate);
        ASSERT_TRUE(WriteAlphabetsToFile(fileReadWriteAccessorRes)) << "Unable to write data into file";
    }

    bool toggle;
    // first loop - Open the file and write data for 254 times
    toggle = true;
    for (auto i = 1; i <= 254; ++i)
    {
        if (toggle)
        {
            auto fileAccessorRes = std::move(m_fileStorageHdl->OpenFileReadWrite(testfilename));
            EXPECT_TRUE(WriteAlphabetsToFile(fileAccessorRes))
                << "Unable to write data  in loop:" << i << " using OpenFileReadWrite() API";
        }
        else
        {
            auto fileAccessorRes = std::move(m_fileStorageHdl->OpenFileWriteOnly(testfilename));
            EXPECT_TRUE(WriteAlphabetsToFile(fileAccessorRes))
                << "Unable to write data  in loop:" << i << " using OpenFileWriteOnly() API";
        }

        // toggle after 3 loop
        toggle = (i % 3) ? toggle : (!toggle);
    }

    // second loop - Open the file and read data for 255 times
    toggle = true;
    // create necessary helpers to verify
    std::string expectedData;
    expectedData.resize(alphabetsRange);
    std::iota(expectedData.begin(), expectedData.end(), 'a');
    for (auto i = 1; i <= 255; ++i)
    {
        if (toggle)
        {
            auto fileAccessorRes = std::move(m_fileStorageHdl->OpenFileReadWrite(testfilename));
            EXPECT_TRUE(ReadAlphabetsFromFile(fileAccessorRes))
                << "failed to open file and read data in loop:" << i << " using OpenFileReadWrite() API";
        }
        else
        {
            auto fileAccessorRes = std::move(m_fileStorageHdl->OpenFileReadOnly(testfilename));
            EXPECT_TRUE(ReadAlphabetsFromFile(fileAccessorRes))
                << "failed to open file and read data in loop:" << i << " using OpenFileReadOnly() API";
        }

        // toggle after 3 loop
        toggle = (i % 3) ? toggle : (!toggle);
    }
}

TEST_F(fs_functionality_QT, write_binary_zero_bytes)
{
    auto testMasterPath = PersistencyElementSetupHelper::ComputePerMasterFilePath(
        (m_fileStoragePhysicalPath + "/" + testfilename).c_str());

    // Initially write data to file
    auto fileWriteAccessorRes = m_fileStorageHdl->OpenFileWriteOnly(testfilename);
    ASSERT_TRUE(fileWriteAccessorRes);
    auto file_w = std::move(fileWriteAccessorRes).Value();

    ara::core::Byte bufferToWrite[] = {
        ara::core::Byte(0x11), ara::core::Byte(0x22), ara::core::Byte(0x33), ara::core::Byte(0x44), ara::core::Byte(0x55)
    };
    ara::core::Span<ara::core::Byte> writeSpanByte1(bufferToWrite, sizeof(bufferToWrite) / sizeof(bufferToWrite[0]));
    ASSERT_TRUE(file_w->WriteBinary(writeSpanByte1));
    ASSERT_TRUE(file_w->SyncToFile());

    // read the physical file and check if it is as expected
    auto contents1 = BinaryHelper::ReadFromFile(testMasterPath);
    std::vector<char> expectedContents = { 0x11, 0x22, 0x33, 0x44, 0x55 };
    ASSERT_TRUE(contents1 == expectedContents) << "Expected contents not present on first write";

    // now write a zero byte
    ara::core::Span<ara::core::Byte> writeSpanByte2(bufferToWrite, std::size_t(0));
    ASSERT_TRUE(file_w->WriteBinary(writeSpanByte2));
    ASSERT_TRUE(file_w->SyncToFile());

    // read the physical file and check that there is no change
    auto contents2 = BinaryHelper::ReadFromFile(testMasterPath);
    ASSERT_TRUE(contents2 == expectedContents) << "Expected contents not present on zero byte write with valid pointer";

    // now write a zero byte but with null pointer and size zero
    ara::core::Span<ara::core::Byte> writeSpanByte3(nullptr, std::size_t(0));
    ASSERT_TRUE(file_w->WriteBinary(writeSpanByte3));
    ASSERT_TRUE(file_w->SyncToFile());

    // read the physical file and check that there is no change
    auto contents3 = BinaryHelper::ReadFromFile(testMasterPath);
    ASSERT_TRUE(contents3 == expectedContents) << "Expected contents not present on zero byte write with null pointer";

    // now write a zero byte but with null pointer and a size greater than zero
    ara::core::Span<ara::core::Byte> writeSpanByte4(nullptr, std::size_t(10));
    ASSERT_FALSE(file_w->WriteBinary(writeSpanByte4));
}

int
main(int argc, char** argv)
{
    ara::core::Result<void> rt;

    // Set env variables for logging parameters
    setenv("LOGTRACEDEFAULTLOGLEVEL", "verbose", 1);
    setenv("LOGTRACELOGMODE", "network", 1);
    setenv("LOGTRACEPROCESSDESC", "fs_functionality_QT", 1);
    setenv("LOGTRACEPROCESSID", "TEST", 1);

    // ara::core::Initialize() SHALL be called before all other ARA APIs,
    // according to the ADAPTIVE AUTOSAR specification.
    rt = ara::core::Initialize();
    if (!rt)
    {
        ara::core::ErrorCode ec = rt.Error();
        // An error in Initialize is according to specification not
        // recoverable, we are in an undefined state and ARA APIs SHALL not be
        // called.
        std::cerr << "init error: " << ec.Message() << "[" << ec.SupportData() << "]\n";
        return 1;
    }

    Filesystem::DeleteFolder(fileStoragePath);

    testing::InitGoogleTest(&argc, argv);
    int result = RUN_ALL_TESTS();

    rt = ara::core::Deinitialize();
    if (!rt)
    {
        ara::core::ErrorCode ec = rt.Error();
        std::cerr << "deinit error: " << ec.Message() << "[" << ec.SupportData() << "]\n";
        return 1;
    }

    return result;
}
