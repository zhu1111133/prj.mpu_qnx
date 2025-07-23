//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         src/ucm/lib/arc/archive.h
/// @brief
/// @copyright    Robert Bosch GmbH 2020
/// @author       Hans Berghaell
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_ARC_ARCHIVE_H_
#define UCM_AAP_LIBRARY_LIB_ARC_ARCHIVE_H_

#include "ucm/lib/types.h"

#include <functional>
#include <mutex>
#include <memory>
#include "ucm/lib/fun/string.h"
#include "ucm/lib/fun/vector.h"

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace arc {

class Archive
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_Lib_Arc_Archive, Simple);
#endif

public:
    struct Item
    {
        fun::string path{};
        std::size_t size{0U};
    };
    using List            = fun::vector<Item>;
    using cb_loop_items_t = std::function<bool(const Item& item)>;
    using cb_cancel_t     = std::function<bool(void)>;
    using cb_byte_count_t = std::function<void(size_t)>;

    virtual ~Archive() = default;

    /// @brief Open archive
    /// @param [in] None.
    /// @return void.
    virtual bool open(const fun::string& path) = 0;

    /// @brief Extract archive
    /// @param [in] glob of type fun::string.
    /// @return void.
    virtual bool close() = 0;

    /// @brief Extract archive
    /// @param [in] glob of type fun::string.
    /// @return void.
    virtual bool extract(fun::string const&) = 0;

    /// @brief Returns the sum of the sizes of all files inside the archive
    /// @param [in] None
    /// @return The sum of the sizes of all files in the archive
    virtual std::size_t size() = 0;

    /// @brief Loop over all items in the archive
    /// @param [in] cb Callback function to be called over all items
    /// @return If the operation was successfull
    virtual bool loop_items(cb_loop_items_t cb) = 0;

    /// @brief Extracts the complete archive
    /// @param [in] None
    /// @return If the extraction was successfull
    bool extract_all();

    /// @brief Sets the bytecount callback
    /// @param [in] cbp callback to get bytecount progess
    /// @return void
    void cb_byte_count(cb_byte_count_t cbp);

    /// @brief Sets the cancel callback
    /// @param [in] cbc callback to cancel the extraction
    /// @return void
    void cb_cancel(cb_cancel_t cbc);

    /// @brief Sets the target root path for the archive
    /// @param [in] glob of type fun::string.
    /// @return If the operation was successfull
    bool root(fun::string const& path);

    /// @brief Get the target root path
    /// @param [in] None
    /// @return The target root path
    fun::string root() const;

protected:
    Archive()                          = default;
    Archive(Archive const&)            = delete;
    Archive(Archive&&) noexcept        = delete;
    Archive& operator=(Archive const&) = delete;
    Archive& operator=(Archive&&)      = delete;

    fun::string root_{};
    fun::string path_{};
    cb_byte_count_t cb_byte_count_{};
    cb_cancel_t cb_cancel_{};
};

}  // namespace arc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_ARC_ARCHIVE_H_
