//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      ObjectStorage_UT.cpp
/// @brief     test cases of "ObjectStorage" class
/// @author    Thomas MIKHAEL
//=============================================================================

#include "gtest/gtest.h"
#include <stdlib.h>
#include <string>

// Unit Under Test
#define private public
#include "utils/ObjectStorage.hpp"
#undef private

namespace com
{
namespace testing
{
/**
 * \brief TestSample class.
 *
 */
struct alignas(sizeof(size_t) * 2U) TestSample
{
    TestSample()
    {
        valid = true;
    }

    ~TestSample()
    {
        valid = false;
    }

    volatile bool valid; ///< Variable which is false for a deconstructed and true for a constructed object
};

#define STORAGE_SIZE 5U

class ObjectStorageTest : public ::testing::Test
{
public:
    using SampleType = TestSample;

    ObjectStorageTest()
    {
        objectStorage_ = new (utils::ObjectStorage<STORAGE_SIZE, SampleType>);
    }

    ~ObjectStorageTest()
    {
        delete objectStorage_;
    }

    utils::ObjectStorage<STORAGE_SIZE, SampleType>* objectStorage_;
};

// Fill up Container until no space is left
///< dt>Description</dt><dd>Test filling the storage by allocating new freeObjects</dd>
///< dt>Expected result</dt><dd>return the current number of used storage and the status of the storage isFull().
///< getSampleAllocateePtr() return nullptr if full</dd>
TEST_F(ObjectStorageTest, AllocateeUntilFull)
{
    // Check that everything is empty
    ASSERT_EQ(STORAGE_SIZE, objectStorage_->getSize());
    ASSERT_EQ(0U, objectStorage_->getUsed());
    ASSERT_FALSE(objectStorage_->isFull());

    auto sample0 = objectStorage_->getSampleAllocateePtr();
    ASSERT_TRUE(sample0);
    ASSERT_EQ(1U, objectStorage_->getUsed());
    auto sample1 = objectStorage_->getSampleAllocateePtr();
    ASSERT_TRUE(sample1);
    ASSERT_EQ(2U, objectStorage_->getUsed());
    auto sample2 = objectStorage_->getSampleAllocateePtr();
    ASSERT_TRUE(sample2);
    ASSERT_EQ(3U, objectStorage_->getUsed());
    auto sample3 = objectStorage_->getSampleAllocateePtr();
    ASSERT_TRUE(sample3);
    ASSERT_EQ(4U, objectStorage_->getUsed());
    auto sample4 = objectStorage_->getSampleAllocateePtr();
    ASSERT_TRUE(sample4);
    ASSERT_EQ(5U, objectStorage_->getUsed());

    // Storage should be full now
    ASSERT_TRUE(objectStorage_->isFull());
    auto sample5 = objectStorage_->getSampleAllocateePtr();
    ASSERT_FALSE(sample5);
}

// Fill up Container until no space is left
///< dt>Description</dt><dd>Test filling the storage by allocating new freeObjects</dd>
///< dt>Expected result</dt><dd>return the current number of used storage and the status of the storage isFull().
///< getLoanedPtr() return nullptr if full</dd>
TEST_F(ObjectStorageTest, LoanedUntilFull)
{
    // Check that everything is empty
    ASSERT_EQ(STORAGE_SIZE, objectStorage_->getSize());
    ASSERT_EQ(0U, objectStorage_->getUsed());
    ASSERT_FALSE(objectStorage_->isFull());

    auto sample0 = objectStorage_->getLoanedPtr();
    ASSERT_TRUE(sample0);
    ASSERT_EQ(1U, objectStorage_->getUsed());
    auto sample1 = objectStorage_->getLoanedPtr();
    ASSERT_TRUE(sample1);
    ASSERT_EQ(2U, objectStorage_->getUsed());
    auto sample2 = objectStorage_->getLoanedPtr();
    ASSERT_TRUE(sample2);
    ASSERT_EQ(3U, objectStorage_->getUsed());
    auto sample3 = objectStorage_->getLoanedPtr();
    ASSERT_TRUE(sample3);
    ASSERT_EQ(4U, objectStorage_->getUsed());
    auto sample4 = objectStorage_->getLoanedPtr();
    ASSERT_TRUE(sample4);
    ASSERT_EQ(5U, objectStorage_->getUsed());

    // Storage should be full now
    ASSERT_TRUE(objectStorage_->isFull());
    auto sample5 = objectStorage_->getLoanedPtr();
    ASSERT_FALSE(sample5);
}

// Fill up Container until no space is left
///< dt>Description</dt><dd>Test filling the storage by allocating new freeObjects</dd>
///< dt>Expected result</dt><dd>return the current number of used storage and the status of the storage isFull().
///< getLoanedPtr() return nullptr if full</dd>
TEST_F(ObjectStorageTest, MixedUntilFull)
{
    // Check that everything is empty
    ASSERT_EQ(STORAGE_SIZE, objectStorage_->getSize());
    ASSERT_EQ(0U, objectStorage_->getUsed());
    ASSERT_FALSE(objectStorage_->isFull());

    auto sample0 = objectStorage_->getSampleAllocateePtr();
    ASSERT_TRUE(sample0);
    ASSERT_EQ(1U, objectStorage_->getUsed());
    auto sample1 = objectStorage_->getLoanedPtr();
    ASSERT_TRUE(sample1);
    ASSERT_EQ(2U, objectStorage_->getUsed());
    auto sample2 = objectStorage_->getSampleAllocateePtr();
    ASSERT_TRUE(sample2);
    ASSERT_EQ(3U, objectStorage_->getUsed());
    auto sample3 = objectStorage_->getLoanedPtr();
    ASSERT_TRUE(sample3);
    ASSERT_EQ(4U, objectStorage_->getUsed());
    auto sample4 = objectStorage_->getSampleAllocateePtr();
    ASSERT_TRUE(sample4);
    ASSERT_EQ(5U, objectStorage_->getUsed());

    // Storage should be full now
    ASSERT_TRUE(objectStorage_->isFull());
    auto sample5 = objectStorage_->getLoanedPtr();
    ASSERT_FALSE(sample5);
}

// Check correct calling of sample constructor and destructor
///< dt>Description</dt><dd>Test reset object</dd>
///< dt>Expected result</dt><dd>Flag 'valid' of the object is set correctly after construction and after destruction.</dd>
TEST_F(ObjectStorageTest, SampleAlocateeCtorDtor)
{
    // Container should be empty
    ASSERT_EQ(STORAGE_SIZE, objectStorage_->getSize());
    ASSERT_EQ(0U, objectStorage_->getUsed());
    ASSERT_FALSE(objectStorage_->isFull());

    {
        auto sample = objectStorage_->getSampleAllocateePtr();
        ASSERT_TRUE(sample);
        ASSERT_EQ(sample.get(), reinterpret_cast<SampleType*>(&objectStorage_->storage_[0]));
        ASSERT_TRUE(reinterpret_cast<SampleType*>(&objectStorage_->storage_[0])->valid);
        ASSERT_EQ(1U, objectStorage_->getUsed());
    }
    // Sample is out of scope and the object should be reseted
    ASSERT_FALSE(reinterpret_cast<SampleType*>(&objectStorage_->storage_[0])->valid);
    ASSERT_EQ(0U, objectStorage_->getUsed());
}

// Check correct calling of sample constructor and destructor
///< dt>Description</dt><dd>Test reset object</dd>
///< dt>Expected result</dt><dd>Flag 'valid' of the object is set correctly after construction and after destruction.</dd>
TEST_F(ObjectStorageTest, LoanedCtorDtor)
{
    // Container should be empty
    ASSERT_EQ(STORAGE_SIZE, objectStorage_->getSize());
    ASSERT_EQ(0U, objectStorage_->getUsed());
    ASSERT_FALSE(objectStorage_->isFull());

    {
        auto sample = objectStorage_->getLoanedPtr();
        ASSERT_TRUE(sample);
        ASSERT_EQ(sample.get(), reinterpret_cast<SampleType*>(&objectStorage_->storage_[0]));
        ASSERT_TRUE(reinterpret_cast<SampleType*>(&objectStorage_->storage_[0])->valid);
        ASSERT_EQ(1U, objectStorage_->getUsed());
    }
    // Sample is out of scope and the object should be reseted
    ASSERT_FALSE(reinterpret_cast<SampleType*>(&objectStorage_->storage_[0])->valid);
    ASSERT_EQ(0U, objectStorage_->getUsed());
}

// Check correct calling of sample constructor and destructor
///< dt>Description</dt><dd>Test reset object</dd>
///< dt>Expected result</dt><dd>Flag 'valid' of the object is set correctly after construction and after destruction.</dd>
TEST_F(ObjectStorageTest, MixedCtorDtor)
{
    // Container should be empty
    ASSERT_EQ(STORAGE_SIZE, objectStorage_->getSize());
    ASSERT_EQ(0U, objectStorage_->getUsed());
    ASSERT_FALSE(objectStorage_->isFull());

    {
        auto sample = objectStorage_->getSampleAllocateePtr();
        ASSERT_TRUE(sample);
        ASSERT_EQ(sample.get(), reinterpret_cast<SampleType*>(&objectStorage_->storage_[0]));
        ASSERT_TRUE(reinterpret_cast<SampleType*>(&objectStorage_->storage_[0])->valid);
        ASSERT_EQ(1U, objectStorage_->getUsed());

        auto sample1 = objectStorage_->getLoanedPtr();
        ASSERT_TRUE(sample1);
        ASSERT_EQ(sample1.get(), reinterpret_cast<SampleType*>(&objectStorage_->storage_[1]));
        ASSERT_TRUE(reinterpret_cast<SampleType*>(&objectStorage_->storage_[1])->valid);
        ASSERT_EQ(2U, objectStorage_->getUsed());
    }

    // Samples are out of scope and the objects should be reseted
    ASSERT_FALSE(reinterpret_cast<SampleType*>(&objectStorage_->storage_[0])->valid);
    ASSERT_FALSE(reinterpret_cast<SampleType*>(&objectStorage_->storage_[1])->valid);
    ASSERT_EQ(0U, objectStorage_->getUsed());
}

int main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

} // namespace testing
} // namespace com