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
/// @file      ProcessStateClient.cpp
/// @brief     Implementation of ProcessStateClient
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Iulian Roman
//====================================================================================
#include "exm/psc/ProcessStateClient.hpp"
#include "exm/psc/ProcessStateClientErrorCodes.hpp"
#include "utils/PrimaryConfig.hpp"
namespace exm
{
namespace psc
{

ProcessStateClient::ProcessStateClient() noexcept
        : IProcessStateClient{},
          m_EXM_PHM_socket{},
          m_socket_name{"ProcessState", PscMemoryPool::get().get_memory_resource()},
          m_unrecoverableStateHolder{pipc_sa::utils::StringView(utils::UNRECOVERABLE_STATE_NAME)}
{
}
ProcessStateClient::~ProcessStateClient() noexcept
{
    static_cast<void>(m_EXM_PHM_socket.close());
}

ara::core::Result<void> ProcessStateClient::Init() noexcept
{
    // first open the unrecoverable state holder

    auto res = m_unrecoverableStateHolder.open();
    if (res != pipc_sa::ReturnCode::kOk)
    {
        return ara::core::Result<void>::FromError(exm::psc::ProcessStateClientErrc::kCommunicationError);
    }

    if (m_EXM_PHM_socket.connect(m_socket_name.c_str(), pipc_sa::pimp::ConnectionMode::kStraight) != pipc_sa::ReturnCode::kOk)
    {
        return ara::core::Result<void>::FromError(exm::psc::ProcessStateClientErrc::kCommunicationError);
    }
    else
    {
        return ara::core::Result<void>::FromValue();
    }
}

ara::core::Result<ara::core::Optional<exm::psc::PosixProcess>> ProcessStateClient::GetNextChangedPosixProcess() noexcept
{
    if (m_unrecoverableStateHolder->InState())
    {
        // if we are in an unrecoverable state, we return the unrecoverable state error cause
        return ara::core::Result<ara::core::Optional<exm::psc::PosixProcess>>::FromError(
                m_unrecoverableStateHolder->GetUnrecoverableState());
    }

    exm::psc::PosixProcess changedProcess;

    if (m_EXM_PHM_socket.getOverflowFlag())
    {
        return ara::core::Result<ara::core::Optional<exm::psc::PosixProcess>>::FromError(
                exm::psc::ProcessStateClientErrc::kPosixProcessOverflow);
    }

    auto res = m_EXM_PHM_socket.tryReceive(changedProcess);
    switch (res)
    {
        case pipc_sa::ReturnCode::kOk:
            return ara::core::Result<ara::core::Optional<exm::psc::PosixProcess>>::FromValue(changedProcess);

        case pipc_sa::ReturnCode::kQueueStateCorrupt:
        case pipc_sa::ReturnCode::kQueuePayloadCorrupt:
            return ara::core::Result<ara::core::Optional<exm::psc::PosixProcess>>::FromError(
                    exm::psc::ProcessStateClientErrc::kCommunicationError);

        case pipc_sa::ReturnCode::kQueueEmpty:
            return ara::core::Result<ara::core::Optional<exm::psc::PosixProcess>>::FromValue(ara::core::nullopt);

        default:
            return ara::core::Result<ara::core::Optional<exm::psc::PosixProcess>>::FromError(
                    exm::psc::ProcessStateClientErrc::kGeneralError);
    }
}
} // namespace psc
} // namespace exm