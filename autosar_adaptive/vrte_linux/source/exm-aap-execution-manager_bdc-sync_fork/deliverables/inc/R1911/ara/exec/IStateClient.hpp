//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      IStateClient.hpp
/// @brief     Abstract interface for AR 1911 State Client
/// @copyright Robert Bosch GmbH  2020
/// @author    crg2fe
//=============================================================================


#ifndef _ISTATE_CLIENT_HPP_INCLUDED
#define _ISTATE_CLIENT_HPP_INCLUDED

#include "ara/core/future.h"
#include "ara/core/result.h"
#include "ara/core/string.h"
#include "ara/core/string_view.h"
#include "ara/exec/exec_error_domain.h"

namespace ara
{
namespace exec
{

/// @brief Class representing Function Group defined in meta-model (ARXML).
/// @note Once created based on ARXML path, it's internal value stay bounded to it for entire lifetime of an object.
/// @traceid{SWS_EM_02263}@tracestatus{draft}
/// @uptrace{RS_EM_00101}
class FunctionGroup
{
public:
    /// @brief construction token class for FunctionGroup construction.

    // Implementation is vendor specific. Basically it will contain a valid/verified (syntactically) meta-model
    // identifier.

    class CtorToken
    {
    public:
        CtorToken() = delete;

        static ara::core::Result<FunctionGroup::CtorToken> Preconstruct(ara::core::StringView metaModelIdentifier) noexcept;

        const ara::core::String short_name;

    private:
        CtorToken(ara::core::StringView short_name_)
            : short_name(short_name_)
        {
        }
    };

    // TODO: --> what the path should point to (see AR-92418)
    ///  @traceid{SWS_EM_02264}@tracestatus{draft}
    ///  @uptrace{RS_EM_00101}
    static ara::core::Result<FunctionGroup::CtorToken> Preconstruct(ara::core::StringView metaModelIdentifier) noexcept;

    /// @brief Constructor that creates FunctionGroup instance.
    /// @param  token representing pre-constructed object.
    /// @note Please note that token is destructed during object construction!
    ///  @traceid{SWS_EM_02265}@tracestatus{draft}
    ///  @uptrace{RS_EM_00101}
    FunctionGroup(FunctionGroup::CtorToken&& token_) noexcept;

    /// @brief Destructor of the FunctionGroup instance.
    /// @param None none.
    ///  @traceid{SWS_EM_02266}@tracestatus{draft}
    ///  @uptrace{RS_EM_00101}
    ~FunctionGroup() noexcept;

    /// @brief Copy Constructor
    FunctionGroup(const FunctionGroup&);

    /// @brief Copy assignment
    FunctionGroup& operator=(const FunctionGroup&) = delete;

    /// @brief eq operator to compare with other FunctionGroup instance.
    /// @param other FunctionGroup instance to compare this one with.
    /// @return true in case both FunctionGroups are representing exactly the same meta-model element, false otherwise.
    /// @threadsafety{Thread-safe}
    ///  @traceid{SWS_EM_02267}@tracestatus{draft}
    ///  @uptrace{RS_EM_00101}
    bool operator==(FunctionGroup const& other) const noexcept;

    /// @brief uneq operator to compare with other FunctionGroup instance.
    /// @param other FunctionGroup instance to compare this one with.
    /// @return false in case both FunctionGroups are representing exactly the same meta-model element, true otherwise.
    /// @threadsafety{Thread-safe}
    ///  @traceid{SWS_EM_02268}@tracestatus{draft}
    ///  @uptrace{RS_EM_00101}
    bool operator!=(FunctionGroup const& other) const noexcept;

    FunctionGroup::CtorToken token;
};


/// @brief Class representing Function Group State defined in meta-model (ARXML).
/// @note Once created based on ARXML path, it's internal value stay bounded to it for entire lifetime of an object.
/// @traceid{SWS_EM_02269}@tracestatus{draft}
/// @uptrace{RS_EM_00101}
class FunctionGroupState
{
public:
    /// @brief construction token class for FunctionGroupState construction.

    // Implementation is vendor specific. Basically it will contain a valid/verified (syntactically) meta-model
    // identifier.

    class CtorToken
    {
    public:
       CtorToken() = delete;

        static ara::core::Result<FunctionGroupState::CtorToken> Preconstruct(FunctionGroup const& functionGroup, ara::core::StringView metaModelIdentifier) noexcept;

        const ara::core::String short_name_fg;
        const ara::core::String short_name_state;

    private:
        CtorToken(ara::core::StringView short_name_fg_, ara::core::StringView short_name_state_)
            : short_name_fg(short_name_fg_), short_name_state(short_name_state_)
        {
        }

    };

    /// @brief Pre construction method for FunctionGroupState.
    /// This method shall validate/verify meta-model path passed and perform any operation that could fail and are
    /// expected to be performed in constructor.
    /// @param functionGroup the Function Group instance the state shall be connected with.
    /// @param metaModelIdentifier stringified meta model identifier (short name path) where path separator is '/'.
    /// @returns a construction token from which an instance of FunctionGroupState can be constructed, or ExecErrorDomain error.
    /// @error ara::exec::ExecErrc::kMetaModelError if metaModelIdentifier passed is incorrect (e.g. FunctionGroup identifier has been passed).
    /// @error ara::exec::ExecErrc::kGeneralError if any other error occurs.
    /// @threadsafety{Thread-safe}

    // TODO: --> what the path should point to (see AR-92418)
    /// @traceid{SWS_EM_02270}@tracestatus{draft}
    /// @uptrace{RS_EM_00101}
    static ara::core::Result<FunctionGroupState::CtorToken> Preconstruct(FunctionGroup const& functionGroup, ara::core::StringView kMetaModelIdentifier) noexcept;

    /// @brief Constructor that creates FunctionGroupState instance.
    /// @param  token representing pre-constructed object.
    /// @note Please note that token is destructed during object construction!
    /// @traceid{SWS_EM_02271}@tracestatus{draft}
    /// @uptrace{RS_EM_00101}
    FunctionGroupState(FunctionGroupState::CtorToken&& token_) noexcept;

    /// @brief Destructor of the FunctionGroupState instance.
    /// @param None none.
    /// @traceid{SWS_EM_02272}@tracestatus{draft}
    /// @uptrace{RS_EM_00101}
    ~FunctionGroupState() noexcept;

    /// @brief Copy Constructor
    FunctionGroupState(const FunctionGroupState&);

    /// @brief Copy assignment
    FunctionGroupState& operator=(FunctionGroupState&) = delete;

    /// @brief eq operator to compare with other FunctionGroupState instance.
    /// @param other FunctionGroupState instance to compare this one with.
    /// @return true in case both FunctionGroupStates are representing exactly the same meta-model element, false otherwise.
    /// @threadsafety{Thread-safe}
    /// @traceid{SWS_EM_02273}@tracestatus{draft}
    /// @uptrace{RS_EM_00101}
    bool operator==(FunctionGroupState const& other) const noexcept;

    /// @brief uneq operator to compare with other FunctionGroupState instance.
    /// @param other FunctionGroupState instance to compare this one with.
    /// @return false in case both FunctionGroupStates are representing exactly the same meta-model element, true otherwise.
    /// @threadsafety{Thread-safe}
    /// @traceid{SWS_EM_02274}@tracestatus{draft}
    /// @uptrace{RS_EM_00101}
    bool operator!=(FunctionGroupState const& other) const noexcept;

    FunctionGroupState::CtorToken token;
};


/// @brief Class representing connection to Execution Management that is used to request Function Group state transitions (or other operations).
/// @note StateClient opens communication channel to Execution Management (e.g. POSIX FIFO). Each Process that intends to perform state management, shall create an instance of this class and it shall have rights to use it.
class IStateClient
{

public:
    /// @brief Destructor of the State Client instance.
    /// @param None none.
    virtual ~IStateClient() noexcept {}

    /// @brief Method to request state transition for a single Function Group.
    /// This method will request Execution Management to perform state transition and return immediately.
    /// Returned ara::core::Future can be used to determine result of requested transition.
    /// @param[in] state representing meta-model definition of a state inside a specific Function Group. Execution Management will perform state transition from the current state to the state identified by this parameter.
    /// @returns void if requested transition is successful, otherwise it returns ExecErrorDomain error.
    /// @error ara::exec::ExecErrc::kCancelled if transition to the requested Function Group state was cancelled by a newer request
    /// @error ara::exec::ExecErrc::kFailed if transition to the requested Function Group state failed
    /// @error ara::exec::ExecErrc::kInvalidArguments if arguments passed doesn't appear to be valid (e.g. after a software update, given functionGroup doesn't exist anymore)
    /// @error ara::exec::ExecErrc::kCommunicationError if StateClient can't communicate with Execution Management (e.g. IPC link is down)
    /// @error ara::exec::ExecErrc::kGeneralError if any other error occurs.
    /// @threadsafety{Thread-safe}
    virtual ara::core::Future<void> SetState(FunctionGroupState const& state) const = 0;

    /// @brief Method to retrieve result of Machine State initial transition to Startup state.

    // This method allows State Management to retrieve result of a transition specified by SWS_EM_01023 and SWS_EM_02241.
    // Please note that this transition happens once per machine life cycle, thus result delivered by this method shall not change (unless machine is started again).

    /// @param  None.
    /// @returns void if requested transition is successful, otherwise it returns ExecErrorDomain error.
    /// @error ara::exec::ExecErrc::kCancelled if transition to the requested Function Group state was cancelled by a newer request
    /// @error ara::exec::ExecErrc::kFailed if transition to the requested Function Group state failed
    /// @error ara::exec::ExecErrc::kCommunicationError if StateClient can't communicate with Execution Management (e.g. IPC link is down)
    /// @error ara::exec::ExecErrc::kGeneralError if any other error occurs.
    /// @threadsafety{Thread-safe}

    virtual ara::core::Future<void> GetInitialMachineStateTransitionResult() const = 0;
};

} // namespace exec
} // namespace ara

#endif // _ISTATE_CLIENT_HPP_INCLUDED
