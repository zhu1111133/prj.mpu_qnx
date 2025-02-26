#include "vector_converter_impl.h"

#include "gtest/gtest.h"

#ifdef _QNX_
#    include <dlfcn.h>
#endif

namespace ara
{
namespace com
{
namespace someip
{
namespace testing
{
class VectorConverterImplTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
    }
    virtual void TearDown() override
    {
    }
};

///
/// @brief Test that base_vector_ is updated correctly when
/// convert_to_bytes is invoked, base_vector_ is empty, and (vector) new_value is empty
///
/// Expected:
/// - base_vector_.size() before invoking convert_to_bytes is equals to 0
/// - base_vector_.size() matched to the expected output
/// - base_vector_ is equals to the new_value
///
TEST_F(VectorConverterImplTest, ConvertToBytesVectorEmptyBaseEmptyNewVal)
{
    // Test Parameters
    vector_converter_impl converter;
    ara::core::Vector<uint8_t> new_value;

    EXPECT_EQ(converter.base_vector_.size(), 0);

    converter.convert_to_bytes(new_value);

    EXPECT_EQ(converter.base_vector_.size(), 0);
    EXPECT_EQ(converter.base_vector_, new_value);
}

///
/// @brief Test that base_vector_ is updated correctly when
/// convert_to_bytes is invoked, base_vector_ is empty, and (vector) new_value is not empty
///
/// Expected:
/// - base_vector_.size() before invoking convert_to_bytes is equals to 0
/// - base_vector_.size() matched to the expected output
/// - base_vector_ is equals to the new_value
///
TEST_F(VectorConverterImplTest, ConvertToBytesVectorEmptyBaseNonEmptyNewVal)
{
    // Test Parameters
    vector_converter_impl converter;
    ara::core::Vector<uint8_t> new_value{0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09,
                                         0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19};

    EXPECT_EQ(converter.base_vector_.size(), 0);

    converter.convert_to_bytes(new_value);

    EXPECT_EQ(converter.base_vector_.size(), 20);
    EXPECT_EQ(converter.base_vector_, new_value);
}

///
/// @brief Test that base_vector_ is updated correctly when
/// convert_to_bytes is invoked, base_vector_ is not empty, and (vector) new_value is not empty
///
/// Expected:
/// - base_vector_.size() before invoking convert_to_bytes is equals to 20
/// - base_vector_.size() matched to the expected output
/// - actual_prev_base_vector is equals to the prev_base_vector
/// - actual_new_value is equals to the new_value
///
TEST_F(VectorConverterImplTest, ConvertToBytesVectorNonEmptyBaseNonEmptyNewVal)
{
    // Test Parameters
    vector_converter_impl converter;
    const ara::core::Vector<uint8_t> prev_base_vector{0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09,
                                                      0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19};
    ara::core::Vector<uint8_t> new_value{0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29,
                                         0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39};

    converter.base_vector_.insert(converter.base_vector_.end(), prev_base_vector.begin(), prev_base_vector.end());
    EXPECT_EQ(converter.base_vector_.size(), 20);

    converter.convert_to_bytes(new_value);
    const ara::core::Vector<uint8_t> actual_prev_base_vector(&converter.base_vector_[0], &converter.base_vector_[20]);
    const ara::core::Vector<uint8_t> actual_new_value(&converter.base_vector_[20],
                                                      &converter.base_vector_[converter.base_vector_.size()]);

    EXPECT_EQ(converter.base_vector_.size(), 40);
    EXPECT_EQ(actual_prev_base_vector, prev_base_vector);
    EXPECT_EQ(actual_new_value, new_value);
}

#ifdef _QNX_
///
/// @brief Tests the behavior of convert_to_bytes() when resize function fails
///
/// Expected:
/// - base_vector_.size() before invoking convert_to_bytes is equals to 20
/// - Throw std::bad_alloc exception if base_vector_.size() + new_value.size() is greater than allocation limit
///
TEST_F(VectorConverterImplTest, ConvertToBytesBadAlloc)
{
    // Test Parameters
    vector_converter_impl converter;
    
    const ara::core::Vector<uint8_t> prev_base_vector{0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09,
                                                      0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19};
    ara::core::Vector<uint8_t> new_value(1000);

    converter.base_vector_.insert(converter.base_vector_.end(), prev_base_vector.begin(), prev_base_vector.end());
    EXPECT_EQ(converter.base_vector_.size(), 20);

    auto MAX_ALLOC_PTR = static_cast<size_t*>(dlsym(RTLD_NEXT, "MAX_ALLOC"));
    // Set an allocation limit
    if (MAX_ALLOC_PTR != nullptr)
    {
        *MAX_ALLOC_PTR = 900;
    }
    EXPECT_THROW(converter.convert_to_bytes(new_value), std::bad_alloc);
    // If MAX_ALLOC_PTR is set to 0, the allocation limit is not verified
    if (MAX_ALLOC_PTR != nullptr)
    {
        *MAX_ALLOC_PTR = 0;
    }
    EXPECT_NO_THROW(converter.convert_to_bytes(new_value));
    EXPECT_EQ(converter.base_vector_.size(), 1020);
}
#endif // _QNX_

///
/// @brief Test that base_vector_ is updated correctly when
/// convert_to_bytes<uint8_t> is invoked once and base_vector_ is empty
///
/// Expected:
/// - base_vector_.size() before invoking convert_to_bytes<uint8_t> is equals to 0
/// - base_vector_.size() matched to the expected output
/// - base_vector_ is equals to the new_value
///
TEST_F(VectorConverterImplTest, ConvertToBytesUInt8EmptyBaseInvokedOnce)
{
    // Test Parameters
    vector_converter_impl converter;
    const ara::core::Vector<uint8_t> new_value{0x7f};

    EXPECT_EQ(converter.base_vector_.size(), 0);

    converter.convert_to_bytes<uint8_t>(new_value[0]);

    EXPECT_EQ(converter.base_vector_.size(), 1);
    EXPECT_EQ(converter.base_vector_, new_value);
}

///
/// @brief Test that base_vector_ is updated correctly when
/// convert_to_bytes<uint8_t> is invoked multiple times and base_vector_ is empty
///
/// Expected:
/// - base_vector_.size() before invoking convert_to_bytes<uint8_t> is equals to 0
/// - base_vector_.size() matched to the expected output
/// - base_vector_ is equals to the new_value
///
TEST_F(VectorConverterImplTest, ConvertToBytesUInt8EmptyBaseInvokedMultiple)
{
    // Test Parameters
    vector_converter_impl converter;
    const ara::core::Vector<uint8_t> new_value{0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09,
                                               0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19};

    EXPECT_EQ(converter.base_vector_.size(), 0);

    for (size_t itr = 0; itr < new_value.size(); itr++)
    {
        converter.convert_to_bytes<uint8_t>(new_value[itr]);
    }

    EXPECT_EQ(converter.base_vector_.size(), 20);
    EXPECT_EQ(converter.base_vector_, new_value);
}

///
/// @brief Test that base_vector_ is updated correctly when
/// convert_to_bytes<uint8_t> is invoked multiple times and base_vector_ is not empty
///
/// Expected:
/// - base_vector_.size() before invoking convert_to_bytes<uint8_t> is equals to 20
/// - base_vector_.size() matched to the expected output
/// - actual_prev_base_vector is equals to the prev_base_vector
/// - actual_new_value is equals to the new_value
///
TEST_F(VectorConverterImplTest, ConvertToBytesUInt8NonEmptyBaseInvokedMultiple)
{
    // Test Parameters
    vector_converter_impl converter;
    const ara::core::Vector<uint8_t> prev_base_vector{0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09,
                                                      0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19};
    const ara::core::Vector<uint8_t> new_value{0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29,
                                               0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39};

    converter.base_vector_.insert(converter.base_vector_.end(), prev_base_vector.begin(), prev_base_vector.end());
    EXPECT_EQ(converter.base_vector_.size(), 20);

    for (size_t itr = 0; itr < new_value.size(); itr++)
    {
        converter.convert_to_bytes<uint8_t>(new_value[itr]);
    }

    const ara::core::Vector<uint8_t> actual_prev_base_vector(&converter.base_vector_[0], &converter.base_vector_[20]);
    const ara::core::Vector<uint8_t> actual_new_value(&converter.base_vector_[20],
                                                      &converter.base_vector_[converter.base_vector_.size()]);

    EXPECT_EQ(converter.base_vector_.size(), 40);
    EXPECT_EQ(actual_prev_base_vector, prev_base_vector);
    EXPECT_EQ(actual_new_value, new_value);
}

///
/// @brief Test that base_vector_ is updated correctly when
/// convert_to_bytes<uint16_t> is invoked once and base_vector_ is empty
///
/// Expected:
/// - base_vector_.size() before invoking convert_to_bytes<uint16_t> is equals to 0
/// - base_vector_.size() matched to the expected output
/// - base_vector_ is equals to the new_value_uint8
///
TEST_F(VectorConverterImplTest, ConvertToBytesUInt16EmptyBaseInvokedOnce)
{
    // Test Parameters
    vector_converter_impl converter;
    uint16_t new_value{0x7f};
    const ara::core::Vector<uint8_t> new_value_uint8{0x00, 0x7f};

    EXPECT_EQ(converter.base_vector_.size(), 0);

    converter.convert_to_bytes<uint16_t>(new_value);

    EXPECT_EQ(converter.base_vector_.size(), 2);
    EXPECT_EQ(converter.base_vector_, new_value_uint8);
}

///
/// @brief Test that base_vector_ is updated correctly when
/// convert_to_bytes<uint16_t> is invoked multiple times and base_vector_ is empty
///
/// Expected:
/// - base_vector_.size() before invoking convert_to_bytes<uint16_t> is equals to 0
/// - base_vector_.size() matched to the expected output
/// - base_vector_ is equals to the new_value_uint8
///
TEST_F(VectorConverterImplTest, ConvertToBytesUInt16EmptyBaseInvokedMultiple)
{
    // Test Parameters
    vector_converter_impl converter;
    const ara::core::Vector<uint16_t> new_value_uint16{0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09,
                                                       0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19};
    const ara::core::Vector<uint8_t> new_value_uint8{0x00, 0x00, 0x00, 0x01, 0x00, 0x02, 0x00, 0x03, 0x00, 0x04,
                                                     0x00, 0x05, 0x00, 0x06, 0x00, 0x07, 0x00, 0x08, 0x00, 0x09,
                                                     0x00, 0x10, 0x00, 0x11, 0x00, 0x12, 0x00, 0x13, 0x00, 0x14,
                                                     0x00, 0x15, 0x00, 0x16, 0x00, 0x17, 0x00, 0x18, 0x00, 0x19};

    EXPECT_EQ(converter.base_vector_.size(), 0);

    for (size_t itr = 0; itr < new_value_uint16.size(); itr++)
    {
        converter.convert_to_bytes<uint16_t>(new_value_uint16[itr]);
    }

    EXPECT_EQ(converter.base_vector_.size(), 40);
    EXPECT_EQ(converter.base_vector_, new_value_uint8);
}

///
/// @brief Test that base_vector_ is updated correctly when
/// convert_to_bytes<uint16_t> is invoked multiple times and base_vector_ is not empty
///
/// Expected:
/// - base_vector_.size() before invoking convert_to_bytes<uint16_t> is equals to 20
/// - base_vector_.size() matched to the expected output
/// - actual_prev_base_vector is equals to the prev_base_vector
/// - actual_new_value is equals to the new_value_uint8
///
TEST_F(VectorConverterImplTest, ConvertToBytesUInt16NonEmptyBaseInvokedMultiple)
{
    // Test Parameters
    vector_converter_impl converter;
    const ara::core::Vector<uint16_t> new_value_uint16{0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09,
                                                       0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19};
    const ara::core::Vector<uint8_t> new_value_uint8{0x00, 0x00, 0x00, 0x01, 0x00, 0x02, 0x00, 0x03, 0x00, 0x04,
                                                     0x00, 0x05, 0x00, 0x06, 0x00, 0x07, 0x00, 0x08, 0x00, 0x09,
                                                     0x00, 0x10, 0x00, 0x11, 0x00, 0x12, 0x00, 0x13, 0x00, 0x14,
                                                     0x00, 0x15, 0x00, 0x16, 0x00, 0x17, 0x00, 0x18, 0x00, 0x19};
    const ara::core::Vector<uint8_t> prev_base_vector{0xa0, 0xa1, 0xa2, 0xa3, 0xa4, 0xa5, 0xa6, 0xa7, 0xa8, 0xa9,
                                                      0xb0, 0xb1, 0xb2, 0xb3, 0xb4, 0xb5, 0xb6, 0xb7, 0xb8, 0xb9};

    converter.base_vector_.insert(converter.base_vector_.end(), prev_base_vector.begin(), prev_base_vector.end());
    EXPECT_EQ(converter.base_vector_.size(), 20);

    for (size_t itr = 0; itr < new_value_uint16.size(); itr++)
    {
        converter.convert_to_bytes<uint16_t>(new_value_uint16[itr]);
    }

    const ara::core::Vector<uint8_t> actual_prev_base_vector(&converter.base_vector_[0], &converter.base_vector_[20]);
    const ara::core::Vector<uint8_t> actual_new_value(&converter.base_vector_[20],
                                                      &converter.base_vector_[converter.base_vector_.size()]);

    EXPECT_EQ(converter.base_vector_.size(), 60);
    EXPECT_EQ(actual_prev_base_vector, prev_base_vector);
    EXPECT_EQ(actual_new_value, new_value_uint8);
}

///
/// @brief Test that base_vector_ is updated correctly when
/// convert_to_bytes<uint32_t> is invoked once and base_vector_ is empty
///
/// Expected:
/// - base_vector_.size() before invoking convert_to_bytes<uint32_t> is equals to 0
/// - base_vector_.size() matched to the expected output
/// - base_vector_ is equals to the new_value_uint8
///
TEST_F(VectorConverterImplTest, ConvertToBytesUInt32EmptyBaseInvokedOnce)
{
    // Test Parameters
    vector_converter_impl converter;
    uint32_t new_value{0x7f};
    const ara::core::Vector<uint8_t> new_value_uint8{0x00, 0x00, 0x00, 0x7f};

    EXPECT_EQ(converter.base_vector_.size(), 0);

    converter.convert_to_bytes<uint32_t>(new_value);

    EXPECT_EQ(converter.base_vector_.size(), 4);
    EXPECT_EQ(converter.base_vector_, new_value_uint8);
}

///
/// @brief Test that base_vector_ is updated correctly when
/// convert_to_bytes<uint32_t> is invoked multiple times and base_vector_ is empty
///
/// Expected:
/// - base_vector_.size() before invoking convert_to_bytes<uint32_t> is equals to 0
/// - base_vector_.size() matched to the expected output
/// - base_vector_ is equals to the new_value_uint8
///
TEST_F(VectorConverterImplTest, ConvertToBytesUInt32EmptyBaseInvokedMultiple)
{
    // Test Parameters
    vector_converter_impl converter;
    const ara::core::Vector<uint32_t> new_value_uint32{0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09};
    const ara::core::Vector<uint8_t> new_value_uint8{0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00,
                                                     0x00, 0x02, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x04,
                                                     0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00,
                                                     0x00, 0x07, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x09};

    EXPECT_EQ(converter.base_vector_.size(), 0);

    for (size_t itr = 0; itr < new_value_uint32.size(); itr++)
    {
        converter.convert_to_bytes<uint32_t>(new_value_uint32[itr]);
    }

    EXPECT_EQ(converter.base_vector_.size(), 40);
    EXPECT_EQ(converter.base_vector_, new_value_uint8);
}

///
/// @brief Test that base_vector_ is updated correctly when
/// convert_to_bytes<uint32_t> is invoked multiple times and base_vector_ is not empty
///
/// Expected:
/// - base_vector_.size() before invoking convert_to_bytes<uint32_t> is equals to 20
/// - base_vector_.size() matched to the expected output
/// - actual_prev_base_vector is equals to the prev_base_vector
/// - actual_new_value is equals to the new_value_uint8
///
TEST_F(VectorConverterImplTest, ConvertToBytesUInt32NonEmptyBaseInvokedMultiple)
{
    // Test Parameters
    vector_converter_impl converter;
    const ara::core::Vector<uint32_t> new_value_uint32{0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09};
    const ara::core::Vector<uint8_t> new_value_uint8{0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00,
                                                     0x00, 0x02, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x04,
                                                     0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00,
                                                     0x00, 0x07, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x09};
    const ara::core::Vector<uint8_t> prev_base_vector{0xa0, 0xa1, 0xa2, 0xa3, 0xa4, 0xa5, 0xa6, 0xa7, 0xa8, 0xa9,
                                                      0xb0, 0xb1, 0xb2, 0xb3, 0xb4, 0xb5, 0xb6, 0xb7, 0xb8, 0xb9};

    converter.base_vector_.insert(converter.base_vector_.end(), prev_base_vector.begin(), prev_base_vector.end());
    EXPECT_EQ(converter.base_vector_.size(), 20);

    for (size_t itr = 0; itr < new_value_uint32.size(); itr++)
    {
        converter.convert_to_bytes<uint32_t>(new_value_uint32[itr]);
    }

    const ara::core::Vector<uint8_t> actual_prev_base_vector(&converter.base_vector_[0], &converter.base_vector_[20]);
    const ara::core::Vector<uint8_t> actual_new_value(&converter.base_vector_[20],
                                                      &converter.base_vector_[converter.base_vector_.size()]);

    EXPECT_EQ(converter.base_vector_.size(), 60);
    EXPECT_EQ(actual_prev_base_vector, prev_base_vector);
    EXPECT_EQ(actual_new_value, new_value_uint8);
}

///
/// @brief Test that base_vector_ is updated correctly when
/// convert_to_bytes<bool> is invoked once and base_vector_ is empty
///
/// Expected:
/// - base_vector_.size() before invoking convert_to_bytes<bool> is equals to 0
/// - base_vector_.size() matched to the expected output
/// - base_vector_ is equals to the new_value
///
TEST_F(VectorConverterImplTest, ConvertToBytesBoolEmptyBaseInvokedOnce)
{
    // Test Parameters
    vector_converter_impl converter;
    const ara::core::Vector<uint8_t> new_value{0x01};

    EXPECT_EQ(converter.base_vector_.size(), 0);

    // converter.convert_to_bytes<bool>((bool)new_value[0]);
    converter.convert_to_bytes((bool)new_value[0]);

    EXPECT_EQ(converter.base_vector_.size(), 1);
    EXPECT_EQ(converter.base_vector_, new_value);
}

///
/// @brief Test that base_vector_ is updated correctly when
/// convert_to_bytes<uint8_t> is invoked multiple times and base_vector_ is empty
///
/// Expected:
/// - base_vector_.size() before invoking convert_to_bytes<bool> is equals to 0
/// - base_vector_.size() matched to the expected output
/// - base_vector_ is equals to the new_value
///
TEST_F(VectorConverterImplTest, ConvertToBytesBoolEmptyBaseInvokedMultiple)
{
    // Test Parameters
    vector_converter_impl converter;
    const ara::core::Vector<uint8_t> new_value{0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01,
                                               0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01};

    EXPECT_EQ(converter.base_vector_.size(), 0);

    for (size_t itr = 0; itr < new_value.size(); itr++)
    {
        // converter.convert_to_bytes<bool>((bool)new_value[itr]);
        converter.convert_to_bytes((bool)new_value[itr]);
    }

    EXPECT_EQ(converter.base_vector_.size(), 20);
    EXPECT_EQ(converter.base_vector_, new_value);
}

///
/// @brief Test that base_vector_ is updated correctly when
/// convert_to_bytes<bool> is invoked multiple times and base_vector_ is not empty
///
/// Expected:
/// - base_vector_.size() before invoking convert_to_bytes<bool> is equals to 20
/// - base_vector_.size() matched to the expected output
/// - actual_prev_base_vector is equals to the prev_base_vector
/// - actual_new_value is equals to the new_value
///
TEST_F(VectorConverterImplTest, ConvertToBytesBoolNonEmptyBaseInvokedMultiple)
{
    // Test Parameters
    vector_converter_impl converter;
    const ara::core::Vector<uint8_t> new_value{0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01,
                                               0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01};
    const ara::core::Vector<uint8_t> prev_base_vector{0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                                                      0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01};

    converter.base_vector_.insert(converter.base_vector_.end(), prev_base_vector.begin(), prev_base_vector.end());
    EXPECT_EQ(converter.base_vector_.size(), 20);

    for (size_t itr = 0; itr < new_value.size(); itr++)
    {
        // converter.convert_to_bytes<bool>((bool)new_value[itr]);
        converter.convert_to_bytes((bool)new_value[itr]);
    }

    const ara::core::Vector<uint8_t> actual_prev_base_vector(&converter.base_vector_[0], &converter.base_vector_[20]);
    const ara::core::Vector<uint8_t> actual_new_value(&converter.base_vector_[20],
                                                      &converter.base_vector_[converter.base_vector_.size()]);

    EXPECT_EQ(converter.base_vector_.size(), 40);
    EXPECT_EQ(actual_prev_base_vector, prev_base_vector);
    EXPECT_EQ(actual_new_value, new_value);
}

///
/// @brief Test that new_value is updated correctly when
///  convert_to_object<uint8_t> is invoked once and base_vector_ size (1 byte) is EQUALS to new_value size (1 byte)
///
/// Expected:
/// - base_vector_.size() matched to the expected output
/// - new_value is equals to the base_vector_[0]
///
TEST_F(VectorConverterImplTest, ConvertToObjectUInt8BaseSizeEQNewValSizeInvokedOnce)
{
    // Test Parameters
    vector_converter_impl converter;
    uint8_t new_value;

    converter.base_vector_.push_back(0x7f);
    converter.convert_to_object<uint8_t>(new_value);

    EXPECT_EQ(converter.base_vector_.size(), 1);
    EXPECT_EQ(new_value, converter.base_vector_[0]);
}

///
/// @brief Test that new_value is updated correctly when
///  convert_to_object<uint8_t> is invoked multiple times and base_vector_ size (20 bytes) is EQUALS to new_value size
///  (20 bytes)
///
/// Expected:
/// - new_value.size() matched to the expected output
/// - base_vector_.size() matched to the expected output
/// - new_value is equals to the base_vector_
///
TEST_F(VectorConverterImplTest, ConvertToObjectUInt8BaseSizeEQNewValSizeInvokedMultiple)
{
    // Test Parameters
    vector_converter_impl converter;
    ara::core::Vector<uint8_t> new_value(20, 0x00);
    const ara::core::Vector<uint8_t> new_base_vec{0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09,
                                                  0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19};
    converter.base_vector_.insert(converter.base_vector_.end(), new_base_vec.begin(), new_base_vec.end());

    for (size_t itr = 0; itr < new_value.size(); itr++)
    {
        converter.convert_to_object<uint8_t>(new_value[itr]);
    }

    EXPECT_EQ(new_value.size(), 20);
    EXPECT_EQ(converter.base_vector_.size(), 20);
    EXPECT_EQ(new_value, converter.base_vector_);
}

///
/// @brief Test that new_value is updated correctly when
///  convert_to_object<uint8_t> is invoked multiple times and base_vector_ size (20 bytes) is LESS THAN to new_value
///  size (40 bytes / 40 vector elements)
///
/// Expected:
/// - new_value.size() matched to the expected output
/// - base_vector_.size() matched to the expected output
/// - new_value is equals to the expected_new_value
///
TEST_F(VectorConverterImplTest, ConvertToObjectUInt8BaseSizeLTNewValSizeInvokedMultiple)
{
    // Test Parameters
    vector_converter_impl converter;
    ara::core::Vector<uint8_t> new_value(40, 0x00);
    const ara::core::Vector<uint8_t> expected_new_value{0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09,
                                                        0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19,
                                                        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                                                        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    const ara::core::Vector<uint8_t> new_base_vec{0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09,
                                                  0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19};
    converter.base_vector_.insert(converter.base_vector_.end(), new_base_vec.begin(), new_base_vec.end());

    for (size_t itr = 0; itr < new_value.size(); itr++)
    {
        converter.convert_to_object<uint8_t>(new_value[itr]);
    }

    EXPECT_EQ(new_value.size(), 40);
    EXPECT_EQ(converter.base_vector_.size(), 20);
    EXPECT_EQ(new_value, expected_new_value);
}

///
/// @brief Test that new_value is updated correctly when
///  convert_to_object<uint16_t> is invoked once and base_vector_ size (2 bytes) is EQUALS to new_value size (2 bytes)
///
/// Expected:
/// - base_vector_.size() matched to the expected output
/// - new_value is equals to the expected_new_value
///
TEST_F(VectorConverterImplTest, ConvertToObjectUInt16BaseSizeEQNewValSizeInvokedOnce)
{
    // Test Parameters
    vector_converter_impl converter;
    uint16_t new_value;
    const uint16_t expected_new_value{0x007f};

    converter.base_vector_.push_back(0x00);
    converter.base_vector_.push_back(0x7f);

    converter.convert_to_object<uint16_t>(new_value);

    EXPECT_EQ(converter.base_vector_.size(), 2);
    EXPECT_EQ(new_value, expected_new_value);
}

///
/// @brief Test that new_value is updated correctly when
///  convert_to_object<uint16_t> is invoked multiple times and base_vector_ size (40 bytes) is EQUALS to new_value size
///  (40 bytes)
///
/// Expected:
/// - new_value.size() matched to the expected output
/// - base_vector_.size() matched to the expected output
/// - new_value is equals to the expected_new_value
///
TEST_F(VectorConverterImplTest, ConvertToObjectUInt16BaseSizeEQNewValSizeInvokedMultiple)
{
    // Test Parameters
    vector_converter_impl converter;
    ara::core::Vector<uint16_t> new_value(20, 0x00);
    const ara::core::Vector<uint16_t> expected_new_value{0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09,
                                                         0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19};
    const ara::core::Vector<uint8_t> new_base_vec{0x00, 0x00, 0x00, 0x01, 0x00, 0x02, 0x00, 0x03, 0x00, 0x04,
                                                  0x00, 0x05, 0x00, 0x06, 0x00, 0x07, 0x00, 0x08, 0x00, 0x09,
                                                  0x00, 0x10, 0x00, 0x11, 0x00, 0x12, 0x00, 0x13, 0x00, 0x14,
                                                  0x00, 0x15, 0x00, 0x16, 0x00, 0x17, 0x00, 0x18, 0x00, 0x19};
    converter.base_vector_.insert(converter.base_vector_.end(), new_base_vec.begin(), new_base_vec.end());

    for (size_t itr = 0; itr < new_value.size(); itr++)
    {
        converter.convert_to_object<uint16_t>(new_value[itr]);
    }

    EXPECT_EQ(new_value.size(), 20);
    EXPECT_EQ(converter.base_vector_.size(), 40);
    EXPECT_EQ(new_value, expected_new_value);
}

///
/// @brief Test that new_value is updated correctly when
///  convert_to_object<uint16_t> is invoked multiple times and base_vector_ size (20 bytes) is LESS THAN to new_value
///  size (40 bytes / 20 vector elements)
///
/// Expected:
/// - new_value.size() matched to the expected output
/// - base_vector_.size() matched to the expected output
/// - new_value is equals to the expected_new_value
///
TEST_F(VectorConverterImplTest, ConvertToObjectUInt16BaseSizeLTNewValSizeInvokedMultiple)
{
    // Test Parameters
    vector_converter_impl converter;
    ara::core::Vector<uint16_t> new_value(20, 0x00);
    const ara::core::Vector<uint16_t> expected_new_value{0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09,
                                                         0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    const ara::core::Vector<uint8_t> new_base_vec{0x00, 0x00, 0x00, 0x01, 0x00, 0x02, 0x00, 0x03, 0x00, 0x04,
                                                  0x00, 0x05, 0x00, 0x06, 0x00, 0x07, 0x00, 0x08, 0x00, 0x09};
    converter.base_vector_.insert(converter.base_vector_.end(), new_base_vec.begin(), new_base_vec.end());

    for (size_t itr = 0; itr < new_value.size(); itr++)
    {
        converter.convert_to_object<uint16_t>(new_value[itr]);
    }

    EXPECT_EQ(new_value.size(), 20);
    EXPECT_EQ(converter.base_vector_.size(), 20);
    EXPECT_EQ(new_value, expected_new_value);
}

///
/// @brief Test that new_value is updated correctly when
///  convert_to_object<uint32_t> is invoked once and base_vector_ size (4 bytes) is EQUALS to new_value size (4 bytes)
///
/// Expected:
/// - base_vector_.size() matched to the expected output
/// - new_value is equals to the expected_new_value
///
TEST_F(VectorConverterImplTest, ConvertToObjectUInt32BaseSizeEQNewValSizeInvokedOnce)
{
    // Test Parameters
    vector_converter_impl converter;
    uint32_t new_value;
    const uint16_t expected_new_value{0x0000007f};

    converter.base_vector_.push_back(0x00);
    converter.base_vector_.push_back(0x00);
    converter.base_vector_.push_back(0x00);
    converter.base_vector_.push_back(0x7f);

    converter.convert_to_object<uint32_t>(new_value);

    EXPECT_EQ(converter.base_vector_.size(), 4);
    EXPECT_EQ(new_value, expected_new_value);
}

///
/// @brief Test that new_value is updated correctly when
///  convert_to_object<uint32_t> is invoked multiple times and base_vector_ size (40 bytes) is EQUALS to new_value size
///  (40 bytes)
///
/// Expected:
/// - new_value.size() matched to the expected output
/// - base_vector_.size() matched to the expected output
/// - new_value is equals to the expected_new_value
///
TEST_F(VectorConverterImplTest, ConvertToObjectUInt32BaseSizeEQNewValSizeInvokedMultiple)
{
    // Test Parameters
    vector_converter_impl converter;
    ara::core::Vector<uint32_t> new_value(10, 0x00);
    const ara::core::Vector<uint32_t> expected_new_value{0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09};
    const ara::core::Vector<uint8_t> new_base_vec{0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00,
                                                  0x00, 0x02, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x04,
                                                  0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00,
                                                  0x00, 0x07, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x09};
    converter.base_vector_.insert(converter.base_vector_.end(), new_base_vec.begin(), new_base_vec.end());

    for (size_t itr = 0; itr < new_value.size(); itr++)
    {
        converter.convert_to_object<uint32_t>(new_value[itr]);
    }

    EXPECT_EQ(new_value.size(), 10);
    EXPECT_EQ(converter.base_vector_.size(), 40);
    EXPECT_EQ(new_value, expected_new_value);
}

///
/// @brief Test that new_value is updated correctly when
///  convert_to_object<uint32_t> is invoked multiple times and base_vector_ size (20 bytes) is LESS THAN to new_value
///  size (40 bytes / 10 vector elements)
///
/// Expected:
/// - new_value.size() matched to the expected output
/// - base_vector_.size() matched to the expected output
/// - new_value is equals to the expected_new_value
///
TEST_F(VectorConverterImplTest, ConvertToObjectUInt32BaseSizeLTNewValSizeInvokedMultiple)
{
    // Test Parameters
    vector_converter_impl converter;
    ara::core::Vector<uint32_t> new_value(10, 0x00);
    const ara::core::Vector<uint32_t> expected_new_value{0x00, 0x01, 0x02, 0x03, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00};
    const ara::core::Vector<uint8_t> new_base_vec{0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00,
                                                  0x00, 0x02, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x04};
    converter.base_vector_.insert(converter.base_vector_.end(), new_base_vec.begin(), new_base_vec.end());

    for (size_t itr = 0; itr < new_value.size(); itr++)
    {
        converter.convert_to_object<uint32_t>(new_value[itr]);
    }

    EXPECT_EQ(new_value.size(), 10);
    EXPECT_EQ(converter.base_vector_.size(), 20);
    EXPECT_EQ(new_value, expected_new_value);
}

///
/// @brief Test that new_value is updated correctly when
///  convert_to_object<bool> is invoked once and base_vector_ size (1 byte) is EQUALS to new_value size (1 byte)
///
/// Expected:
/// - base_vector_.size() matched to the expected output
/// - new_value matched to the expected output
///
TEST_F(VectorConverterImplTest, ConvertToObjectBoolBaseSizeEQNewValSizeInvokedOnce)
{
    // Test Parameters
    vector_converter_impl converter;
    bool new_value;

    converter.base_vector_.push_back(0x01);
    // converter.convert_to_object<bool>(new_value);
    converter.convert_to_object(new_value);

    EXPECT_EQ(converter.base_vector_.size(), 1);
    EXPECT_EQ(new_value, (bool)converter.base_vector_[0]);
}

///
/// @brief Test that new_value is updated correctly when
///  convert_to_object<bool> is invoked multiple times and base_vector_ size (20 bytes) is EQUALS to new_value size
///  (20 bytes)
///
/// Expected:
/// - sizeof(new_value) matched to the expected output
/// - base_vector_.size() matched to the expected output
/// - new_value[itr] matched to the expected output
///
TEST_F(VectorConverterImplTest, ConvertToObjectBoolBaseSizeEQNewValSizeInvokedMultiple)
{
    // Test Parameters
    vector_converter_impl converter;
    bool new_value[20];
    const ara::core::Vector<uint8_t> new_base_vec{0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01,
                                                  0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01};
    converter.base_vector_.insert(converter.base_vector_.end(), new_base_vec.begin(), new_base_vec.end());

    for (int itr = 0; itr < 20; itr++)
    {
        // converter.convert_to_object<bool>(new_value[itr]);
        converter.convert_to_object(new_value[itr]);
    }

    EXPECT_EQ(sizeof(new_value), 20);
    EXPECT_EQ(converter.base_vector_.size(), 20);
    for (int itr = 0; itr < 20; itr++)
    {
        EXPECT_EQ(new_value[itr], (bool)converter.base_vector_[itr]);
    }
}

///
/// @brief Test that new_value is updated correctly when
///  convert_to_object<bool> is invoked multiple times and base_vector_ size (20 bytes) is LESS THAN to new_value
///  size (40 bytes)
///
/// Expected:
/// - sizeof(new_value) matched to the expected output
/// - base_vector_.size() matched to the expected output
/// - new_value[itr] matched to the expected output
///
TEST_F(VectorConverterImplTest, ConvertToObjectBoolBaseSizeLTNewValSizeInvokedMultiple)
{
    // Test Parameters
    vector_converter_impl converter;
    bool new_value[40];
    const ara::core::Vector<uint8_t> new_base_vec{0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01,
                                                  0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01};
    converter.base_vector_.insert(converter.base_vector_.end(), new_base_vec.begin(), new_base_vec.end());

    for (int itr = 0; itr < 20; itr++)
    {
        // converter.convert_to_object<bool>(new_value[itr]);
        converter.convert_to_object(new_value[itr]);
    }

    EXPECT_EQ(sizeof(new_value), 40);
    EXPECT_EQ(converter.base_vector_.size(), 20);
    for (int itr = 0; itr < 20; itr++)
    {
        EXPECT_EQ(new_value[itr], (bool)converter.base_vector_[itr]);
    }
}

///
/// @brief Test that p_vector is updated correctly when
/// get_converted is invoked, base_vector_ is empty, and (vector) p_vector is empty
///
/// Expected:
/// - base_vector_.size() matched to the expected output
/// - p_vector.size() matched to the expected output
/// - p_vector is equals to the base_vector_
///
TEST_F(VectorConverterImplTest, GetConvertedVectorEmptyBaseEmptyPVector)
{
    // Test Parameters
    vector_converter_impl converter;
    ara::core::Vector<uint8_t> p_vector;
    ara::core::Vector<uint8_t> new_base_vec;

    converter.base_vector_.insert(converter.base_vector_.end(), new_base_vec.begin(), new_base_vec.end());
    converter.get_converted(p_vector);

    EXPECT_EQ(converter.base_vector_.size(), 0);
    EXPECT_EQ(p_vector.size(), converter.base_vector_.size());
    EXPECT_EQ(p_vector, converter.base_vector_);
}

///
/// @brief Test that p_vector is updated correctly when
/// get_converted is invoked, base_vector_ is not empty, and (vector) p_vector is empty
///
/// Expected:
/// - base_vector_.size() matched to the expected output
/// - p_vector.size() matched to the expected output
/// - p_vector is equals to the base_vector_
///
TEST_F(VectorConverterImplTest, GetConvertedVectorNonEmptyBaseEmptyPVector)
{
    // Test Parameters
    vector_converter_impl converter;
    ara::core::Vector<uint8_t> p_vector;
    ara::core::Vector<uint8_t> new_base_vec{0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09,
                                            0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19};

    converter.base_vector_.insert(converter.base_vector_.end(), new_base_vec.begin(), new_base_vec.end());
    converter.get_converted(p_vector);

    EXPECT_EQ(converter.base_vector_.size(), 20);
    EXPECT_EQ(p_vector.size(), 20);
    EXPECT_EQ(p_vector, converter.base_vector_);
}

///
/// @brief Test that p_vector is updated correctly when
/// get_converted is invoked, base_vector_ is not empty, and (vector) p_vector is not empty
///
/// Expected:
/// - base_vector_.size() matched to the expected output
/// - p_vector.size() matched to the expected output
/// - p_vector is equals to the expected_p_vector
///
TEST_F(VectorConverterImplTest, GetConvertedVectorNonEmptyBaseNonEmptyPVector)
{
    // Test Parameters
    vector_converter_impl converter;
    ara::core::Vector<uint8_t> p_vector{0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09,
                                        0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19};
    ara::core::Vector<uint8_t> new_base_vec{0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29,
                                            0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39};

    ara::core::Vector<uint8_t> expected_p_vector;
    expected_p_vector.insert(expected_p_vector.end(), p_vector.begin(), p_vector.end());
    expected_p_vector.insert(expected_p_vector.end(), new_base_vec.begin(), new_base_vec.end());

    converter.base_vector_.insert(converter.base_vector_.end(), new_base_vec.begin(), new_base_vec.end());
    converter.get_converted(p_vector);

    EXPECT_EQ(converter.base_vector_.size(), 20);
    EXPECT_EQ(p_vector.size(), 40);
    EXPECT_EQ(p_vector, expected_p_vector);
}

///
/// @brief Test that p_vector is updated correctly when
/// set_converted is invoked, base_vector_ is empty, and (vector) p_vector is empty
///
/// Expected:
/// - base_vector_.size() matched to the expected output
/// - p_vector.size() matched to the expected output
/// - p_vector is equals to the base_vector_
///
TEST_F(VectorConverterImplTest, SetConvertedVectorEmptyBaseEmptyPVector)
{
    // Test Parameters
    vector_converter_impl converter;
    ara::core::Vector<uint8_t> p_vector;

    EXPECT_EQ(converter.base_vector_.size(), 0);

    converter.set_converted(p_vector);

    EXPECT_EQ(converter.base_vector_.size(), 0);
    EXPECT_EQ(p_vector.size(), converter.base_vector_.size());
    EXPECT_EQ(p_vector, converter.base_vector_);
}

///
/// @brief Test that p_vector is updated correctly when
/// set_converted is invoked, base_vector_ is not empty, and (vector) p_vector is empty
///
/// Expected:
/// - base_vector_.size() matched to the expected output
/// - p_vector.size() matched to the expected output
/// - p_vector is equals to the base_vector_
///
TEST_F(VectorConverterImplTest, SetConvertedVectorNonEmptyBaseEmptyPVector)
{
    // Test Parameters
    vector_converter_impl converter;
    ara::core::Vector<uint8_t> p_vector;
    ara::core::Vector<uint8_t> new_base_vec{0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09,
                                            0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19};
    converter.base_vector_.insert(converter.base_vector_.end(), new_base_vec.begin(), new_base_vec.end());

    converter.set_converted(p_vector);

    EXPECT_EQ(converter.base_vector_.size(), 20);
    EXPECT_EQ(p_vector.size(), 20);
    EXPECT_EQ(p_vector, converter.base_vector_);
}

///
/// @brief Test that p_vector is updated correctly when
/// set_converted is invoked, base_vector_ is not empty, and (vector) p_vector is not empty
///
/// Expected:
/// - base_vector_.size() matched to the expected output
/// - p_vector.size() matched to the expected output
/// - p_vector is equals to the base_vector_
///
TEST_F(VectorConverterImplTest, SetConvertedVectorNonEmptyBaseNonEmptyPVector)
{
    // Test Parameters
    vector_converter_impl converter;
    ara::core::Vector<uint8_t> p_vector(40, 0x01);
    ara::core::Vector<uint8_t> new_base_vec{0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09,
                                            0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19};
    converter.base_vector_.insert(converter.base_vector_.end(), new_base_vec.begin(), new_base_vec.end());

    converter.set_converted(p_vector);

    EXPECT_EQ(converter.base_vector_.size(), 20);
    EXPECT_EQ(p_vector.size(), 20);
    EXPECT_EQ(p_vector, converter.base_vector_);
}

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara
