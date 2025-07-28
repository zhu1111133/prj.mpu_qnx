#include <flatbuffers/flatbuffers.h>

#include <gtest/gtest.h>

#include <cstdlib>
#include <type_traits>

class UtFbBufferRef : public testing::Test
{ };

namespace buffer_ref_ut
{

/// @brief Tests checking flatbuffers buffer ref functionality
///
/// @page BufferRefUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: FbBufferUnitTests
///      :id: TS_UT_BUFF_REF
///      :status: accepted
///      :tags: test_equi_class, test_interface
///
///  **Test Goal**
///
/// The flatbuffers::BufferRef class together with its methods are tested.
///
/// @endverbatim
/// @}

TEST_F(UtFbBufferRef, Base)
{
    // test
    using BaseT = flatbuffers::BufferRefBase;
    using DerivedT = flatbuffers::BufferRef<void>;
    EXPECT_TRUE((std::is_base_of<BaseT, DerivedT>::value));
}

TEST_F(UtFbBufferRef, Constructor_Null)
{
    // setup
    flatbuffers::BufferRef<void> buf {};

    // test
    EXPECT_EQ(buf.buf, nullptr);
    EXPECT_EQ(buf.len, 0);
    EXPECT_FALSE(buf.must_free);
}

TEST_F(UtFbBufferRef, Constructor_Normal)
{
    // setup
    flatbuffers::BufferRef<void> buf(nullptr, 20);

    // test
    EXPECT_EQ(buf.buf, nullptr);
    EXPECT_EQ(buf.len, 20);
    EXPECT_FALSE(buf.must_free);
}

TEST_F(UtFbBufferRef, Destructor_MustFree_False)
{
    // setup
    auto* ptr = reinterpret_cast<std::uint8_t*>(std::malloc(4));
    auto* buf = new flatbuffers::BufferRef<void>(ptr, 4);

    // test
    ASSERT_FALSE(buf->must_free);
    std::free(ptr);
    delete buf;  // if this fails, it should cause a double free assertion
}

TEST_F(UtFbBufferRef, Destructor_MustFree_True)
{
    // setup
    auto* ptr = reinterpret_cast<std::uint8_t*>(std::malloc(4));
    auto* buf = new flatbuffers::BufferRef<void>(ptr, 4);
    buf->must_free = true;

    // test
    ASSERT_TRUE(buf->must_free);
    delete buf;  // no real test we can do here (unless we override malloc ig)
}

TEST_F(UtFbBufferRef, GetRoot)
{
    // setup
    alignas(8) uint8_t data[4] {};
    flatbuffers::BufferRef<uint8_t> buf { data, 4 };

    // test
    EXPECT_EQ(data, buf.GetRoot());
}

TEST_F(UtFbBufferRef, Verify)
{
    // helper type
    struct T
    {
        uint8_t val;

        [[nodiscard]] const T*
        Verify(const flatbuffers::Verifier&) const noexcept
        {
            return this;
        }
    };

    // setup
    alignas(8) uint8_t data[4] {};
    flatbuffers::BufferRef<T> buf { data, 4 };

    // test
    EXPECT_FALSE(buf.Verify());
}

}  // namespace buffer_ref_ut
