//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
//
/// @file      UnrecoverableStateAccessor.hpp
/// @brief     EXM Wrapper class for easier access to the UnrecoverableState class methods
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Denis Gurita
//====================================================================================

#ifndef _UNRECOVERABLE_STATE_ACCESSOR_HPP_INCLUDED
#define _UNRECOVERABLE_STATE_ACCESSOR_HPP_INCLUDED

#include <mutex>

#include "utils/PrimaryConfig.hpp"
#include "exm/psc/common.hpp"

namespace exm
{
namespace psn
{
/// @brief Class granting easier access of the UnrecoverableState class methods
class UnrecoverableStateAccessor
{
public:
    /// @brief Constructor that creates the UnrecoverableStateAccessor.
    /// @details EXM shall create an instance of this class for granting easier access for setting the Unrecoverable State shared memory.
    UnrecoverableStateAccessor() noexcept {};

    /// @brief Destructor of UnrecoverableStateAccessor class.
    ~UnrecoverableStateAccessor() noexcept = default;

    /// @brief Opens the Unrecoverable State shared memory.
    void Open()
    {
        // first open the unrecoverable state holder
        auto connect_res = m_UnrecoverableStateHolder.open();

        if (connect_res != pipc_sa::ReturnCode::kOk)
        {
            std::cout << "UnrecoverableStateAccessor::Open() - Failed to open the unrecoverable state holder because of the pipc error:"
                                 + std::to_string(static_cast<int>(connect_res))
                      << std::endl;
        }
    }

    /// @brief Sets errorCode.
    void SetUnrecoverableState(exm::psc::ProcessStateClientErrc errorCode)
    {
        m_UnrecoverableStateHolder->SetUnrecoverableState(errorCode);
        log::Log(
                Severity::INFO,
                "UnrecoverableStateAccessor::SetUnrecoverableState() - Unrecoverable state successfully sent to the shared memory!");
    }

    /// @brief Copy constructor.
    UnrecoverableStateAccessor(UnrecoverableStateAccessor const&) = delete;

    /// @brief Move constructor.
    UnrecoverableStateAccessor(UnrecoverableStateAccessor const&&) = delete;

    /// @brief Copy assignment operator.
    UnrecoverableStateAccessor& operator=(UnrecoverableStateAccessor const&) = delete;

    /// @brief Move assignment operator.
    UnrecoverableStateAccessor& operator=(UnrecoverableStateAccessor const&&) = delete;

private:
    pipc_sa::shmem::MappedPtr<exm::psc::UnrecoverableState> m_UnrecoverableStateHolder{
            pipc_sa::utils::StringView(utils::UNRECOVERABLE_STATE_NAME)};
			    //SEM: 
    //  was ==> pipc_sa::shmem::MappedPtr<exm::psc::UnrecoverableState> m_UnrecoverableStateHolder{utils::UNRECOVERABLE_STATE_NAME};
    //  but MappedPtr.hpp requires a (pipc_sa::)utils::StringView
    //      (explicit MappedPtr(utils::StringView name) noexcept)v
  //  pipc_sa::shmem::MappedPtr<exm::psc::UnrecoverableState> m_UnrecoverableStateHolder{pipc_sa::utils::StringView(exm::utils::UNRECOVERABLE_STATE_NAME)};
};

} // namespace psn
} // namespace exm
#endif