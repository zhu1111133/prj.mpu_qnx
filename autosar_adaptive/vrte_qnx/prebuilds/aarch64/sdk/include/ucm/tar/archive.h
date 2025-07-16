//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/tar/archive.h
/// @brief        Definition of base class
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Rocco Lamberto
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_tar

#ifndef UCMS_SAFE_TAR__UCM_TAR__ARCHIVE_H_
#define UCMS_SAFE_TAR__UCM_TAR__ARCHIVE_H_

#include <functional>

#include "ucm/tar/fun/string.h"
#include "ucm/tar/fun/vector.h"
#include "ucm/tar/err/error.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace tar {

/// @brief List of errors handled by SafeTAR

struct KeyValuePair
{
    fun::string key{};
    fun::string value{};
};

struct FileInfo
{
    fun::string filename{};
    fun::string path{};
    uint32_t mode{0U};
    uint64_t file_size{0U};
    fun::vector<KeyValuePair> pax_key_value_pairs{};
};

/// @brief Configuration structure containing parameters and callback functions
struct ConfPar
{
    /// @brief Name of the TAR archive
    fun::string arc_name{};

    /// @brief Destination path
    fun::string dst_path{};

    /// @brief Sandbox path
    fun::string sandbox_path{};

    /// @brief Size of the entire archive
    size_t archive_size{};

    /// @brief Cancels the archive extraction
    /// @return it true, cancel the archive extraction
    std::function<bool(void)> cb_cancel{};

    /// @brief Sets the current number of byte of the archive processed
    std::function<void(const size_t)> cb_byte_count{};

    /// @brief Callback to get file attributes from files in the archive
    std::function<void(const FileInfo&)> cb_file_processed{};
};

/// @class IArchive archive.h ucm/tar/archive.h
/// @ingroup bosch_vrte_ucm_tar
/// @brief The class define the interface of component to read/unpack archive, as TAR for instance.
///
/// The interface class describes methods to unpack and check an archive
///
class IArchive
{
public:
    explicit IArchive() = default;
    virtual ~IArchive() = default;

    /// @brief Performs the unpack of the TAR archive
    /// @param pnt_blk is the pointer to the current block of archive
    /// @param size_inp of input block
    /// @return result of current processing
    virtual err::Error unpack(const char* pnt_blk, std::size_t size_inp) = 0;

    IArchive(IArchive&&)                 = delete;
    IArchive(IArchive const&)            = delete;
    IArchive& operator=(IArchive const&) = delete;
    IArchive& operator=(IArchive&&)      = delete;
};

}  // namespace tar
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_SAFE_TAR__UCM_TAR__ARCHIVE_H_
