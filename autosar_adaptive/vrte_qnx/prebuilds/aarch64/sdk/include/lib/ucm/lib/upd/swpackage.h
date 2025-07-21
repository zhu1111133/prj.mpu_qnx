//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/upd/swpackage.h
/// @brief
/// @copyright    Robert Bosch GmbH 2021
/// @author       dsh8cob
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UPD_SWPACKAGE_H_
#define UCM_AAP_LIBRARY_LIB_UPD_SWPACKAGE_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/error.h"
#include "ucm/lib/fun/string.h"
#include "ucm/lib/fun/vector.h"
#include "ucm/lib/err/error.h"
#include "ucm/lib/pkg/bin/swp_process.h"
#include "ucm/lib/pkg/mnf/model/manifest.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace upd {

/// @brief This is an method to extract artefacts and manifest

class SWPackage
{
#if defined(UCMS_GTEST_SOURCES)
    friend class SWPackageUT;
    FRIEND_TEST(Test__ucm_lib_upd_SWPackage, TEST__CTor);
#endif

public:
    using PackageBlockFiles = lib::pkg::bin::SWP_Process::PackageBlockFiles;
    using BlockId           = lib::pkg::bin::SWP_Process::BlockId;
    using ManifestResult =
        lib::fun::Result<lib::pkg::mnf::Manifest, lib::err::Error>;

    explicit SWPackage(const fun::string& outpath, PackageBlockFiles&& swpfiles,
                       size_t pkg_sz);

    SWPackage(SWPackage&&)      = delete;
    SWPackage(SWPackage const&) = delete;

    SWPackage& operator=(SWPackage&&)      = delete;
    SWPackage& operator=(SWPackage const&) = delete;

    virtual ~SWPackage() = default;

    /// @brief Verifies the software package.
    /// @return Returns an error object indicating the success or failure of the operation.
    virtual lib::err::Error swp_verify() noexcept = 0;

    /// @brief Verifies a specific block in the software package.
    /// @param id The ID of the block to be verified.
    /// @return Returns an error object indicating the success or failure of the operation.
    virtual lib::err::Error swp_verify_block(BlockId id) noexcept = 0;

    /// @brief Extracts the software package.
    /// @return Returns an error object indicating the success or failure of the operation.
    virtual lib::err::Error swp_extract() noexcept = 0;

    /// @brief Extracts a specific block from the software package.
    /// @param id The ID of the block to be extracted.
    /// @return Returns an error object indicating the success or failure of the operation.
    virtual lib::err::Error swp_extract_block(BlockId id) noexcept = 0;

    /// @brief Reloads an already processes the software package.
    /// @return Returns an error object indicating the success or failure of the operation.
    virtual lib::err::Error swp_reload() noexcept = 0;

    /// @brief Returns the manifest of the software package.
    /// @return Returns a string containing the manifest.
    const fun::string& manifest() const noexcept;

    /// @brief Returns the artefact at the specified index.
    /// @param idx The index of the artefact.
    /// @return Returns a string containing the artefact.
    const fun::string& artefact(size_t idx) const noexcept;

    /// @brief Creates a processor for the software package.
    /// @return Returns an error object indicating the success or failure of the operation.
    virtual lib::err::Error make_processor() noexcept = 0;

    /// @brief Returns a reference to the processor of the software package.
    /// @return Returns a reference to the processor.
    pkg::bin::SWP_Process& processor() noexcept;

    /// @brief Checks if the processor is valid.
    /// @return Returns a boolean indicating whether the processor is valid.
    bool is_processor_valid() const noexcept;

    /// @brief Gets the list of artefacts and save them internally. They can be accessed with artefact().
    /// @return Error object indicating the success or failure of the operation.
    virtual lib::err::Error swp_get_artefacts() noexcept = 0;

    /// @brief Returns the path of the output directory.
    /// @return The path of the output directory.
    const lib::fun::string& outpath() noexcept { return outpath_; };

    virtual SWPackage::ManifestResult load_manifest() noexcept = 0;

protected:
    fun::string outpath_;
    size_t pkg_sz_{};
    PackageBlockFiles files_;
    fun::string manifest_{};
    fun::vector<fun::string> artefacts_{};
    std::unique_ptr<pkg::bin::SWP_Process> processor_{};

    /// @brief Function to sort the artefacts.
    void sort_artefacts();

private:
    fun::string phony_{};
};

inline const fun::string& SWPackage::manifest() const noexcept
{
    return manifest_;
}

inline pkg::bin::SWP_Process& SWPackage::processor() noexcept
{
    return *processor_;
}

inline bool SWPackage::is_processor_valid() const noexcept
{
    return processor_.operator bool();
}

}  // namespace upd
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_UPD_SWPACKAGE_H_
