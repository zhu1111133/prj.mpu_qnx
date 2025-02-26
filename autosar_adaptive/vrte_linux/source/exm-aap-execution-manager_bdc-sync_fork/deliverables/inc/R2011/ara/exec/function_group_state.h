// --------------------------------------------------------------------------
// |              _    _ _______     .----.      _____         _____        |
// |         /\  | |  | |__   __|  .  ____ .    / ____|  /\   |  __ \       |
// |        /  \ | |  | |  | |    .  / __ \ .  | (___   /  \  | |__) |      |
// |       / /\ \| |  | |  | |   .  / / / / v   \___ \ / /\ \ |  _  /       |
// |      / /__\ \ |__| |  | |   . / /_/ /  .   ____) / /__\ \| | \ \       |
// |     /________\____/   |_|   ^ \____/  .   |_____/________\_|  \_\      |
// |                              . _ _  .                                  |
// --------------------------------------------------------------------------
//
// All Rights Reserved.
// Any use of this source code is subject to a license agreement with the
// AUTOSAR development cooperation.
// More information is available at www.autosar.org.
//
// Disclaimer
//
// This work (specification and/or software implementation) and the material
// contained in it, as released by AUTOSAR, is for the purpose of information
// only. AUTOSAR and the companies that have contributed to it shall not be
// liable for any use of the work.
//
// The material contained in this work is protected by copyright and other
// types of intellectual property rights. The commercial exploitation of the
// material contained in this work requires a license to such intellectual
// property rights.
//
// This work may be utilized or reproduced without any modification, in any
// form or by any means, for informational purposes only. For any other
// purpose, no part of the work may be utilized or reproduced, in any form
// or by any means, without permission in writing from the publisher.
//
// The work has been developed for automotive applications only. It has
// neither been developed, nor tested for non-automotive applications.
//
// The word AUTOSAR and the AUTOSAR logo are registered trademarks.
// --------------------------------------------------------------------------
/**
 * @file
 */

#ifndef ARA_EXEC_FUNCTION_GROUP_STATE_H_
#define ARA_EXEC_FUNCTION_GROUP_STATE_H_

#include "ara/core/result.h"
#include "ara/core/string_view.h"
#include "ara/exec/exec_error_domain.h"

namespace ara
{
namespace exec
{

/**
 * @brief Class representing Function Group State defined in meta-model (ARXML).
 * @note Once created based on ARXML path, it's internal value stay bounded to it for entire lifetime of an object.
 *
 * @traceid{SWS_EM_02269}@tracestatus{draft}
 * @uptrace{RS_EM_00101}
 */
class FunctionGroupState final
{

public:
    /**
     * @brief construction token class for FunctionGroupState construction.
     *
     * Implementation is vendor specific. Basically it will contain a valid/verified (syntactically) meta-model
     * identifier.
     */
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

    /**
     * @brief Pre construction method for FunctionGroupState.
     *
     * This method shall validate/verify meta-model path passed and perform any operation that could fail and are
     * expected to be performed in constructor.
     *
     * @param functionGroup the Function Group instance the state shall be connected with.
     * @param metaModelIdentifier stringified meta model identifier (short name path) where path separator is '/'.
     * @returns a construction token from which an instance of FunctionGroupState can be constructed, or ExecErrorDomain error.
     * @error ara::exec::ExecErrc::kMetaModelError if metaModelIdentifier passed is incorrect (e.g. FunctionGroup identifier has been passed).
     * @error ara::exec::ExecErrc::kGeneralError if any other error occurs.
     * @threadsafety{Thread-safe}
     *
     * @traceid{SWS_EM_02270}@tracestatus{draft}
     * @uptrace{RS_EM_00101}
     */

    static ara::core::Result<FunctionGroupState::CtorToken> Preconstruct(const FunctionGroup& functionGroup, ara::core::StringView metaModelIdentifier) noexcept;

    /**
     * @brief Constructor that creates FunctionGroupState instance.
     * @param  token representing pre-constructed object.
     * @note Please note that token is destructed during object construction!
     *
     * @traceid{SWS_EM_02271}@tracestatus{draft}
     * @uptrace{RS_EM_00101}
     */
    FunctionGroupState(FunctionGroupState::CtorToken&& token) noexcept;

    /**
     * @brief Destructor of the FunctionGroup instance.
     *
     * @traceid{SWS_EM_02272}@tracestatus{draft}
     * @uptrace{RS_EM_00101}
     */
    ~FunctionGroupState() noexcept;

    /// @brief Copy Constructor
    FunctionGroupState(const FunctionGroupState&);

    /// @brief Copy assignment
    FunctionGroupState& operator=(FunctionGroupState&) = delete;

    /**
     * @brief eq operator to compare with other FunctionGroupState instance.
     * @param other FunctionGroupState instance to compare this one with.
     * @return true in case both FunctionGroupStates are representing exactly the same meta-model element, false otherwise.
     * @threadsafety{Thread-safe}
     *
     * @traceid{SWS_EM_02273}@tracestatus{draft}
     * @uptrace{RS_EM_00101}
     */
    bool operator==(const FunctionGroupState& other) const noexcept;

    /**
     * @brief uneq operator to compare with other FunctionGroupState instance.
     * @param other FunctionGroupState instance to compare this one with.
     * @return false in case both FunctionGroupStates are representing exactly the same meta-model element, true otherwise.
     * @threadsafety{Thread-safe}
     *
     * @traceid{SWS_EM_02274}@tracestatus{draft}
     * @uptrace{RS_EM_00101}
     */
    bool operator!=(const FunctionGroupState& other) const noexcept;

    FunctionGroupState::CtorToken token;
};

} /* namespace exec */
} /* namespace ara */

#endif
