//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/utl/tmpfile.h
/// @brief
/// @copyright    Robert Bosch GmbH 2018
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UTL_TMPFILE_H_
#define UCM_AAP_LIBRARY_LIB_UTL_TMPFILE_H_

#include "ucm/lib/fun/string.h"
#include <cstdint>

#include "ucm/mock/sequence.h"
#include "ucm/lib/utl/file.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace utl {

class TmpFile : public File, protected ucm::mock::Sequence
{
public:
    explicit TmpFile(const fun::string& templ, bool autodel = true)
        : File(autodel)
    {}

    explicit TmpFile(off_t size, const fun::string&, bool autodel = true)
        : File(autodel), size_(size)
    {}

    TmpFile(const TmpFile&)            = delete;
    TmpFile& operator=(const TmpFile&) = delete;

    TmpFile(TmpFile&&)            = default;
    TmpFile& operator=(TmpFile&&) = default;

    ~TmpFile() = default;

    static std::pair<int, fun::string>
    TmpFile::make(const fun::string& templ, off_t len)
    {
        return pop < std::pair<int, fun::string>();
    }

    std::size_t size_{0U};
};

}  // namespace utl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif /* UCM_AAP_LIBRARY_LIB_UTL_TMPFILE_H_ */
