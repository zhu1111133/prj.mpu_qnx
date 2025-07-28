//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//=============================================================================

/// @file         src/ucm/lib/cfg/fbs/flat_cfg.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Ashwin Kumar K VR
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_cfg

#ifndef UCMS_PLATFORM__UCM_APP_CFG_FBS__FLAT_CFG_H_
#define UCMS_PLATFORM__UCM_APP_CFG_FBS__FLAT_CFG_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include <ostream>
#include "ucm/lib/cfg/fbs/flatcfg_include.h"

// RULECHECKER_comment(1, 5, check_pragma_usage, "AZB-59047 - suppressed warnings from auto generated files", false);
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"
#pragma GCC diagnostic ignored "-Wctor-dtor-privacy"
#include "ucm/gen/flatc/ucms_flatcfg_generated.h"
#pragma GCC diagnostic pop

/// @addtogroup bosch_vrte_ucm_lib_cfg
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace cfg {
namespace fbs {

/// @class Flatcfg flat_cfg.h ucm/lib/cfg/fbs/flat_cfg.h
/// @ingroup bosch_vrte_ucm_lib_cfg
/// @brief
///
class Flatcfg final
{
    // coverity[autosar_cpp14_m0_1_8_violation:FALSE]:#68036 This is used as Deleter, default deleter will deallocate UCMSFlatBuffer::UCMSEcuCfg,which is not expected;
    static void phony_free(const UCMSFlatBuffer::UCMSEcuCfg*) {}

    using pointer_type = std::unique_ptr<const UCMSFlatBuffer::UCMSEcuCfg,
                                         decltype(&phony_free)>;

public:
    using EcuCfgType = UCMSFlatBuffer::UCMSEcuCfg;

    explicit Flatcfg() noexcept;
    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    Flatcfg(Flatcfg&&) noexcept = default;

    /// @brief Copy constructor (deleted)
    Flatcfg(const Flatcfg&) = delete;

    Flatcfg& operator=(Flatcfg&&) = default;

    /// @brief Copy assignment operator (deleted)
    Flatcfg& operator=(const Flatcfg&) = delete;

    ~Flatcfg() = default;

    /// @brief Check if the Flatcfg is valid
    /// @return True if valid, false otherwise
    bool isvalid() const noexcept;

    /// @brief reference
    /// @return reference to flatbuffer data
    const UCMSFlatBuffer::UCMSEcuCfg& get() const noexcept
    {
        return *pointer_.get();
    }

    /// @brief Overloaded call operator to get a const reference
    /// @return reference to flatbuffer data
    const UCMSFlatBuffer::UCMSEcuCfg& operator()() const noexcept
    {
        return *pointer_.get();
    }

    /// @brief This method uses flatcfg library, performs following operations:
    ///
    /// Retrieve the software cluster list.
    /// Performs error checking to ensure that the list is not NULL and not empty.
    /// Load the configuration for the first software cluster in the list.
    /// If any of these steps fail, an error is logged, and the method returns false.
    ///
    /// Upon success, the parsed configuration is stored within the class, and the method returns true.
    ///
    /// @return True if parsing is successful, false otherwise
    bool parse() noexcept;

private:
    bool valid_{false};
    pointer_type pointer_{nullptr, &phony_free};
    std::shared_ptr<void> swc_result_value_;
};

}  // namespace fbs
}  // namespace cfg
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  //UCMS_PLATFORM__UCM_APP_CFG_FBS__FLAT_CFG_H_
