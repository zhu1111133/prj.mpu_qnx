//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/pkg/bin/service.h
/// @brief        Binary SWP processing service.
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2021
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_pkg_bin

#ifndef UCM_AAP_LIBRARY__UCM_LIB_PKG_BIN__SERVICE_H_
#define UCM_AAP_LIBRARY__UCM_LIB_PKG_BIN__SERVICE_H_

#include <array>
#include <memory>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/buf/array.h"
#include "ucm/lib/app/service.h"
#include "ucm/lib/pkg/bin/handle.h"
#include "ucm/lib/pkg/bin/factory.h"
#include "ucm/lib/upd/swpackage.h"
#include "ucm/lib/fun/result.h"
#include "ucm/lib/fun/vector.h"
#include "ucm/lib/err/error.h"

/// @addtogroup bosch_vrte_ucm_lib_pkg_bin
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace pkg {
namespace bin {

/// @class Service service.h ucm/lib/pkg/bin/service.h
/// @ingroup bosch_vrte_ucm_lib_pkg_bin
/// @brief Facade class for the binary SWP format processing.
///
/// The service provided by the SWP facility is started and stopped during
/// the standard UCM core module initialisation. Any factory registration
/// has to be done during the UCM modules initialisation phases and is not
/// allowed to happen once UCM is declared running.
///
class Service final : public app::Service
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_pkg_bin__service, setup_nolock);
    FRIEND_TEST(Test__ucm_lib_pkg_bin__service, startoff_nolock);
    FRIEND_TEST(Test__ucm_lib_pkg_bin__service, shutdown_nolock);
    FRIEND_TEST(Test__ucm_lib_pkg_bin__service, factory_not_found);
    FRIEND_TEST(Test__ucm_lib_pkg_bin__service, factory_found);
    FRIEND_TEST(Test__ucm_lib_pkg_bin__service, factory_not_supported);
    FRIEND_TEST(Test__ucm_lib_pkg_bin__service, process_tag);
#endif

    using Base       = app::Service;
    using ABlockBuff = buf::Array<AuthBlock::fixed_size()>;

public:
    /// @brief Construct the SWP Service object.
    explicit Service() noexcept;

    Service(Service&&)      = delete;
    Service(Service const&) = delete;

    Service& operator=(Service&&)      = delete;
    Service& operator=(Service const&) = delete;

    ~Service() = default;

    /// @brief Feed data to the SWP processing context.
    ///
    /// @param[in] handle The context handle for the SWP service.
    /// @param[in] buff Buffer containing (part of) the SWP.
    /// @param[in] isize The size of the buffer.
    /// @param[out] osize Size of the data consumed from the buffer.
    /// @return ErrorValue::Ok if a valid AuthTag start is detected.
    /// @return ErrorValue::kContinuation if no sufficient data for the initial
    /// detection is available.
    /// @return Any other error which could happen during the processing.
    ///
    lib::err::Error process_feed(const Handle& handle, const void* buff,
                                 size_t isize, size_t& osize) noexcept;

    /// @brief Feed data to the authentication tag instance.
    ///
    lib::err::Error process_load(const fun::string& swpfile) noexcept;

    /// @brief Check if the authentication tag need more data.
    ///
    /// @return true, if the authentication tag buffer is ready.
    /// @return false, if the authentication tag buffer is NOT ready.
    ///
    static bool process_tag_ready(const lib::err::Error&) noexcept;

    /// @brief Check if the authentication tag has an error condition.
    ///
    /// @return true, if the authentication tag has no error condition.
    /// @return false, if the authentication tag has error condition.
    ///
    static bool process_tag_check(const lib::err::Error&) noexcept;

    /// @brief Processes a software package.
    ///
    /// This function takes an ID, an output directory, a list of software package files, and the size of the package.
    /// It then processes the software package and returns a Result object containing either a unique pointer to the processed SWP_Process object or an error.
    ///
    /// @param [in] id The ID of the software package to be processed.
    /// @param [in] outdir The directory where the processed software package will be output.
    /// @param [in] swpfiles A list of files composing the software package.
    /// @param [in] pkg_sz The size of the software package.
    /// @return Returns a Result object containing either a unique pointer to the processed SWP_Process object or an error.
    lib::fun::Result<std::unique_ptr<SWP_Process>, lib::err::Error>
    swp_process(id_type id, const fun::string& outdir,
                lib::pkg::bin::SWP_Process::PackageBlockFiles&& swpfiles,
                size_t pkg_sz) noexcept;

    /// @brief Register a Factory which creates a SWP processor.
    ///
    /// The method should be called only during the modules <b>setup</b> phase
    /// as there is no concurrent access protection in place.
    ///
    /// @param[in] factory A unique pointer to the base Factory class.
    ///
    lib::err::Error
    register_factory(std::unique_ptr<Factory>&& factory) noexcept;

protected:
    bool setup_nolock() noexcept override;
    bool startoff_nolock() noexcept override;
    bool shutdown_nolock() noexcept override;

private:
    /// @brief Initial buffer for the authentication tag.
    ABlockBuff tagbuff_{};

    /// @brief SWP service synchronisation mutex.
    ///
    /// The mutex is locked during:
    /// - SWP Factory registration.
    /// - SWP Factory selection.
    /// - Creation of a SWP_Process object.
    mutable std::mutex mutex_{};

    /// @brief An array to hold the SWP objects Factory instances.
    ///
    /// @note The array is limited to UCMS_MODULES_NUMBER as it is only logical
    /// one module to register only one Factory and deal internally how and
    /// with what parsers should be created.
    ///
    /// @note UCMS_MODULES_NUMBER is set at build time as CMake exported
    /// variable.
    ///
    std::array<std::unique_ptr<Factory>, UCMS_MODULES_NUMBER> factories_{};

    /// @brief Select a SWP Factory.
    ///
    Factory* factory(const AuthBlock& ablock) noexcept;

    /// @brief Select a SWP Factory.
    ///
    Factory* factory(uint32_t vendor, uint32_t format) noexcept;
};

inline bool Service::process_tag_ready(const lib::err::Error& err) noexcept
{
    return err.value() == lib::err::ARACode::Ok;
}

inline bool Service::process_tag_check(const lib::err::Error& err) noexcept
{
    return (err.value() == lib::err::ARACode::Ok) or
           (err.value() == lib::err::ARACode::ServiceBusy);
}

}  // namespace bin
}  // namespace pkg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_PKG_BIN__SERVICE_H_
