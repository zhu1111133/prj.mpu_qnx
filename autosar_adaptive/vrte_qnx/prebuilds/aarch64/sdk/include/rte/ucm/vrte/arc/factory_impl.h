// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH and ETAS GmbH.
//  Any unauthorized copy, use or distribution is an offensive act
//  against international law and may be prosecuted under federal law.
//  Its content is company confidential.
// =============================================================================

/// @file         ucm/vrte/arc/factory_impl.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       dsh8cob
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_vrte_arc

#ifndef UCM_AAP_PROCESSING_VRTE_UCM_VRTE_ARC_FACTORY_IMPL_H_
#define UCM_AAP_PROCESSING_VRTE_UCM_VRTE_ARC_FACTORY_IMPL_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/arc/factory.h"

/// @addtogroup bosch_vrte_ucm_vrte_arc
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace vrte {
namespace arc {

/// @brief Archive service factory implementation

class FactoryImpl final : public ucm::lib::arc::Factory
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_vrte_arc__FactoryImpl, TEST__CTor);
#endif

public:
    explicit FactoryImpl() noexcept = default;

    FactoryImpl(FactoryImpl&&)      = default;
    FactoryImpl(FactoryImpl const&) = default;
    // RULECHECKER_comment(1, 2, check_inherited_member_function_hidden, "AZB-58869 - the operator overloading would be re-defined implicitly if not specified and it is not hidden over the hierarchy", false);
    FactoryImpl& operator=(FactoryImpl&&)      = default;
    FactoryImpl& operator=(FactoryImpl const&) = default;

    virtual ~FactoryImpl() = default;

    /// @brief Function to check supported archive type.
    /// @param [in] archive type.
    /// @return bool TRUE if supported else FALSE.
    bool is_supported(ucm::lib::fun::string const&) noexcept override;

    /// @brief Return a Archive of specified type.
    /// @param [in] archive type.
    /// @return A unique pointer to a Archive that implements Archive API.
    /// @throws std::runtime_error if unsupported Archive type passed.
    std::unique_ptr<ucm::lib::arc::Archive>
    archive(ucm::lib::fun::string const&) override;
};

}  // namespace arc
}  // namespace vrte
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_PROCESSING_VRTE_UCM_VRTE_ARC_FACTORY_IMPL_H_
