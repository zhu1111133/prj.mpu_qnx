/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "ara/per/file_storage.h"

#include "ara/core/initialization.h"
#include "ara/core/result.h"
#include "ara/core/string.h"
#include "ara/core/string_view.h"

#include "tests/common/PersistencyElementSetup.h"
#include "tests/common/filesystem.h"

#include <gtest/gtest.h>

#include <cctype>
#include <numeric>

using namespace std;
using namespace ara::per;
using namespace ara::core;

const std::string filestoragePhysicalPath = "/opt/vrte/apps/fs_random_access/per/fs_01";
const std::string randomAccessAlphabetsTestStr = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
const std::string randomAccessNumeralsTestStr = "0123456789";
const std::string randomAccessSpecialCharTestStr = "!\"#$%&'()*";
const std::string randomAccessSingleBlockTestFinalStr = "ABCDEFGHIJ01234PQRST56789Z!\"#$%&'()*";
const std::string randomAccessDoubleBlkWalkTestFinalStr = "9876543210ZYXWVUTSRQPONMLKJIHGFEDCBA";

constexpr uint32_t MAX_STRING = 4096;
constexpr auto DOUBLE_BLK_SIZE = 2 * MAX_STRING;

//---------------------------------------------------------------------------------------------------------------------

class fs_randomaccess_CT : public ::testing::Test
{
public:
    fs_randomaccess_CT()
        : folder_(filestoragePhysicalPath)
        , FactoryShortname("FS_01")
        , singleblockfile("filerandomaccess-singleblk.txt")
        , doubleblockfile("filerandomaccess-doubleblk.txt")
        , helperbuffer(3 * MAX_STRING, 0)
    {
        singleblockPhysicalPath = std::string(filestoragePhysicalPath.c_str()) + "/user_data/" +
                                  std::string(singleblockfile.c_str()) + "/master";
        doubleblockPhysicalPath = std::string(filestoragePhysicalPath.c_str()) + "/user_data/" +
                                  std::string(doubleblockfile.c_str()) + "/master";
    }

    String folder_;
    StringView FactoryShortname;
    SharedHandle<FileStorage> fileStorageHdl;
    String singleblockfile;
    std::string singleblockPhysicalPath;
    String doubleblockfile;
    std::string doubleblockPhysicalPath;
    ara::core::String helperbuffer;

protected:
    void
    SetUp() override
    {
        // clear up the buffer
        for (auto it = helperbuffer.begin(); it != helperbuffer.end(); ++it)
        {
            *it = '\0';
        }

        auto fileStorageRes = OpenFileStorage(ara::core::InstanceSpecifier(FactoryShortname));
        ASSERT_TRUE(fileStorageRes) << fileStorageRes.Error().Message();

        fileStorageHdl = fileStorageRes.Value();
    }

    void
    TearDown() override
    { }
};

//-------------------------------------R A N D O M  A C C E S S  T E S T ---------------------------------------
//@=>Fs RandomAccess Test
// here the tests for random access with seek and tell across write and read operation are checked
// within a single block and multiple blocks to check the data integrity and transition mechanism across blocks
// the file size is often monitored such that the there is no unexpected growth or trim to the file

TEST_F(fs_randomaccess_CT, RandomAccessSingleBlockReadWrites)
{

    // +---------------------------------------------------+
    // |                    SINGLE BLOCK                   |
    // +---+---+---+-----+---+---+-----+---+-----+---+-----+
    // | A | B | C |  .  | . | . |  .  | . |  X  | Y | [Z] | write some bytes not exceeding block size
    // +---+---+---+-----+---+---+-----+---+-----+---+-----+
    // | A | B | C | [.] | . | . |  .  | . |  X  | Y |  Z  | seek to intermediate position (say M)
    // +---+---+---+-----+---+---+-----+---+-----+---+-----+
    // | A | B | C |  -  | - | - | [.] | . |  X  | Y |  Z  | write few bytes (say N), the pointer to be moves to M +N
    // +---+---+---+-----+---+---+-----+---+-----+---+-----+
    // | A | B | C |  -  | - | - |  .  | . | [X] | Y |  Z  | next read should get from M + N position
    // +---+---+---+-----+---+---+-----+---+-----+---+-----+

    // write the data and seek back to position
    // alternate between write and read and check if the operation are correctly updating from the global position
    // and the seek and tell are not working as individual positions
    uint64_t testIter = 0;
    const uint64_t testChunk = 5U;
    intmax_t fileSize = 0;
    {
        {
            auto fileAccessorRes = fileStorageHdl->OpenFileReadWrite(singleblockfile);
            ASSERT_TRUE(fileAccessorRes);
            auto fileAccessorHdl = std::move(fileAccessorRes).Value();
            ASSERT_TRUE(fileAccessorHdl->WriteText(randomAccessAlphabetsTestStr));
        }

        // first chunk is seek
        testIter += testChunk;
        auto fileAccessorRes = fileStorageHdl->OpenFileReadWrite(singleblockfile);
        ASSERT_TRUE(fileAccessorRes);
        auto fileAccessorHdl = std::move(fileAccessorRes).Value();
        fileAccessorHdl->MovePosition(Origin::kBeginning, static_cast<int64_t>(testIter));
        auto curPos = fileAccessorHdl->GetPosition();

        ASSERT_EQ(curPos, testIter);
        uint64_t writeSrcPos = 0;
        // alternatively read existing (alphabets) chunk then overwrite with numerals chunk
        while (((testIter + (2 * testChunk)) <= (randomAccessAlphabetsTestStr.length())) &&
               (writeSrcPos <= (randomAccessNumeralsTestStr.length())))
        {

            ara::core::String readString;
            auto readRes = fileAccessorHdl->ReadText(testChunk);
            ASSERT_TRUE(readRes) << readRes.Error().Message();
            readString = readRes.Value();

            std::string cmpStr = randomAccessAlphabetsTestStr.substr(curPos, testChunk);
            ASSERT_EQ(readString.compare(cmpStr), 0)
                << "read data:\"" << readString << "\" mismatch with:\"" << cmpStr << "\"";
            testIter += testChunk;
            curPos = fileAccessorHdl->GetPosition();
            ASSERT_EQ(curPos, testIter);

            // overwrite the second chunk with numerical test string
            StringView writeStr = randomAccessNumeralsTestStr.substr(writeSrcPos, testChunk).c_str();
            *fileAccessorHdl << writeStr;
            testIter += testChunk;
            writeSrcPos += testChunk;
            curPos = fileAccessorHdl->GetPosition();
            ASSERT_EQ(curPos, testIter);
        }

        // read the last chars, do not over read which cause an end of line
        // then the position is -1 causing nothing to write on destructor
        // TODO: discuss on how the functioning is in these cases and fix cstreambuffer if needed
        while (testIter < (randomAccessAlphabetsTestStr.length()))
        {
            auto lastCharResult = fileAccessorHdl->GetChar();
            ASSERT_TRUE(lastCharResult) << lastCharResult.Error().Message();
            char lastChar = lastCharResult.Value();
            char cmpChar = randomAccessAlphabetsTestStr[testIter];
            ASSERT_TRUE(cmpChar == lastChar) << "read char:\"" << lastChar << "\" mismatch with:\"" << cmpChar << "\"";
            testIter++;
            curPos = fileAccessorHdl->GetPosition();
            ASSERT_EQ(curPos, testIter);
        }
    }
    fileSize = Filesystem::FileSize(singleblockPhysicalPath);
    ASSERT_EQ(fileSize, randomAccessAlphabetsTestStr.length());
    // read back from exact contents of file, to check if write to file is correct
    {
        auto fileAccessorRes = fileStorageHdl->OpenFileReadWrite(singleblockfile);
        ASSERT_TRUE(fileAccessorRes);
        auto fileAccessorHdl = std::move(fileAccessorRes).Value();

        std::string cmpStr = randomAccessSingleBlockTestFinalStr.substr(0, testIter);
        ara::core::String readString;
        auto readRes = fileAccessorHdl->ReadText(cmpStr.length());
        ASSERT_TRUE(readRes) << readRes.Error().Message();
        readString = readRes.Value();

        // std::string readStr = readBuff;
        ASSERT_EQ(readString.compare(cmpStr), 0)
            << "read data:\"" << readString << "\" mismatch with:\"" << cmpStr << "\"";
    }

    // reopen the file write the data and seek back to position
    // even though the seekback is not to end of file when the file is closed the entire write data in buffer should be
    // reflected correctly
    {
        auto fileAccessorRes = fileStorageHdl->OpenFileReadWrite(singleblockfile);
        ASSERT_TRUE(fileAccessorRes);
        auto fileAccessorHdl = std::move(fileAccessorRes).Value();

        // to replace with kEnd once supported
        auto movePositionResult = fileAccessorHdl->MovePosition(Origin::kBeginning, testIter);
        ASSERT_TRUE(movePositionResult);
        auto pos = fileAccessorHdl->GetPosition();
        ASSERT_EQ(pos, testIter);
        *fileAccessorHdl << StringView(randomAccessSpecialCharTestStr.c_str());
        testIter += static_cast<int32_t>(randomAccessSpecialCharTestStr.length());
        pos = fileAccessorHdl->GetPosition();
        ASSERT_EQ(pos, testIter);
        auto seekpos = testIter - randomAccessSpecialCharTestStr.length();
        movePositionResult = fileAccessorHdl->MovePosition(Origin::kBeginning, seekpos);
        ASSERT_TRUE(movePositionResult);
        pos = fileAccessorHdl->GetPosition();
        ASSERT_EQ(pos, seekpos);

        std::string cmpStr = randomAccessSpecialCharTestStr.substr(0, testChunk);

        ara::core::String readString;
        auto readRes = fileAccessorHdl->ReadText(cmpStr.length());
        ASSERT_TRUE(readRes) << readRes.Error().Message();
        readString = readRes.Value();

        ASSERT_EQ(readString.compare(cmpStr), 0)
            << "read data:\"" << readString << "\" mismatch with:\"" << cmpStr << "\"";
    }
    fileSize = Filesystem::FileSize(singleblockPhysicalPath);
    ASSERT_EQ(fileSize, randomAccessSingleBlockTestFinalStr.length());

    // read back from exact contents of file, to check if write to file is correct
    {
        auto fileAccessorRes = fileStorageHdl->OpenFileReadWrite(singleblockfile);
        ASSERT_TRUE(fileAccessorRes);
        auto fileAccessorHdl = std::move(fileAccessorRes).Value();

        std::string cmpStr = randomAccessSingleBlockTestFinalStr;

        ara::core::String readString;
        auto readRes = fileAccessorHdl->ReadText(cmpStr.length());
        ASSERT_TRUE(readRes) << readRes.Error().Message();
        readString = readRes.Value();

        ASSERT_EQ(readString.compare(cmpStr), 0)
            << "read data:\"" << readString << "\" mismatch with:\"" << cmpStr << "\"";
    }
    fileSize = Filesystem::FileSize(singleblockPhysicalPath);
    ASSERT_EQ(fileSize, randomAccessSingleBlockTestFinalStr.length());
}

TEST_F(fs_randomaccess_CT, RandomAccessSingleBlockPartialReads)
{
    std::string cmpStr = randomAccessSingleBlockTestFinalStr;

    for (auto i = 1; i < static_cast<int32_t>(cmpStr.length()); i++)
    {
        // FIXME: if the read write accessor was used the read fails for the second loop
        // it only works when it is read only accessor, adding a std::cout introduce enough delay which enable to
        // release the handle to the file auto fileAccessorRes = fileStorageHdl->OpenFileReadWrite(singleblockfile);
        auto fileAccessorRes = fileStorageHdl->OpenFileReadOnly(singleblockfile);
        ASSERT_TRUE(fileAccessorRes);
        auto fileAccessorHdl = std::move(fileAccessorRes).Value();

        ara::core::String readString;
        auto readRes = fileAccessorHdl->ReadText(i);
        ASSERT_TRUE(readRes) << readRes.Error().Message();
        readString = readRes.Value();

        ASSERT_EQ(cmpStr.compare(0, i, readString.c_str()), 0)
            << "read data:\"" << readString << "\" mismatch with:\"" << cmpStr.substr(0, i) << "\"";
    }
    auto fileSize = Filesystem::FileSize(singleblockPhysicalPath);
    ASSERT_EQ(fileSize, randomAccessSingleBlockTestFinalStr.length());
}

TEST_F(fs_randomaccess_CT, RandomAccessSingleBlockOverReads)
{
    // over read - at least twice
    // to check over reading which changes the position will not mess up the file content, it is important to testwith
    // read write accessor
    const int overReadCnt = 2;
    std::string cmpStr = randomAccessSingleBlockTestFinalStr;
    for (auto i = 0; i < overReadCnt; i++)
    {
        // FIXME: if the read write accessor was used the read fails for the second loop
        // it only works when it is read only accessor, adding a std::cout introduce enough delay which enable to
        // release the handle to the file auto fileAccessorRes = fileStorageHdl->OpenFileReadWrite(singleblockfile);
        auto fileAccessorRes = fileStorageHdl->OpenFileReadOnly(singleblockfile);
        ASSERT_TRUE(fileAccessorRes);
        auto fileAccessorHdl = std::move(fileAccessorRes).Value();
        ara::core::String readString;
        auto readRes = fileAccessorHdl->ReadText(cmpStr.length());
        ASSERT_TRUE(readRes) << readRes.Error().Message();
        readString = readRes.Value();

        ASSERT_EQ(readString.compare(cmpStr), 0)
            << "read data:\"" << readString << "\" mismatch with:\"" << cmpStr << "\"";
    }
    auto fileSize = Filesystem::FileSize(singleblockPhysicalPath);
    ASSERT_EQ(fileSize, randomAccessSingleBlockTestFinalStr.length());
}

TEST_F(fs_randomaccess_CT, RandomAccessSingleBlockSeekBeyondSize)
{
    {
        auto fileAccessorRes = fileStorageHdl->OpenFileReadWrite(singleblockfile);
        ASSERT_TRUE(fileAccessorRes);
        auto fileAccessorHdl = std::move(fileAccessorRes).Value();
        auto validPos = randomAccessSingleBlockTestFinalStr.length() / 2;
        auto movePositionResult = fileAccessorHdl->MovePosition(Origin::kBeginning, validPos);
        ASSERT_TRUE(movePositionResult);
        auto readCharResult = fileAccessorHdl->GetChar();
        ASSERT_TRUE(readCharResult);
        char readChar = readCharResult.Value();
        char cmpChar = randomAccessSingleBlockTestFinalStr[validPos];
        ASSERT_TRUE(readChar == cmpChar) << "read char:\"" << readChar << "\" mismatch with:\"" << cmpChar << "\"";
        auto invalidPos = randomAccessSingleBlockTestFinalStr.length() * 2;
        movePositionResult = fileAccessorHdl->MovePosition(Origin::kBeginning, invalidPos);
        ASSERT_FALSE(movePositionResult);
        EXPECT_EQ(movePositionResult.Error(), PerErrc::kInvalidPosition);
    }
    auto fileSize = Filesystem::FileSize(singleblockPhysicalPath);
    ASSERT_EQ(fileSize, randomAccessSingleBlockTestFinalStr.length());
}

TEST_F(fs_randomaccess_CT, RandomAccessSingleBlockSeekNegative)
{
    {
        auto fileAccessorRes = fileStorageHdl->OpenFileReadWrite(singleblockfile);
        ASSERT_TRUE(fileAccessorRes);
        auto fileAccessorHdl = std::move(fileAccessorRes).Value();
        auto validPos = randomAccessSingleBlockTestFinalStr.length() / 2;
        auto movePositionResult = fileAccessorHdl->MovePosition(Origin::kBeginning, validPos);
        ASSERT_TRUE(movePositionResult);
        auto readCharResult = fileAccessorHdl->GetChar();
        ASSERT_TRUE(readCharResult);
        char readChar = readCharResult.Value();
        char cmpChar = randomAccessSingleBlockTestFinalStr[validPos];
        auto invalidPos = -randomAccessSingleBlockTestFinalStr.length() * 2;
        ASSERT_TRUE(readChar == cmpChar) << "read char:\"" << readChar << "\" mismatch with:\"" << cmpChar << "\"";
        movePositionResult = fileAccessorHdl->MovePosition(Origin::kCurrent, invalidPos);
        ASSERT_FALSE(movePositionResult);
        EXPECT_EQ(movePositionResult.Error(), PerErrc::kInvalidPosition);
    }
    auto fileSize = Filesystem::FileSize(singleblockPhysicalPath);
    ASSERT_EQ(fileSize, randomAccessSingleBlockTestFinalStr.length());
}

TEST_F(fs_randomaccess_CT, RandomAccessDoubleBlockReadAndWriteWalk)
{
    // +--------------------------------------------------------------------------------+
    // |                                  DOUBLE BLOCK                                  |
    // +---------------------------------------++---------------------------------------+
    // |                Block 1                ||                Block 2                |
    // +---+---+---+-----+-----+---+---+---+---++-----+---+---+---+---+---+-----+---+---+
    // | 0 | 0 | 0 |  0  |  0  | 0 | 0 | 0 | 0 ||  0  | 0 | 0 | 0 | 0 | 0 |  0  | 0 | 0 | write 2 blocks for zero
    // +---+---+---+-----+-----+---+---+---+---++-----+---+---+---+---+---+-----+---+---+
    // | 0 | 0 | 0 |  0  |  0  | 0 | 0 | 0 | 0 || [0] | 0 | 0 | 0 | 0 | 0 |  0  | 0 | 0 | seek to 2nd blockbeginning
    // +---+---+---+-----+-----+---+---+---+---++-----+---+---+---+---+---+-----+---+---+
    // | 0 | 0 | 0 |  0  |  0  | 0 | 0 | 0 | 0 ||  A  | B | . | . | Y | Z | [0] | 0 | 0 | write a pattern of lengthM
    // +---+---+---+-----+-----+---+---+---+---++-----+---+---+---+---+---+-----+---+---+
    // | 0 | 0 | 0 | [0] |  0  | 0 | 0 | 0 | 0 ||  A  | B | . | . | Y | Z |  0  | 0 | 0 | seek to 1st block toposition
    // |   |   |   |     |     |   |   |   |   ||     |   |   |   |   |   |     |   |   | N from end of block
    // +---+---+---+-----+-----+---+---+---+---++-----+---+---+---+---+---+-----+---+---+
    // |   |   |   |     |     |   |   |   |   ||     |   |   |   |   |   |     |   |   | write a pattern of lengthN,
    // | 0 | 0 | 0 |  1  |  2  | . | . | 8 | 9 || [A] | B | . | . | Y | Z |  0  | 0 | 0 | the write should endexactly
    // |   |   |   |     |     |   |   |   |   ||     |   |   |   |   |   |     |   |   | at block 1 next readshould
    // |   |   |   |     |     |   |   |   |   ||     |   |   |   |   |   |     |   |   | get first data from block2
    // +---+---+---+-----+-----+---+---+---+---++-----+---+---+---+---+---+-----+---+---+
    // | 0 | 0 | 0 |  1  |  2  | . | . | 8 | 9 ||  A  | B | . | . | Y | Z | [0] | 0 | 0 | read length of size N tocheck
    // |   |   |   |     |     |   |   |   |   ||     |   |   |   |   |   |     |   |   | data
    // +---+---+---+-----+-----+---+---+---+---++-----+---+---+---+---+---+-----+---+---+
    // | 0 | 0 | 0 | [1] |  2  | . | . | 8 | 9 ||  A  | B | . | . | Y | Z |  0  | 0 | 0 | seek to 1st block toposition
    // |   |   |   |     |     |   |   |   |   ||     |   |   |   |   |   |     |   |   | N from end of block
    // +---+---+---+-----+-----+---+---+---+---++-----+---+---+---+---+---+-----+---+---+
    // | 0 | 0 | 0 |  1  | [8] | . | . | 8 | 1 ||  A  | Y | . | . | Y | A | [0] | 0 | 0 | read and overwrite a char
    // |   |   |   |     |     |   |   |   |   ||     |   |   |   |   |   |     |   |   | alternatively
    // +---+---+---+-----+-----+---+---+---+---++-----+---+---+---+---+---+-----+---+---+
    // | 0 | 0 | 0 | [1] |  8  | . | . | 8 | 1 ||  A  | Y | . | . | Y | A |  0  | 0 | 0 | seek to 1st block toposition
    // |   |   |   |     |     |   |   |   |   ||     |   |   |   |   |   |     |   |   | N from end of block
    // +---+---+---+-----+-----+---+---+---+---++-----+---+---+---+---+---+-----+---+---+
    // | 0 | 0 | 0 |  9  |  8  | . | . | 2 | 1 ||  Z  | Y | . | . | B | A | [0] | 0 | 0 | overwrite and read a char
    // |   |   |   |     |     |   |   |   |   ||     |   |   |   |   |   |     |   |   | alternatively
    // +---+---+---+-----+-----+---+---+---+---++-----+---+---+---+---+---+-----+---+---+

    // first write two blocks - also this check if overflow was triggered
    intmax_t fileSize = 0;
    {
        auto fileAccessorRes = fileStorageHdl->OpenFileReadWrite(doubleblockfile);
        ASSERT_TRUE(fileAccessorRes);
        auto fileAccessorHdl = std::move(fileAccessorRes).Value();
        helperbuffer.resize(DOUBLE_BLK_SIZE);
        ASSERT_TRUE(fileAccessorHdl->WriteText(helperbuffer));
    }
    fileSize = Filesystem::FileSize(doubleblockPhysicalPath);
    ASSERT_EQ(fileSize, DOUBLE_BLK_SIZE);

    // now seek to second block and write a data not spanning block size
    {
        auto fileAccessorRes = fileStorageHdl->OpenFileReadWrite(doubleblockfile);
        ASSERT_TRUE(fileAccessorRes);
        auto fileAccessorHdl = std::move(fileAccessorRes).Value();

        auto movePositionResult = fileAccessorHdl->MovePosition(Origin::kBeginning, MAX_STRING);
        ASSERT_TRUE(movePositionResult);
        auto pos = fileAccessorHdl->GetPosition();
        ASSERT_EQ(pos, MAX_STRING);
        ara::core::String writeStr = randomAccessAlphabetsTestStr;
        ASSERT_TRUE(fileAccessorHdl->WriteText(writeStr));
        pos = fileAccessorHdl->GetPosition();
        ASSERT_EQ(pos, MAX_STRING + writeStr.size());
    }
    fileSize = Filesystem::FileSize(doubleblockPhysicalPath);
    ASSERT_EQ(fileSize, DOUBLE_BLK_SIZE);
    // now seek to first block and write a data exactly till block size
    {
        auto fileAccessorRes = fileStorageHdl->OpenFileReadWrite(doubleblockfile);
        ASSERT_TRUE(fileAccessorRes);
        auto fileAccessorHdl = std::move(fileAccessorRes).Value();

        const auto numTestStrLen = randomAccessNumeralsTestStr.length();
        const auto alphTestStrLen = randomAccessAlphabetsTestStr.length();
        auto seekpos = MAX_STRING - numTestStrLen;
        auto movePositionResult = fileAccessorHdl->MovePosition(Origin::kBeginning, seekpos);
        ASSERT_TRUE(movePositionResult);
        auto pos = fileAccessorHdl->GetPosition();
        ASSERT_EQ(pos, seekpos);
        *fileAccessorHdl << StringView(randomAccessNumeralsTestStr.c_str());
        movePositionResult = fileAccessorHdl->MovePosition(Origin::kCurrent, -numTestStrLen);
        ASSERT_TRUE(movePositionResult);
        pos = fileAccessorHdl->GetPosition();
        ASSERT_EQ(pos, seekpos);

        // alternatively read & write
        for (auto i = 0; i < static_cast<int32_t>(numTestStrLen); i += 2)
        {
            // read a char and overwrite next char
            auto readCharResult = fileAccessorHdl->GetChar();
            char readChar = readCharResult.Value();
            char cmpChar = randomAccessNumeralsTestStr[i];
            ASSERT_TRUE(readChar == cmpChar) << "read char:\"" << readChar << "\" mismatch with:\"" << cmpChar << "\"";

            char writeChar = randomAccessNumeralsTestStr[numTestStrLen - i - 2];
            ara::core::StringView writeStr(&writeChar, 1);
            *fileAccessorHdl << writeStr;
        }
        for (auto i = 0; i < static_cast<int32_t>(alphTestStrLen); i += 2)
        {
            // read a char and overwrite next char
            auto readCharResult = fileAccessorHdl->GetChar();
            char readChar = readCharResult.Value();
            char cmpChar = randomAccessAlphabetsTestStr[i];
            ASSERT_TRUE(readChar == cmpChar) << "read char:\"" << readChar << "\" mismatch with:\"" << cmpChar << "\"";

            char writeChar = randomAccessAlphabetsTestStr[alphTestStrLen - i - 2];
            ara::core::StringView writeStr(&writeChar, 1);
            *fileAccessorHdl << writeStr;
        }
        movePositionResult = fileAccessorHdl->MovePosition(Origin::kCurrent, -(numTestStrLen + alphTestStrLen));
        ASSERT_TRUE(movePositionResult);
        pos = fileAccessorHdl->GetPosition();
        ASSERT_EQ(pos, seekpos);
        for (auto i = 0; i < static_cast<int32_t>(numTestStrLen); i += 2)
        {
            // overwrite a char and read next char
            char writeChar = randomAccessNumeralsTestStr[numTestStrLen - i - 1];
            ara::core::StringView writeStr(&writeChar, 1);
            *fileAccessorHdl << writeStr;

            auto readCharResult = fileAccessorHdl->GetChar();
            char readChar = readCharResult.Value();
            char cmpChar = randomAccessNumeralsTestStr[numTestStrLen - i - 2];
            ASSERT_TRUE(readChar == cmpChar) << "read char:\"" << readChar << "\" mismatch with:\"" << cmpChar << "\"";
        }
        for (auto i = 0; i < static_cast<int32_t>(alphTestStrLen); i += 2)
        {
            // overwrite a char and read next char
            char writeChar = randomAccessAlphabetsTestStr[alphTestStrLen - i - 1];
            ara::core::StringView writeStr(&writeChar, 1);
            *fileAccessorHdl << writeStr;

            auto readCharResult = fileAccessorHdl->GetChar();
            char readChar = readCharResult.Value();
            char cmpChar = randomAccessAlphabetsTestStr[alphTestStrLen - i - 2];
            ASSERT_TRUE(readChar == cmpChar) << "read char:\"" << readChar << "\" mismatch with:\"" << cmpChar << "\"";
        }
    }
    fileSize = Filesystem::FileSize(doubleblockPhysicalPath);
    ASSERT_EQ(fileSize, DOUBLE_BLK_SIZE);
    // verify the entire content of file if it as expected
    {
        // char readBuff[DOUBLE_BLK_SIZE] = { 0 };
        auto fileAccessorRes = fileStorageHdl->OpenFileReadWrite(doubleblockfile);
        ASSERT_TRUE(fileAccessorRes);
        auto fileAccessorHdl = std::move(fileAccessorRes).Value();
        // ara::core::Span<char> readSpan(readBuff, sizeof(readBuff));
        // ASSERT_TRUE(fileAccessorHdl->read(readSpan));

        ara::core::String readString;
        auto readRes = fileAccessorHdl->ReadText(DOUBLE_BLK_SIZE);
        ASSERT_TRUE(readRes) << readRes.Error().Message();
        readString = readRes.Value();

        std::string cmpSubStr = randomAccessDoubleBlkWalkTestFinalStr;
        char cmpBuff[DOUBLE_BLK_SIZE] = { 0 };
        auto datapos = MAX_STRING - 10;
        strcpy(&cmpBuff[datapos], cmpSubStr.c_str());

        std::cout << "readString: " << readString << std::endl;

        ASSERT_EQ(strcmp(readString.c_str(), cmpBuff), 0) << "read buffer is not matching! at offset: " << datapos
                                                          << " with expected content:\"" << cmpSubStr << "\"";
    }
    fileSize = Filesystem::FileSize(doubleblockPhysicalPath);
    ASSERT_EQ(fileSize, DOUBLE_BLK_SIZE);
}

TEST_F(fs_randomaccess_CT, RandomAccessDoubleBlockReadAfterWrite)
{
    // first write two blocks - also this check if overflow was triggered
    {
        auto fileAccessorRes = fileStorageHdl->OpenFileReadWrite(doubleblockfile);
        ASSERT_TRUE(fileAccessorRes);
        auto fileAccessorHdl = std::move(fileAccessorRes).Value();
        ASSERT_TRUE(fileAccessorHdl->WriteText(helperbuffer));
    }
    auto testpos = DOUBLE_BLK_SIZE / 4;  // change should be within first block
    // now seek to first block and write a data within block size
    {
        auto fileAccessorRes = fileStorageHdl->OpenFileReadWrite(doubleblockfile);
        ASSERT_TRUE(fileAccessorRes);
        auto fileAccessorHdl = std::move(fileAccessorRes).Value();

        auto movePositionResult = fileAccessorHdl->MovePosition(Origin::kBeginning, testpos);
        ASSERT_TRUE(movePositionResult);
        auto pos = fileAccessorHdl->GetPosition();
        ASSERT_EQ(pos, testpos);
        *fileAccessorHdl << StringView(randomAccessNumeralsTestStr.c_str());

        // now make a read spanning the block boundary
        // evethough the overflow is triggered causing a read of next block
        // the data written should have been saved before the overflow occurs

        char cmpBuff[MAX_STRING] = { 0 };

        ara::core::String readString;
        auto readRes = fileAccessorHdl->ReadText(MAX_STRING);
        ASSERT_TRUE(readRes) << readRes.Error().Message();
        readString = readRes.Value();

        ASSERT_EQ(strcmp(readString.c_str(), cmpBuff), 0) << "read buffer is not matching!";
    }
    // verify the entire content of file if it as expected
    {
        // char readBuff[DOUBLE_BLK_SIZE] = { 0 };
        auto fileAccessorRes = fileStorageHdl->OpenFileReadWrite(doubleblockfile);
        ASSERT_TRUE(fileAccessorRes);
        auto fileAccessorHdl = std::move(fileAccessorRes).Value();

        ara::core::String readString;
        auto readRes = fileAccessorHdl->ReadText(DOUBLE_BLK_SIZE);
        ASSERT_TRUE(readRes) << readRes.Error().Message();
        readString = readRes.Value();

        std::string cmpSubStr = randomAccessNumeralsTestStr;
        char cmpBuff[DOUBLE_BLK_SIZE] = { 0 };
        strcpy(&cmpBuff[testpos], cmpSubStr.c_str());

        ASSERT_EQ(strcmp(readString.c_str(), cmpBuff), 0) << "read buffer is not matching! at offset: " << testpos
                                                          << " with expected content:\"" << cmpSubStr << "\"";
    }
}

int
main(int argc, char** argv)
{
    ara::core::Result<void> rt;

    // Set env variables for logging parameters
    setenv("LOGTRACEDEFAULTLOGLEVEL", "verbose", 1);
    setenv("LOGTRACELOGMODE", "network", 1);
    setenv("LOGTRACEPROCESSDESC", "fs_randomaccess_CT", 1);
    setenv("LOGTRACEPROCESSID", "FRAT", 1);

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

    Filesystem::DeleteFolder(filestoragePhysicalPath);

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
