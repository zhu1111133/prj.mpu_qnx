//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         src/ucm/lib/aec/archive.h
/// @brief
/// @copyright    Robert Bosch GmbH 2020
/// @author       Hans Berghaell
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_ARC_ARCHIVE_H_
#define UCM_AAP_LIBRARY_LIB_ARC_ARCHIVE_H_

#include <mutex>
#include <memory>
#include "ucm/lib/fun/string.h"
#include "ucm/lib/fun/vector.h"
#include <functional>

#include "ucm/mock/sequence.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace arc {

class Archive : virtual protected ucm::mock::Sequence
{
public:
    struct Item
    {
        fun::string path;
        std::size_t size;
    };
    using List            = fun::vector<Item>;
    using cb_loop_items_t = std::function<bool(const Item& item)>;
    using cb_cancel_t     = std::function<bool(void)>;
    using cb_progress_t   = std::function<void(uint8_t)>;
    using cb_byte_count_t = std::function<void(size_t)>;

    virtual ~Archive(){};

    virtual bool open(const fun::string&)       = 0;
    virtual bool close()                        = 0;
    virtual bool extract(fun::string const&)    = 0;
    virtual std::size_t size()                  = 0;
    virtual bool loop_items(cb_loop_items_t cb) = 0;

    bool extract_all() { return pop<bool>(); }
    void cb_progress(cb_progress_t){};
    void cb_byte_count(cb_byte_count_t){};
    void cb_cancel(cb_cancel_t){};
    bool root(fun::string const&) { return pop<bool>(); }
    fun::string root();

protected:
    Archive()                          = default;
    Archive(Archive const&)            = delete;
    Archive(Archive&&) noexcept        = delete;
    Archive& operator=(Archive const&) = delete;
    Archive& operator=(Archive&&)      = delete;

    fun::string root_{};
    fun::string path_{};
    cb_progress_t cb_progress_{};
    cb_byte_count_t cb_byte_count_{};
    cb_cancel_t cb_cancel_{};
};

}  // namespace arc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_ARC_ARCHIVE_H_
