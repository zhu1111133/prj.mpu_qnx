/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef RANDOM_DATA_H
#define RANDOM_DATA_H

#include <inttypes.h>
#include <time.h>

#include <string>
#include <vector>

constexpr int32_t SupportedFirstAscii = 0x20;
constexpr int32_t SupportedLastAscii = 0x7E;
constexpr int32_t RandomAsciiDataRange = (SupportedLastAscii - SupportedFirstAscii) + 1;

class RandomData
{
private:
    int32_t m_randAsciiDataMaxLen;

public:
    RandomData() : m_randAsciiDataMaxLen(8192)
    { }

    virtual ~RandomData()
    { }

    void
    Initialize(void)
    {
        // initialize random number generator
        std::srand((unsigned)time(nullptr));
    }

    void
    Initialize(const int32_t maxDataLen)
    {
        m_randAsciiDataMaxLen = maxDataLen;
        Initialize();
    }

    void
    Finalize(void)
    { }

    int32_t
    GetRandAsciiData(std::string& strBuf)
    {
        int32_t getRandLen = rand() % m_randAsciiDataMaxLen;

        auto genRandLen = GetRandAsciiData(strBuf, getRandLen);

        if (genRandLen != getRandLen)
        {
            // expected length was not generated
        }

        return genRandLen;
    }

    int32_t
    GetRandAsciiData(std::string& strBuf, int32_t reqDataLen)
    {
        int32_t randIter;

        for (randIter = 0; randIter < reqDataLen; randIter++)
        {
            auto randData = static_cast<char>((rand() % RandomAsciiDataRange) + SupportedFirstAscii);
            strBuf += randData;
        }
        return randIter;
    }

    int32_t
    GetRandBinaryData(std::string& strBuf, int32_t reqDataLen)
    {
        int32_t randIter;

        for (randIter = 0; randIter < reqDataLen; randIter++)
        {
            auto randData = static_cast<char>(rand() & 0xff);
            strBuf += randData;
        }
        return randIter;
    }

    template <typename T>
    void
    GetRandData(T& arg)
    {
        // The templated friend function definition has to be in header file
        // This is provided as a library which is used by others and all the uses cases are
        // automatically enumerated here, otherwise cause linker error
        auto typeSize = sizeof(T);
        auto randSize = sizeof(int);
        auto roundUpSize = (typeSize + randSize - 1) / randSize;
        std::vector<int> randDataBuff;
        for (auto i = roundUpSize; i > 0; --i)
        {
            int randval = rand();
            randDataBuff.push_back(randval);
        }

        T temp;
        memcpy(&temp, randDataBuff.data(), typeSize);
        arg = temp;
    }

    template <typename T>
    void
    GetRandDataInRange(T& arg, const T first, const T last)
    {
        // The templated friend function definition has to be in header file
        // This is provided as a library which is used by others and all the uses cases are
        // automatically enumerated here, otherwise cause linker error
        T temp;
        GetRandData(temp);
        arg = (temp % (last - first + 1)) + first;
    }

    /// @brief Generates a random string of the given length
    static std::string
    GenerateRandomString(int length)
    {
        // Only seed once to not risk having the same data
        static RandomData random = RandomData();
        std::string result;

        random.Initialize();
        (void)random.GetRandAsciiData(result, length);

        return result;
    }

    /// @brief Generates a random string CONTAINING ALL BYTE VALUES of the given length
    static std::string
    GenerateRandomData(int length)
    {
        // Only seed once to not risk having the same data
        static RandomData random = RandomData();
        std::string result;

        random.Initialize();
        (void)random.GetRandBinaryData(result, length);

        return result;
    }


};

#endif  // RANDOM_DATA_H
