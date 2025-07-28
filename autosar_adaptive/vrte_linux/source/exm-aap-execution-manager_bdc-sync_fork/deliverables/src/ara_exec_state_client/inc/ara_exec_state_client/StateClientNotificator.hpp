//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      Notificators.hpp
/// @brief     Declarations of Notificator classes to service Get&Set State requests
/// @copyright Robert Bosch GmbH 2020
/// @author    crg2fe

#ifndef NOTIFICATORS_LIBRBARAEXECSTATECLIENT_HPP
#define NOTIFICATORS_LIBRBARAEXECSTATECLIENT_HPP

#include "ara/core/result.h"
#include "ara/core/promise.h"
#include "ara/core/future.h"

#include "ara/exec/state_client.h"

#include "bosch/vrte/exm/StateClient.hpp"
#include "bosch/vrte/exm/StateClientResult.hpp"

#include "utils/Allocator.hpp"


namespace ara
{

namespace exec
{

/// @brief Class to service machine state related requests
// TODO: Probably could be generalized for all GetState requests, maybe even all requests in general
class StateClientNotificator: public ::bosch::vrte::exm::IStateClientNotificator
{
    public:
        /// @brief Callback when set state is partly finished, should never be called
        void SetStatePartFinished(bosch::vrte::exm::StateClientResult result, const char* funcGroup, const char* funcGroupState) override;

        /// @brief Callback when set state is finished, should never be called
        void SetStateFinished(bosch::vrte::exm::StateClientResult result, uint32_t nrOfFailedTransitions) override;

        /// @brief Callback when get state is finished
        void GetStateFinished(bosch::vrte::exm::StateClientResult result, const char* funcGroupState, uint32_t funcGroupStateSize) override;

        /// @brief Callback when GetExecutionError is finished
        void GetExecutionErrorFinished(bosch::vrte::exm::StateClientResult result, const char* process, uint32_t processNameSize) override;

        /// @brief Function to hand over the ownership of the object to itself
        void retrieveOwnership(exm::utils::AllocObjPtr<StateClientNotificator>&& objPtr);

        /// @brief Destroy itself and deallocate associated resources
        void deallocate();

        ara::core::Promise<void> promise; ///< The promise related to the request
        exm::utils::AllocObjPtr<StateClientNotificator> self; ///< An object pointer to itself
        char buffer[100]; ///< buffer for the request result
        bosch::vrte::exm::StateClientResult errorPartFinished;
};



} // namespace ara

} // namespace exec


#endif // NOTIFICATORS_LIBRBSTATECLIENTR1911_H