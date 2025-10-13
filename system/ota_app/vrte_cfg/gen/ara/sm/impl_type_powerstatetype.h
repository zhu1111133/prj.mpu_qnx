#ifndef IMPL_TYPE_ARA_SM_POWERSTATETYPE_H
#define IMPL_TYPE_ARA_SM_POWERSTATETYPE_H
/***********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2018. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 ***********************************************************************************************************************
 *
 * \\file    ara/sm/impl_type_powerstatetype.h
 * \\authors This file was generated with VRTE DataTypes Generator 
 *
 **********************************************************************************************************************/
#include <cstdint>

/***********************************************************************************************************************
 *
 * Typedefs
 *
 **********************************************************************************************************************/
namespace ara {
    namespace sm {
        using PowerStateType = enum class PowerStateType:uint8_t {
                                  kPowerStateInit = 0U, 
                                  /**********************************************
                                   * PowerState in INIT state
                                   */
                                  kPowerStateRunEntered = 1U, 
                                  /**********************************************
                                   * PowerState state RUN entered
                                   */
                                  kPowerStateRunReached = 2U, 
                                  /**********************************************
                                   * PowerState state RUN reached
                                   */
                                  kPowerStatePostRunEntered = 3U, 
                                  /**********************************************
                                   * PowerState state PostRun entered
                                   */
                                  kPowerStatePostRunReached = 4U, 
                                  /**********************************************
                                   * PowerState state PostRun reached
                                   */
                                  kPowerStateSuspendEntered = 5U, 
                                  /**********************************************
                                   * PowerState state Suspend entered
                                   */
                                  kPowerStateSuspendReached = 6U, 
                                  /**********************************************
                                   * PowerState state Suspend reached
                                   */
                                  kPowerStateResumeEntered = 7U, 
                                  /**********************************************
                                   * PowerState state Resume entered
                                   */
                                  kPowerStateResumeReached = 8U, 
                                  /**********************************************
                                   * PowerState state Resume reached
                                   */
                                  kPowerStatePrepareShutdownEntered = 9U, 
                                  /**********************************************
                                   * PowerState state PREPARE_SHUTDOWN entered
                                   */
                                  kPowerStatePrepareShutdownReached = 10U, 
                                  /**********************************************
                                   * PowerState state PREPARE_SHUTDOWN reached
                                   */
                                  kPowerStateShutdownEntered = 11U, 
                                  /**********************************************
                                   * PowerState state SHUTDOWN entered
                                   */
                                  kPowerStateShutdownReached = 12U, 
                                  /**********************************************
                                   * PowerState state SHUTDOWN reached
                                   */
                                  kPowerStateShutdownNoReturn = 13U, 
                                  /**********************************************
                                   * PowerState state ShutdownNoReturn  reached
                                   */
                                  kPowerStateMax = 14U
                                };
    }
}

#endif

