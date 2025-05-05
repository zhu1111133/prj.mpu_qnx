/*
 * Copyright (C) 2015   Jeremy Chen jeremyczhen@163.com
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef __CSIMPLESERIALIZER_H__
#define __CSIMPLESERIALIZER_H__
#include <string.h>
#include <stdlib.h>
#include <vector>
#include <string>
#include <sstream>

namespace ipc {
namespace fdbus {
#define FDB_SCRATCH_CACHE_SIZE 2048 
#define FDB_BYTEARRAY_PRINT_SIZE 16
#define PADDING_BOM "\x00\x00\x00\x00\x00\x00\x00\x00"
typedef uint32_t fdb_string_len_t;
typedef uint32_t fdb_struct_len_t;
typedef uint32_t fdb_struct_arr_len_t;
typedef uint32_t fdb_byte_arr_len_t;

class CFdbSimpleSerializer;
class CFdbSimpleDeserializer;
template <uint32_t STRLEN>
class CFixString;

class IFdbParcelable
{
public:
    virtual ~IFdbParcelable()
    {}
    
    virtual void serialize(CFdbSimpleSerializer &serializer) const = 0;
    virtual void deserialize(CFdbSimpleDeserializer &deserializer) = 0;
    virtual std::ostringstream &format(std::ostringstream &stream) const
    {
        stream << "{";
        toString(stream);
        stream << "}";
        return stream;
    }

protected:
    virtual void toString(std::ostringstream &stream) const
    {
        stream << "null";
    }
};

class CFdbEnableBOMType
{};

class CFdbLengthFiledBegin
{};

class CFdbLengthFiledEnd
{};

class CFdbEnablePadding_4
{
public:
    uint8_t mPaddingSZ = 4;
};

class CFdbStringLengthField
{
public:
    CFdbStringLengthField(uint32_t length = 4):mLengthField(length) {}
    uint32_t mLengthField;
};

class CFdbArrayLengthField
{
public:
    CFdbArrayLengthField(uint32_t length = 0):mLengthField(length) {}
    uint32_t mLengthField;
};

extern CFdbEnableBOMType g_fdb_enable_bom_type;
#define FDB_BOM g_fdb_enable_bom_type

class CFdbDisableBOMType
{};

extern CFdbLengthFiledBegin g_fdb_lengthfield_begin;
#define FDB_LEN_FIELD_BEGIN g_fdb_lengthfield_begin

extern CFdbLengthFiledEnd g_fdb_lengthfield_end;
#define FDB_LEN_FIELD_END g_fdb_lengthfield_end

extern CFdbEnablePadding_4 g_fdb_enable_padding4;
#define FDB_PADDING_4 g_fdb_enable_padding4

extern CFdbDisableBOMType g_fdb_disable_bom_type;
#define FDB_NO_BOM g_fdb_disable_bom_type

class CFdbSimpleSerializer
{
public:
    CFdbSimpleSerializer();
    ~CFdbSimpleSerializer();
    friend CFdbSimpleSerializer& operator<<(CFdbSimpleSerializer &serializer, int8_t data)
    {
        serializer.addBasicType1((const uint8_t *)&data);
        return serializer;
    }
    friend CFdbSimpleSerializer& operator<<(CFdbSimpleSerializer &serializer, uint8_t data)
    {
        serializer.addBasicType1((const uint8_t *)&data);
        return serializer;
    }
    friend CFdbSimpleSerializer& operator<<(CFdbSimpleSerializer &serializer, int16_t data)
    {
        serializer.addBasicType2((const uint8_t *)&data);
        return serializer;
    }
    friend CFdbSimpleSerializer& operator<<(CFdbSimpleSerializer &serializer, uint16_t data)
    {
        serializer.addBasicType2((const uint8_t *)&data);
        return serializer;
    }
    friend CFdbSimpleSerializer& operator<<(CFdbSimpleSerializer &serializer, int32_t data)
    {
        serializer.addBasicType4((const uint8_t *)&data);
        return serializer;
    }
    friend CFdbSimpleSerializer& operator<<(CFdbSimpleSerializer &serializer, uint32_t data)
    {
        serializer.addBasicType4((const uint8_t *)&data);
        return serializer;
    }
    friend CFdbSimpleSerializer& operator<<(CFdbSimpleSerializer &serializer, int64_t data)
    {
        serializer.addBasicType8((const uint8_t *)&data);
        return serializer;
    }
    friend CFdbSimpleSerializer& operator<<(CFdbSimpleSerializer &serializer, uint64_t data)
    {
        serializer.addBasicType8((const uint8_t *)&data);
        return serializer;
    }

    friend CFdbSimpleSerializer& operator<<(CFdbSimpleSerializer &serializer, float data)
    {
        serializer.addBasicType4((const uint8_t *)&data);
        return serializer;
    }

    friend CFdbSimpleSerializer& operator<<(CFdbSimpleSerializer &serializer, double data)
    {
        serializer.addBasicType8((const uint8_t *)&data);
        return serializer;
    }

    friend CFdbSimpleSerializer& operator<<(CFdbSimpleSerializer &serializer, bool data)
    {
        uint8_t value = data ? 1 : 0;
        serializer << value;
        return serializer;
    }

    friend CFdbSimpleSerializer& operator<<(CFdbSimpleSerializer &serializer, const CFdbStringLengthField &dummy)
    {
        serializer.mStringLengthField = dummy.mLengthField;
        return serializer;
    }

    friend CFdbSimpleSerializer& operator<<(CFdbSimpleSerializer &serializer, const CFdbArrayLengthField &dummy)
    {
        serializer.mArrayLengthField = dummy.mLengthField;
        return serializer;
    }

    friend CFdbSimpleSerializer& operator<<(CFdbSimpleSerializer &serializer, const CFdbEnableBOMType &dummy)
    {
        serializer.mWithUtf8BOM = true;
        return serializer;
    }

    friend CFdbSimpleSerializer& operator<<(CFdbSimpleSerializer &serializer, const CFdbLengthFiledBegin &dummy)
    {
        serializer.mlengthFiled = true;
        serializer << int32_t(0);
        return serializer;
    }

    friend CFdbSimpleSerializer& operator<<(CFdbSimpleSerializer &serializer, const CFdbLengthFiledEnd &dummy)
    {
        if ( serializer.mlengthFiled )
        {
            serializer.resizeLength();
        }
        serializer.mlengthFiled = false;
        return serializer;
    }

    friend CFdbSimpleSerializer& operator<<(CFdbSimpleSerializer &serializer, const CFdbDisableBOMType &dummy)
    {
        serializer.mWithUtf8BOM = false;
        return serializer;
    }

    friend CFdbSimpleSerializer& operator<<(CFdbSimpleSerializer &serializer, const CFdbEnablePadding_4 &dummy)
    {
        int32_t padding = dummy.mPaddingSZ - serializer.bufferSize()%dummy.mPaddingSZ;
        if (padding > 0 && padding < dummy.mPaddingSZ)
        {
            serializer.addRawData((const uint8_t *)PADDING_BOM, padding);
        }
        return serializer;
    }

    friend CFdbSimpleSerializer& operator<<(CFdbSimpleSerializer &serializer, const std::string& data);
    friend CFdbSimpleSerializer& operator<<(CFdbSimpleSerializer &serializer, const char *data);
    template <uint32_t STRLEN>
    friend CFdbSimpleSerializer& operator<<(CFdbSimpleSerializer &serializer, const CFixString<STRLEN>& data)
    {
        serializer.addFixedString(data);
        return serializer;
    }

    friend CFdbSimpleSerializer& operator<<(CFdbSimpleSerializer &serializer, const IFdbParcelable &data);
    friend CFdbSimpleSerializer& operator<<(CFdbSimpleSerializer &serializer, const IFdbParcelable *data);


    int32_t toBuffer(uint8_t *buffer, int32_t size);
    const uint8_t *buffer() const
    {
        return mBuffer;
    }
    int32_t bufferSize() const
    {
        return mTop;
    }
    uint32_t getPos() const
    {
        return mPos;
    }

    void resizeLength(void)
    {
        if ( mTop > 4)
        {
            uint32_t sz = mTop - 4;
            mBuffer[0] = (sz&0xff000000)>>24;
            mBuffer[1] = (sz&0x00ff0000)>>16;
            mBuffer[2] = (sz&0x0000ff00)>>8;
            mBuffer[3] = (sz&0xff);
        }
    }

    void reset();
    uint32_t seekAbs(uint32_t pos);
    uint32_t seekRel(int32_t offset);
    void addRawData(const uint8_t *p_data, int32_t size);
    void addString(const char *string, fdb_string_len_t str_len);
    template <uint32_t STRLEN>
    void addFixedString(const CFixString<STRLEN> &fix_string);
    template <typename T>
    int32_t getWireSize(const T &data)
    {
        if (mDryRun)
        {
            return (uint32_t)sizeof(uint64_t);
        }
        mDryRun = true;
        mSpanLength = 0;
        *this << data;
        mDryRun = false;
        return mSpanLength;
    }
    inline uint32_t getArrayLengthField() const {return mArrayLengthField;} 

private:
    uint8_t *mBuffer;
    uint32_t mTotalSize;
    uint32_t mPos;
    uint32_t mTop;
    bool mIsLittleEndian;
    uint8_t mScratchCache[FDB_SCRATCH_CACHE_SIZE];
    bool mDryRun;
    int32_t mSpanLength;
    bool mWithUtf8BOM;
    uint32_t mStringLengthField;
    uint32_t mArrayLengthField;

    bool mlengthFiled = false;
    void addMemory(uint32_t size);
    void addBasicType1(const uint8_t *p_data);
    void addBasicType2(const uint8_t *p_data);
    void addBasicType4(const uint8_t *p_data);
    void addBasicType8(const uint8_t *p_data);
};

class CFdbSimpleDeserializer
{
public:
    CFdbSimpleDeserializer(const uint8_t *buffer = 0, int32_t size = 0);
    void reset(const uint8_t *buffer, int32_t size = 0);

    friend CFdbSimpleDeserializer& operator>>(CFdbSimpleDeserializer& deserializer, int8_t &data)
    {
        deserializer.retrieveBasicData1((uint8_t *)&data);
        return deserializer;
    }
    friend CFdbSimpleDeserializer& operator>>(CFdbSimpleDeserializer& deserializer, uint8_t &data)
    {
        deserializer.retrieveBasicData1((uint8_t *)&data);
        return deserializer;
    }
    friend CFdbSimpleDeserializer& operator>>(CFdbSimpleDeserializer& deserializer, int16_t &data)
    {
        deserializer.retrieveBasicData2((uint8_t *)&data);
        return deserializer;
    }
    friend CFdbSimpleDeserializer& operator>>(CFdbSimpleDeserializer& deserializer, uint16_t &data)
    {
        deserializer.retrieveBasicData2((uint8_t *)&data);
        return deserializer;
    }
    friend CFdbSimpleDeserializer& operator>>(CFdbSimpleDeserializer& deserializer, int32_t &data)
    {
        deserializer.retrieveBasicData4((uint8_t *)&data);
        return deserializer;
    }
    friend CFdbSimpleDeserializer& operator>>(CFdbSimpleDeserializer& deserializer, uint32_t &data)
    {
        deserializer.retrieveBasicData4((uint8_t *)&data);
        return deserializer;
    }
    friend CFdbSimpleDeserializer& operator>>(CFdbSimpleDeserializer& deserializer, int64_t &data)
    {
        deserializer.retrieveBasicData8((uint8_t *)&data);
        return deserializer;
    }
    friend CFdbSimpleDeserializer& operator>>(CFdbSimpleDeserializer& deserializer, uint64_t &data)
    {
        deserializer.retrieveBasicData8((uint8_t *)&data);
        return deserializer;
    }

    friend CFdbSimpleDeserializer& operator>>(CFdbSimpleDeserializer& deserializer, float &data)
    {
        deserializer.retrieveBasicData4((uint8_t *)&data);
        return deserializer;
    }

    friend CFdbSimpleDeserializer& operator>>(CFdbSimpleDeserializer& deserializer, double &data)
    {
        deserializer.retrieveBasicData8((uint8_t *)&data);
        return deserializer;
    }

    friend CFdbSimpleDeserializer& operator>>(CFdbSimpleDeserializer& deserializer, bool &data)
    {
        uint8_t value = 0;
        deserializer >> value;
        data = !!value;
        return deserializer;
    }

    friend CFdbSimpleDeserializer& operator<<(CFdbSimpleDeserializer &deserializer, CFdbStringLengthField &dummy)
    {
        deserializer.mStringLengthField = dummy.mLengthField;
        return deserializer;
    }

    friend CFdbSimpleDeserializer& operator<<(CFdbSimpleDeserializer &deserializer, CFdbArrayLengthField &dummy)
    {
        deserializer.mArrayLengthField = dummy.mLengthField;
        return deserializer;
    }

    friend CFdbSimpleDeserializer& operator>>(CFdbSimpleDeserializer &deserializer, CFdbEnableBOMType &dummy)
    {
        deserializer.mWithUtf8BOM = true;
        return deserializer;
    }

    friend CFdbSimpleDeserializer& operator>>(CFdbSimpleDeserializer &deserializer, CFdbDisableBOMType &dummy)
    {
        deserializer.mWithUtf8BOM = false;
        return deserializer;
    }

    friend CFdbSimpleDeserializer& operator>>(CFdbSimpleDeserializer &deserializer, CFdbLengthFiledBegin &dummy)
    {
        deserializer.movePos(4);
        return deserializer;
    }

    friend CFdbSimpleDeserializer& operator>>(CFdbSimpleDeserializer &deserializer, CFdbEnablePadding_4 &dummy)
    {
        int32_t padding = deserializer.getPos()%4;
        if (padding > 0 )
            deserializer.movePos(padding);
        return deserializer;
    }

    friend CFdbSimpleDeserializer& operator>>(CFdbSimpleDeserializer &deserializer, std::string& data);
    template <uint32_t STRLEN>
    friend CFdbSimpleDeserializer& operator>>(CFdbSimpleDeserializer &deserializer, CFixString<STRLEN>& data)
    {
        deserializer.retrieveFixedString(data);
        return deserializer;
    }
    friend CFdbSimpleDeserializer& operator>>(CFdbSimpleDeserializer &deserializer, IFdbParcelable &data);
    friend CFdbSimpleDeserializer& operator>>(CFdbSimpleDeserializer &deserializer, IFdbParcelable *data);

    const uint8_t *buffer() const
    {
        return mBuffer;
    }

    int32_t error() const
    {
        return mError;
    }

    void error(int32_t status)
    {
        mError = status;
    }

    int32_t getPos() const
    {
        return mPos;
    }

    int32_t getSize() const
    {
        return mSize;
    }

    void movePos(uint8_t sz)
    {
        mPos += sz;
    }

    uint32_t seekAbs(uint32_t pos);
    uint32_t seekRel(int32_t offset);
    bool retrieveRawData(uint8_t *p_data, int32_t size);
    template <uint32_t STRLEN>
    void retrieveFixedString(CFixString<STRLEN> &fix_string);
    inline uint32_t getArrayLengthField() const {return mArrayLengthField;} 

private:
    const uint8_t *mBuffer;
    int32_t mSize;
    int32_t mPos;
    int32_t mError;
    bool mIsLittleEndian;
    bool mWithUtf8BOM;
    uint32_t mStringLengthField;
    uint32_t mArrayLengthField;

    void retrieveBasicData1(uint8_t *p_data);
    void retrieveBasicData2(uint8_t *p_data);
    void retrieveBasicData4(uint8_t *p_data);
    void retrieveBasicData8(uint8_t *p_data);
};

template <uint32_t STRLEN>
class CFixString : public IFdbParcelable
{
public:
    CFixString(const char *str = 0)
    {
        memset(mBuffer, 0, sizeof(mBuffer));
        if (str)
        {
            strncpy(mBuffer, str, STRLEN);
        }
    }

    CFixString &operator=(const char *str)
    {
        if (str)
        {
            strncpy(mBuffer, str, STRLEN);
            mBuffer[STRLEN] = '\0';
        }
        else
        {
            mBuffer[0] = '\0';
        }
    }

    CFixString &operator=(const CFixString &fix_str)
    {
        strncpy(mBuffer, fix_str.c_str(), STRLEN);
        mBuffer[STRLEN] = '\0';
    }

    CFixString &operator=(const std::string &std_str)
    {
        strncpy(mBuffer, std_str.c_str(), STRLEN);
        mBuffer[STRLEN] = '\0';
    }

    const char *c_str() const
    {
        return (const char *)mBuffer;
    }

    char *c_str()
    {
        return (char *)mBuffer;
    }

    uint32_t capacity() const
    {
        return STRLEN;
    }

    uint32_t size() const
    {
        return STRLEN;
    }

    char &operator[](uint32_t i)
    {
        return mBuffer[i];
    }

    void serialize(CFdbSimpleSerializer &serializer) const
    {
        serializer.addFixedString(*this);
    }
    void deserialize(CFdbSimpleDeserializer &deserializer)
    {
        deserializer.retrieveFixedString(*this);
    }

    std::ostringstream &format(std::ostringstream &stream) const
    {
        stream << mBuffer << ",";
        return stream;
    }

    void appendEndOfString()
    {
        mBuffer[STRLEN] = '\0';
    }

private:
    char mBuffer[STRLEN + 1];
};

template <uint32_t STRLEN>
void CFdbSimpleSerializer::addFixedString(const CFixString<STRLEN> &fix_string)
{
    addRawData((const uint8_t *)fix_string.c_str(), STRLEN);
}

template <uint32_t STRLEN>
void CFdbSimpleDeserializer::retrieveFixedString(CFixString<STRLEN> &fix_string)
{
    if (mSize && (uint32_t(mSize - mPos) == (uint32_t)STRLEN))
    {
        retrieveRawData((uint8_t *)fix_string.c_str(), STRLEN);
        fix_string.appendEndOfString();
    }
    else
    {
        mError = true;
    }
};

// for array of bool
class abool : public IFdbParcelable
{
public:
    abool &operator=(bool value)
    {
        mValue = value;
        return *this;
    }
    bool operator()() const
    {
        return mValue;
    }
    void serialize(CFdbSimpleSerializer &serializer) const
    {
        serializer << (uint8_t)(mValue ? 1 : 0);
    }
    void deserialize(CFdbSimpleDeserializer &deserializer)
    {
        uint8_t value = 0;
        deserializer >> value;
        mValue = !!value;
    }
    std::ostringstream &format(std::ostringstream &stream) const
    {
        toString(stream);
        return stream;
    }

protected:
    void toString(std::ostringstream &stream) const
    {
        stream << (mValue ? "true" : "false");
    }
private:
    bool mValue;
};

template<typename T, bool B>
class CFdbRepeatedParcelable : public IFdbParcelable
{
public:
    typedef T tData;
    typedef std::vector<tData> tPool;

    CFdbRepeatedParcelable()
        : mArrayLengthInByte(B)
    {}

    CFdbRepeatedParcelable(uint32_t size)
        : mPool(size)
        , mArrayLengthInByte(B)
    {}
    CFdbRepeatedParcelable(const tPool &x)
        : mPool(x)
        , mArrayLengthInByte(B)
    {}

    uint32_t size() const
    {
        return (uint32_t)mPool.size();
    }

    bool empty() const
    {
        return mPool.empty();
    }

    void clear()
    {
        mPool.clear();
    }

    void resize(uint32_t size)
    {
        mPool.resize((uint32_t)size);
    }

    void Add(const tData &element)
    {
        mPool.push_back(element);
    }

    tData *Add()
    {
        mPool.resize(mPool.size() + 1);
        return &(mPool.back());
    }

    const tPool &pool() const
    {
        return mPool;
    }

    tPool &vpool()
    {
        return mPool;
    }

    tData &operator[](uint32_t i)
    {
        return mPool[i];
    }

    const tData &operator[](uint32_t i) const
    {
        return mPool[i];
    }
    
    void serialize(CFdbSimpleSerializer &serializer) const
    {
        fdb_struct_arr_len_t size;

        if (mArrayLengthInByte)
        {
            auto length = serializer.getArrayLengthField();
            switch (length)
            {
                case sizeof(uint16_t):
                case sizeof(uint8_t):
                break;
                default:
                    length = sizeof(fdb_struct_arr_len_t);
                break;
            }
            size = (fdb_struct_arr_len_t)serializer.getWireSize(this);
            size -= length;
            if (sizeof(uint16_t) == length)
            {
                serializer << (uint16_t)size;
            }
            else if (sizeof(uint8_t) == length)
            {
                serializer << (uint8_t)size;
            }
            else
            {
                serializer << size;
            }
        }
        else
        {
            size = (fdb_struct_arr_len_t)mPool.size();
            serializer << size;
        }

        for (typename tPool::const_iterator it = mPool.begin(); it != mPool.end(); ++it)
        {
            serializer << *it;
        }
    }

    void deserialize(CFdbSimpleDeserializer &deserializer)
    {
        if (deserializer.error())
        {
            return;
        }
        
        fdb_struct_arr_len_t size = 0;
        auto length = deserializer.getArrayLengthField();
        if(sizeof(uint16_t) == length)
        {
            uint16_t l;
            deserializer >> l;
            size = l;
        }
        else if(sizeof(uint8_t) == length)
        {
            uint8_t l;
            deserializer >> l;
            size = l;
        }
        else
        {
            deserializer >> size;
        }

        if (!size)
        {
            return;
        }
        if (size < 0)
        {
            deserializer.error(true);
            return;
        }
        if (mArrayLengthInByte)
        {
            uint32_t end_pos = (uint32_t)deserializer.getPos() + size;
            while ((uint32_t)deserializer.getPos() < end_pos)
            {
                if (deserializer.error())
                {
                    return;
                }
                mPool.resize(mPool.size() + 1);
                auto &value = mPool.back();
                deserializer >> value;
            }
        }
        else
        {
            mPool.resize(size);
            for (fdb_struct_arr_len_t i = 0; i < size; ++i)
            {
                if (deserializer.error())
                {
                    return;
                }
                T &value = mPool[i];
                deserializer >> value;
            }
        }
    }

    std::ostringstream &format(std::ostringstream &stream) const
    {
        stream << "[";
        toString(stream);
        stream << "]";
        return stream;
    }
    //inserting padding
    void insertPadding(int32_t size, uint8_t bytes)
    {
        mPreviousSize = size;
        mAlignmentBytes = bytes;
    }
protected:
    tPool mPool;
    bool mArrayLengthInByte;
    int32_t mPreviousSize = 0;
    uint8_t mAlignmentBytes = 1;
};

template<typename T, bool B = false>
class CFdbParcelableArray : public CFdbRepeatedParcelable<T, B>
{
protected:
    void toString(std::ostringstream &stream) const
    {
        for (auto it = this->mPool.begin(); it != this->mPool.end(); ++it)
        {
            it->format(stream) << ",";
        }
    }
};

template<bool B>
class CFdbParcelableArray<int8_t, B> : public CFdbRepeatedParcelable<int8_t, B>
{
protected:
    void toString(std::ostringstream &stream) const
    {
        for (auto it = this->mPool.begin(); it != this->mPool.end(); ++it)
        {
            stream << (signed)*it << ",";
        }
    }
};
template<>
class CFdbParcelableArray<int8_t, false> : public CFdbRepeatedParcelable<int8_t, false>
{
protected:
    void toString(std::ostringstream &stream) const
    {
        for (auto it = this->mPool.begin(); it != this->mPool.end(); ++it)
        {
            stream << (signed)*it << ",";
        }
    }
};

template<bool B>
class CFdbParcelableArray<uint8_t, B> : public CFdbRepeatedParcelable<uint8_t, B>
{
protected:
    void toString(std::ostringstream &stream) const
    {
        for (auto it = this->mPool.begin(); it != this->mPool.end(); ++it)
        {
            stream << (unsigned)*it << ",";
        }
    }
};

template<>
class CFdbParcelableArray<uint8_t, false> : public CFdbRepeatedParcelable<uint8_t, false>
{
protected:
    void toString(std::ostringstream &stream) const
    {
        for (auto it = this->mPool.begin(); it != this->mPool.end(); ++it)
        {
            stream << (unsigned)*it << ",";
        }
    }
};

#define CFDBPARCELABLEARRAY(_T) \
template<bool B> \
class CFdbParcelableArray<_T, B> : public CFdbRepeatedParcelable<_T, B> \
{ \
protected: \
    void toString(std::ostringstream &stream) const \
    { \
        for (auto it = this->mPool.begin(); it != this->mPool.end(); ++it) \
        { \
            stream << *it << ","; \
        } \
    } \
}; \
template<> \
class CFdbParcelableArray<_T, false> : public CFdbRepeatedParcelable<_T, false> \
{ \
protected: \
    void toString(std::ostringstream &stream) const \
    { \
        for (auto it = this->mPool.begin(); it != this->mPool.end(); ++it) \
        { \
            stream << *it << ","; \
        } \
    } \
}; \

CFDBPARCELABLEARRAY(int16_t)
CFDBPARCELABLEARRAY(uint16_t)
CFDBPARCELABLEARRAY(int32_t)
CFDBPARCELABLEARRAY(uint32_t)
CFDBPARCELABLEARRAY(int64_t)
CFDBPARCELABLEARRAY(uint64_t)
CFDBPARCELABLEARRAY(float)
CFDBPARCELABLEARRAY(double)

template<bool B>
class CFdbParcelableArray<std::string, B> : public CFdbRepeatedParcelable<std::string, B>
{
public:
    void Add(const std::string &element)
    {
        this->mPool.push_back(element);
    }

    std::string *Add()
    {
        this->mPool.resize(this->mPool.size() + 1);
        return &(this->mPool.back());
    }

    void Add(const char *element)
    {
        this->mPool.push_back(element);
    }

protected:
    void toString(std::ostringstream &stream) const
    {
        for (auto it = this->mPool.begin(); it != this->mPool.end(); ++it)
        {
            stream << *it << ",";
        }
    }
};

template<>
class CFdbParcelableArray<std::string, false> : public CFdbRepeatedParcelable<std::string, false>
{
public:
    void Add(const std::string &element)
    {
        this->mPool.push_back(element);
    }

    std::string *Add()
    {
        this->mPool.resize(mPool.size() + 1);
        return &(mPool.back());
    }

    void Add(const char *element)
    {
        this->mPool.push_back(element);
    }

protected:
    void toString(std::ostringstream &stream) const
    {
        for (auto it = this->mPool.begin(); it != this->mPool.end(); ++it)
        {
            stream << *it << ",";
        }
    }
};

template <int32_t SIZE>
class CFdbByteArray : public IFdbParcelable
{
public:
    CFdbByteArray(int32_t size = SIZE)
        : mSize((size < SIZE) ? size : SIZE)
    {
    }

    int32_t size() const
    {
        return (int32_t)sizeof(mBuffer);
    }

    void size(int32_t size)
    {
        mSize = size;
    }

    const uint8_t *buffer() const
    {
        return mBuffer;
    }

    uint8_t *vbuffer()
    {
        return mBuffer;
    }

    void serialize(CFdbSimpleSerializer &serializer) const
    {
        serializer << (fdb_byte_arr_len_t)mSize;
        serializer.addRawData(mBuffer, mSize);
    }

    void deserialize(CFdbSimpleDeserializer &deserializer)
    {
        if (deserializer.error())
        {
            return;
        }
        fdb_byte_arr_len_t size = 0;
        deserializer >> size;
        if (!size)
        {
            return;
        }
        if ((size <= SIZE) && (size > 0))
        {
            mSize = size;
            deserializer.retrieveRawData(mBuffer, size);
        }
        else
        {
            deserializer.error(true);
        }
    }

    std::ostringstream &format(std::ostringstream &stream) const
    {
        int32_t psize = mSize;
        if (psize > FDB_BYTEARRAY_PRINT_SIZE)
        {
            stream << mSize << "[";
            psize = FDB_BYTEARRAY_PRINT_SIZE;
        }
        else
        {
            stream << "[";
        }
        for (int32_t i = 0; i < psize; ++i)
        {
            stream << (unsigned)mBuffer[i] << ",";
        }
        stream << "]";
        return stream;
    }

private:
    int32_t mSize;
    uint8_t mBuffer[SIZE];
};
    
class CFdbByteArrayExt : public IFdbParcelable
{
public:
    CFdbByteArrayExt()
        : mSize(0)
        , mBuffer(0)
        , mVBuffer(0)
    {}

    CFdbByteArrayExt(int32_t size, const uint8_t *buffer)
        : mSize(size)
        , mBuffer(buffer)
        , mVBuffer(0)
    {}

    ~CFdbByteArrayExt()
    {
        if (mVBuffer)
        {
            delete mVBuffer;
        }
    }

    int32_t size() const
    {
        return mSize;
    }

    uint8_t *vbuffer(bool remove = false)
    {
        uint8_t *buffer = mVBuffer;
        if (remove)
        {
            mVBuffer = 0;
        }
        return buffer;
    }

    const uint8_t *buffer() const
    {
        return mBuffer;
    }

    void serialize(CFdbSimpleSerializer &serializer) const
    {
        if (!mSize || mBuffer)
        {
            serializer << (fdb_byte_arr_len_t)mSize;
            if (mBuffer)
            {
                serializer.addRawData(mBuffer, mSize);
            }
        }
    }

    void deserialize(CFdbSimpleDeserializer &deserializer)
    {
        if (deserializer.error())
        {
            return;
        }
        fdb_byte_arr_len_t size = 0;
        deserializer >> size;
        if (!size)
        {
            return;
        }
        if (size < 0)
        {
            deserializer.error(true);
            return;
        }

        if (!mVBuffer)
        {
            try
            {
                mVBuffer = new uint8_t[size];
                mSize = size;
            }
            catch (...)
            {
                deserializer.error(true);
                return;
            }
        }
        deserializer.retrieveRawData(mVBuffer, size);
    }

    std::ostringstream &format(std::ostringstream &stream) const
    {
        int32_t psize = mSize;
        if (psize > FDB_BYTEARRAY_PRINT_SIZE)
        {
            stream << mSize << "[";
            psize = FDB_BYTEARRAY_PRINT_SIZE;
        }
        else
        {
            stream << "[";
        }
        const uint8_t *buffer = mBuffer ? mBuffer : mVBuffer;
        if (buffer)
        {
            for (int32_t i = 0; i < psize; ++i)
            {
                stream << (unsigned)buffer[i] << ",";
            }
        }
        stream << "]";
        return stream;
    }

private:
    int32_t mSize;
    const uint8_t *mBuffer;
    uint8_t *mVBuffer;
};

template<typename T, uint32_t CAPACITY>
class CFdbFixRepeatedParcelable : public IFdbParcelable
{
public:
    typedef T tData;
    typedef tData tPool[CAPACITY];

    CFdbFixRepeatedParcelable()
    {}

    uint32_t capacity() const
    {
        return CAPACITY;
    }

    uint32_t size() const
    {
        return CAPACITY;
    }

    const tPool &pool() const
    {
        return mPool;
    }

    tPool &vpool()
    {
        return mPool;
    }

    tData &operator[](uint32_t i)
    {
        return mPool[i];
    }

    const tData &operator[](uint32_t i) const
    {
        return mPool[i];
    }

    void serialize(CFdbSimpleSerializer &serializer) const
    {
        serializer << (uint32_t)CAPACITY;
        for (uint32_t i = 0; i < CAPACITY; ++i)
        {
            serializer << mPool[i];
        }
    }

    void deserialize(CFdbSimpleDeserializer &deserializer)
    {
        if (deserializer.error())
        {
            return;
        }
        uint32_t arrfixLength = 0;
        deserializer >> arrfixLength;

        if (arrfixLength != CAPACITY || !arrfixLength)
        {
            deserializer.error(true);
            return;
        }

        for (uint32_t i = 0; i < CAPACITY; ++i)
        {
            if (deserializer.error())
            {
                return;
            }
            T &value = mPool[i];
            deserializer >> value;
        }
    }

    std::ostringstream &format(std::ostringstream &stream) const
    {
        stream << "[";
        toString(stream);
        stream << "]";
        return stream;
    }

protected:
    tPool mPool;
};

template<typename T, uint32_t CAPACITY>
class CFdbFixParcelableArray : public CFdbFixRepeatedParcelable<T, CAPACITY>
{
protected:
    void toString(std::ostringstream &stream) const
    {
        for (uint32_t i = 0; i < CAPACITY; ++i)
        {
            this->mPool[i].format(stream) << ",";
        }
    }
};

template<uint32_t CAPACITY>
class CFdbFixParcelableArray<int8_t, CAPACITY> : public CFdbFixRepeatedParcelable<int8_t, CAPACITY>
{
protected:
    void toString(std::ostringstream &stream) const
    {
        for (uint32_t i = 0; i < CAPACITY; ++i)
        {
            stream << (signed)this->mPool[i] << ",";
        }
    }
};

template<uint32_t CAPACITY>
class CFdbFixParcelableArray<uint8_t, CAPACITY> : public CFdbFixRepeatedParcelable<uint8_t, CAPACITY>
{
protected:
    void toString(std::ostringstream &stream) const
    {
        for (uint32_t i = 0; i < CAPACITY; ++i)
        {
            stream << (unsigned)this->mPool[i] << ",";
        }
    }
};

#define CFDBFIXPARCELABLEARRAY(_T, _CAPACITY) \
template<uint32_t _CAPACITY> \
class CFdbFixParcelableArray<_T, _CAPACITY> : public CFdbFixRepeatedParcelable<_T, _CAPACITY> \
{ \
protected: \
    void toString(std::ostringstream &stream) const \
    { \
    for (uint32_t i = 0; i < _CAPACITY; ++i) \
        { \
            stream << this->mPool[i] << ","; \
        } \
    } \
};

CFDBFIXPARCELABLEARRAY(int16_t, _CAPACITY)
CFDBFIXPARCELABLEARRAY(uint16_t, _CAPACITY)
CFDBFIXPARCELABLEARRAY(int32_t, _CAPACITY)
CFDBFIXPARCELABLEARRAY(uint32_t, _CAPACITY)
CFDBFIXPARCELABLEARRAY(int64_t, _CAPACITY)
CFDBFIXPARCELABLEARRAY(uint64_t, _CAPACITY)
CFDBFIXPARCELABLEARRAY(float, _CAPACITY)
CFDBFIXPARCELABLEARRAY(double, _CAPACITY)

}
}
#endif

