//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022-2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/fsmmanagerosmplugin_UT/smcosmvrte.h
/// @brief     Fake smcosmvrte::Fsm implementation
/// @copyright Robert Bosch GmbH 2022-2023
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef SMCOSMVRTE_H_INCLUDED
#define SMCOSMVRTE_H_INCLUDED

namespace smcosmvrte
{

class FsmBehaviour
{
protected:
    virtual void EntryCalibrate(void* pArg)             = 0;
    virtual void EntryDiagnostic(void* pArg)            = 0;
    virtual void EntryDiagnosticReset(void* pArg)       = 0;
    virtual void EntryInit(void* pArg)                  = 0;
    virtual void EntryPrepare_Shutdown(void* pArg)      = 0;
    virtual void EntryRun(void* pArg)                   = 0;
    virtual void EntryShutdown(void* pArg)              = 0;
    virtual void EntryUpdate(void* pArg)                = 0;
    virtual void ExitCalibrate(void* pArg)              = 0;
    virtual void ExitDiagnostic(void* pArg)             = 0;
    virtual void ExitDiagnosticReset(void* pArg)        = 0;
    virtual void ExitInit(void* pArg)                   = 0;
    virtual void ExitPrepare_Shutdown(void* pArg)       = 0;
    virtual void ExitRun(void* pArg)                    = 0;
    virtual void ExitUpdate(void* pArg)                 = 0;
    virtual void vActivateUCMActivity(void* pArg)       = 0;
    virtual void vCalibrateEntered(void* pArg)          = 0;
    virtual void vDeactivateUCMActivity(void* pArg)     = 0;
    virtual void vDiagnosticEntered(void* pArg)         = 0;
    virtual void vDiagnosticResetEntered(void* pArg)    = 0;
    virtual void vPointOfNoReturnReached(void* pArg)    = 0;
    virtual void vPrepareShutdownEntered(void* pArg)    = 0;
    virtual void vPrepareShutdownReached(void* pArg)    = 0;
    virtual void vRunEntered(void* pArg)                = 0;
    virtual void vSendDiagnosticResetReqNOK(void* pArg) = 0;
    virtual void vSendDiagnosticResetReqOK(void* pArg)  = 0;
    virtual void vSendStartUpdateReqNOK(void* pArg)     = 0;
    virtual void vSetPreventShutdown(void* pArg)        = 0;
    virtual void vShutdownEntered(void* pArg)           = 0;
    virtual void vShutdownReached(void* pArg)           = 0;
    virtual void vUpdateEntered(void* pArg)             = 0;
    virtual bool isDiagNotActivated(void* pArg)         = 0;
    virtual bool isPONRnotReached(void* pArg)           = 0;
    virtual bool isUCMNOTActivated(void* pArg)          = 0;
};

class Fsm
{
public:
    Fsm(FsmBehaviour* behaviour)
    {
        static_cast<void>(behaviour);
    }
};

}  // namespace smcosmvrte

#endif  // SMCOSMVRTE_H_INCLUDED
