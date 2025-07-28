// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2023 by ETAS GmbH. All rights reserved.
//
//  This file is property of ETAS GmbH.
//  Any unauthorized copy, use or distribution is an offensive act
//  against international law and may be prosecuted under federal law.
//  Its content is company confidential.
// =============================================================================

/// @file         ucm/app/swc/db_init.h
/// @brief
/// @copyright    ETAS GmbH 2023
/// @author       Maurizio Lanza
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_APP_SWC__DB_INIT_H_
#define UCM_AAP_LIBRARY__UCM_APP_SWC__DB_INIT_H_

#include "ucm/lib/fun/vector.h"
#include <utility>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/swc/db_init.h"

#include "ucm/lib/err/error.h"
#include "ucm/lib/fun/result.h"
#include "ucm/lib/fun/string.h"
#include "ucm/lib/pkg/mnf/model/manifest.h"
#include "ucm/lib/swc/fs/file_tree.h"
#include "ucm/lib/cfg/service.h"
#include "ucm/lib/swc/db/service.h"
#include "ucm/lib/pkg/mnf/service.h"

/// @addtogroup bosch_vrte_ucm_app_swc
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace app {
namespace swc {

/// @class DBInit
/// @ingroup bosch_vrte_ucm_app_swc
/// @brief Provide default implementation of DBInit.
///

class DBInit final : public lib::swc::DBInit
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_swc_db_init__handle, db_init);
    FRIEND_TEST(Test_swc_db_init__handle, db_init_empty);
    FRIEND_TEST(Test_swc_db_init__handle, db_init_db_inconsistent);
    FRIEND_TEST(Test_swc_db_init__handle, db_init_db_invalid_files);
    FRIEND_TEST(Test_swc_db_init__handle, db_init_db_invalid_manifest);
    FRIEND_TEST(Test_swc_db_init__handle, db_init_db_invalid_filepaths);
    FRIEND_TEST(Test_swc_db_init__handle, db_init_db_no_filepaths);

    FRIEND_TEST(Test_ucm_app_swc_db_init, get_manifests);
    FRIEND_TEST(Test_ucm_app_swc_db_init, is_db_initialized);
    FRIEND_TEST(Test_ucm_app_swc_db_init, create_check_file);
    FRIEND_TEST(Test_ucm_app_swc_db_init, parse_manifest);
    FRIEND_TEST(Test_ucm_app_swc_db_init, parse_filepaths);
    FRIEND_TEST(Test_ucm_app_swc_db_init, create_irecord);
    FRIEND_TEST(Test_ucm_app_swc_db_init, create_srecord);
    FRIEND_TEST(Test_ucm_app_swc_db_init, create_hrecord);
    FRIEND_TEST(Test_ucm_app_swc_db_init, create_frecord);
    FRIEND_TEST(Test_ucm_app_swc_db_init, create_db_records);
    FRIEND_TEST(Test_ucm_app_swc_db_init, scan_manifests);
    FRIEND_TEST(Test_ucm_app_swc_db_init, remove_manifests);
    FRIEND_TEST(Test_ucm_app_swc_db_init, setup);
#endif

public:
    /// @brief DBInit constructor
    /// @param cfg_service configuration service reference
    /// @param sdb_service SwC database service reference
    /// @param mnf_service Manifest service reference
    explicit DBInit(lib::cfg::Service& cfg_service,
                    lib::swc::db::Service& sdb_service,
                    lib::pkg::mnf::Service& mnf_service) noexcept;

    DBInit(DBInit&&)      = delete;
    DBInit(DBInit const&) = delete;

    DBInit& operator=(DBInit&&)      = delete;
    DBInit& operator=(DBInit const&) = delete;

    ~DBInit() = default;

    /// @brief SwC database initalization method
    /// @return error in case of failure
    lib::err::Error setup() noexcept override;

private:
    lib::cfg::Service& cfg_service_;
    lib::swc::db::Service& sdb_service_;
    lib::pkg::mnf::Service& mnf_service_;

    lib::fun::string db_init_check_file_{};
    lib::fun::string mnf_files_dir_{};
    lib::fun::vector<std::pair<lib::fun::string, lib::fun::string>>
        mnf_files_{};
    bool invalid_file_pair_{false};

    /// @brief checks if SwC is correctly initialized or inconsistent
    /// @return error in case of inconsistency, bool value if ok
    lib::fun::Result<bool, lib::err::Error> is_db_initialized() noexcept;

    /// @brief creates db_init_check file
    /// @return error in case of failure
    lib::err::Error create_check_file() noexcept;

    /// @brief scans the manifests directory for manifest files
    /// @return error in case of failure
    lib::err::Error scan_manifests() noexcept;

    /// @brief Parses the manifest file
    /// @param mnf_file
    /// @return manifest object or error in case of failure
    lib::fun::Result<lib::pkg::mnf::Manifest, lib::err::Error>
    parse_manifest(const lib::fun::string& mnf_file) noexcept;

    /// @brief Parses filepaths file
    /// @param fps_file
    /// @return list of file paths or error in case of failure
    lib::fun::Result<lib::swc::fs::FileTree, lib::err::Error>
    parse_filepaths(const lib::fun::string& fps_file) noexcept;

    /// @brief Creates SwC DB IRecord
    /// @param mnf
    /// @return IRecord
    lib::fun::Result<lib::swc::IRecord, lib::err::Error>
    create_irecord(const lib::pkg::mnf::Manifest& mnf) noexcept;

    /// @brief Creates SwC DB SRecord
    /// @param mnf
    /// @return SRecord
    lib::swc::SRecord
    create_srecord(const lib::pkg::mnf::Manifest& mnf) noexcept;

    /// @brief Creates SwC DB HRecord
    /// @param mnf
    /// @return HRecord
    lib::swc::HRecord
    create_hrecord(const lib::pkg::mnf::Manifest& mnf) noexcept;

    /// @brief Creates SwC DB FRecord
    /// @param mnf
    /// @param fps
    /// @return FRecord
    lib::swc::FRecord create_frecord(const lib::pkg::mnf::Manifest& mnf,
                                     lib::swc::fs::FileTree&& fps) noexcept;

    /// @brief Commits records to the SwC DB
    /// @param mnf
    /// @param fps
    /// @return error in case of failure
    lib::err::Error create_db_records(lib::pkg::mnf::Manifest&& mnf,
                                      lib::swc::fs::FileTree&& fps) noexcept;

    /// @brief Removes manifest files
    /// @return error in case of failure
    lib::err::Error remove_manifests() noexcept;

    /// @brief Returns the list of scanned manifest/filepaths pairs
    /// @return list of scanned manifest/filepaths pairs
    lib::fun::vector<std::pair<lib::fun::string, lib::fun::string>>
    get_manifests() noexcept;
};

}  // namespace swc
}  // namespace app
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_APP_SWC__DB_INIT_H_
