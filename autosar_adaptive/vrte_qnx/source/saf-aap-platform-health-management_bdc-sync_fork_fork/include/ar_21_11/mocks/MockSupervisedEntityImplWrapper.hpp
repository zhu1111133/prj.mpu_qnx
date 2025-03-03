//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
/// \copyright (c) 2021-2024, Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef ARA_PHM_MOCKSUPERVISEDENTITYIMPLWRAPPER_HPP_INCLUDED
#define ARA_PHM_MOCKSUPERVISEDENTITYIMPLWRAPPER_HPP_INCLUDED

#include "ara/phm/SupervisedEntityImplWrapper.h"
#include "gmock/gmock.h"

namespace ara
{
namespace phm
{

/// @brief Stub for ara::phm::SupervisedEntityImpl
class SupervisedEntityImpl
{
public:
    SupervisedEntityImpl() = default;

    ~SupervisedEntityImpl() = default;
};

/// @brief Google Mock of ara::phm::SupervisedEntityImplWrapper class
class MockSupervisedEntityImplWrapper : public SupervisedEntityImplWrapper
{
public:
    explicit MockSupervisedEntityImplWrapper(const ara::core::InstanceSpecifier& f_instanceSpecifier_r);

    ~MockSupervisedEntityImplWrapper() noexcept override = default;

    MOCK_METHOD1(ReportCheckpoint, void(Checkpoint checkpointId));

    /// @brief Set flag to throw exception (std::runtime_error) during construction
    static bool s_throwExceptionDuringConstruction;
};
bool MockSupervisedEntityImplWrapper::s_throwExceptionDuringConstruction = false;

MockSupervisedEntityImplWrapper::MockSupervisedEntityImplWrapper(
    const ara::core::InstanceSpecifier& f_instanceSpecifier_r) :
    SupervisedEntityImplWrapper(f_instanceSpecifier_r)
{
}

/// @brief Pointer for MockSupervisedEntityImplWrapper class, which can be set enable EXPECT_CALLs
static std::weak_ptr<MockSupervisedEntityImplWrapper> s_mockSupervisedEntityPtr;

/// @brief  Check if mock weak_ptr is set
/// @param [in] f_ptr   mock weak_ptr
/// @return             true if set otherwise false
bool isSupervisedEntityMockNullptr(std::weak_ptr<MockSupervisedEntityImplWrapper> f_ptr)
{
    return (f_ptr.lock() == nullptr);
}

SupervisedEntityImplWrapper::SupervisedEntityImplWrapper(
    const ara::core::InstanceSpecifier& f_instanceSpecifier_r) noexcept(false)
{
    static_cast<void>(f_instanceSpecifier_r);
    if (MockSupervisedEntityImplWrapper::s_throwExceptionDuringConstruction)
    {
        throw std::runtime_error("Exception during construction");
    }
}

SupervisedEntityImplWrapper::~SupervisedEntityImplWrapper() noexcept(true)
{
}

void SupervisedEntityImplWrapper::ReportCheckpoint(Checkpoint checkpointId) const noexcept(true)
{
    if (!isSupervisedEntityMockNullptr(s_mockSupervisedEntityPtr))
    {
        s_mockSupervisedEntityPtr.lock()->ReportCheckpoint(checkpointId);
    }
}

}  // namespace phm
}  // namespace ara

#endif
