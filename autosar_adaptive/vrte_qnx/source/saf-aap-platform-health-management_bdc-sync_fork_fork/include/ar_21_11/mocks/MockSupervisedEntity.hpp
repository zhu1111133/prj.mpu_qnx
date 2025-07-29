//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// \copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=============================================================================

#ifndef ARA_PHM_MOCKSUPERVISEDENTITY_HPP_INCLUDED
#define ARA_PHM_MOCKSUPERVISEDENTITY_HPP_INCLUDED

#include "MockSupervisedEntityImplWrapper.hpp"
#include "ara/phm/supervised_entity.h"
#include "gmock/gmock.h"

namespace ara
{
namespace phm
{

/// @brief Google Mock of ara::phm::SupervisedEntity class
/// @note The following mock of ara::phm::SupervisedEntity class is currently NOT usable!
/// Since the class is defined as template with non virtual methods by Autosar.
/// This combination prohibites a overwrite of the actual implementation.
/// In addition a redirection to the mock class is also not possible as the template contains the function definition.
/// For further details please refer to GMock documentation:
/// https://google.github.io/googletest/gmock_cook_book.html#mocking-class-templates
/// Mocking would be possible if methods are virtual, which is also the reason the class is kept in case
/// ara::phm::SupervisedEntity APIs will change by Autosar.
/// For GTest based test please refer to MockSupervisedEntityImplWrapper.hpp and the usage example within the
/// Platform Health Management - Product Documentation - API List
template <typename EnumT>
class MockSupervisedEntity : public SupervisedEntity<EnumT>
{
public:
    explicit MockSupervisedEntity(const ara::core::InstanceSpecifier& f_instanceSpecifier_r);

    MockSupervisedEntity(MockSupervisedEntity&&) noexcept = default;

    MockSupervisedEntity(const MockSupervisedEntity&) = delete;

    ~MockSupervisedEntity() noexcept override = default;

    MockSupervisedEntity& operator=(const MockSupervisedEntity&) = delete;

    MockSupervisedEntity& operator=(MockSupervisedEntity&&) noexcept = default;

    MOCK_METHOD1_T(ReportCheckpoint, void(EnumT checkpointId));
};

template <typename EnumT>
MockSupervisedEntity<EnumT>::MockSupervisedEntity(const ara::core::InstanceSpecifier& f_instanceSpecifier_r) :
    SupervisedEntity<EnumT>(f_instanceSpecifier_r)
{
}

}  // namespace phm
}  // namespace ara

#endif
