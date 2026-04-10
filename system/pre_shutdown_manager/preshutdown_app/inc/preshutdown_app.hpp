/**
 * @copyright  (C) 2023 Robert Bosch GmbH
 *
 * The reproduction, distribution and utilization of this file as well as the
 * communication of its contents to others without express authorization is
 * prohibited. Offenders will be held liable for the payment of damages. All
 * rights reserved in the event of the grant of a patent, utility model or design.
 */
/// ---------------------------------------------------------------------------
/// @file preshutdown_app.hpp
/// ---------------------------------------------------------------------------
/// @brief Private header file for hsw shutdown
//=============================================================================
/// List of authors (maybe incomplete due to the right to informational self-
/// determination) It is not allowed to remove authors except the own name.
/// @author ENE
//=============================================================================

#ifndef PRESHUTDOWN_APP_HPP
#define PRESHUTDOWN_APP_HPP

#include <sys/neutrino.h>
#include <sys/slog.h>
#include <sys/slogcodes.h>
#include <sys/mount.h>  // Include for unmount function
#include <iostream>     // Include necessary header for standard I/O operations
#include <unistd.h>
#include <sys/procfs.h>
#include <dirent.h>
#include <sys/states.h>
#include <libgen.h>
#include <vector>
#include <fcntl.h>
#include <pthread.h>
#include <sys/dispatch.h>
#include <string>
#include <sys/netmgr.h>
#include <sys/types.h>
#include "preshutdown_config.hpp"
#define PROCLENGTH 100
#define PRESHUTDOWN_ATTACH_POINT "SHUTDOWN_SERVER"
#define PRESHUTDOWN_PULSE_INTERVAL 100000000u

namespace preshutdown {
/// This enum is to give a message to the shutdown server
    enum class preShutdownMessageType_ten : uint8_t {
        preShutdownMessageType_NotStarted_e,
        preShutdownMessageType_GetStatus_e, // To get the status of Shutdown
        preShutdownMessageType_TriggerShutdown_e, //To Trigger Shutdown
        preShutdownMessageType_UpdateStatus_e //To update Status after Shutdown.
    };

    /// This structure shall give the current process name and process ID
    typedef struct {
        char apname[PROCLENGTH];
        pid_t apid;
    } preShutdown_procset_tst;
    /// The enum shall give the types of error returns
    enum class preShutdownErrType : int8_t
    {
        preShutdownErrType_ok_e    = 0x00, /* fine case */
        preShutdownErrType_ErrFail_e
    };
/// The enum shall give the current status of the Shutdown status
/// This enum is more of status of the triggered shutdown.
    enum class preShutdownStatus_ten : uint8_t{
        preShutdownStatus_Success_e, //Shutdown is triggered and finished successfully
        preShutdownStatus_InProgress, // Shutdown is triggered and currently in progress
        preShutdownStatus_Failed_e, //Shutdown is triggered and finished with failure
        preShutdownStatus_NotStarted_e, // No shutdown trigger received yet.
    };

    /// This enum is to give the status of the shutdown trigger
    enum class preShutdownTrigger_ten : uint8_t {
        preShutdownTrigger_OK_e, // The shutdown trigger is notified to the HSW Shutdown Mgr successfully
        preShutdownTrigger_IPCFailed_e, // The shutdown trigger failed because the of the IPC Failed to the ShutdownMgr
        preShutdownTrigger_MultipleTriggers_e // The shutdown is already triggered and in progress.
    };

    class preshutdown {
    public:
        pid_t ShutdownProcessid[PRESHUTDOWN_CFG_MAX_PROCESS];
        const char* ShutdownProcessname[PRESHUTDOWN_CFG_MAX_PROCESS];
        struct sigevent     event;
        struct itimerspec   timer;
        timer_t             timerId;
        struct _pulse       eventMsg;
        //-------------------------------------------------------------------------------------------
        /// @brief Terminates the process or kills the process of provided process ID
        /// @param f_processid -Process ID of process to be terminated or killed
        /// @param signal_u8 -Recieves flags SIGTERM OR SIGKILL
        /// @return - int32_t
        //-------------------------------------------------------------------------------------------
        static int32_t posix_shutdown(pid_t f_processid, uint8_t f_signal_u8);
        //-------------------------------------------------------------------------------------------
        /// @brief To unmount file systems
        /// @param f_dir -Paths to Filesystems
        /// @return - void
        //-------------------------------------------------------------------------------------------
        static void emmc_shutdown(const char* f_dir);
        //-------------------------------------------------------------------------------------------
        /// @brief To get the process name of process id received.
        /// @param f_pid -Process ID sent by prrocInit()
        /// @return - void
        //-------------------------------------------------------------------------------------------
        static const char* getdata(pid_t f_pid);
        //-------------------------------------------------------------------------------------------
        /// @brief To get the list of existing process id
        /// @param void -Procid of process to be killed
        /// @return - int8_t
        //-------------------------------------------------------------------------------------------
        int8_t procInit();
        //-------------------------------------------------------------------------------------------
        /// @brief To perform SIGTERM of processes
        /// @param void
        /// @return - void
        //-------------------------------------------------------------------------------------------
        static void preshutdown_init_sequence();
        //-------------------------------------------------------------------------------------------
        /// @brief To check existence of process
        /// @param procid -Procid of process to be killed
        /// @return - bool status
        //-------------------------------------------------------------------------------------------
        static bool iskilled(pid_t procid);
        //-------------------------------------------------------------------------------------------
        /// @brief  kills the process of provided process ID and Unmounting of EMMC filesystems
        /// @param -void
        /// @return - void
        //-------------------------------------------------------------------------------------------
        static void preshutdown_final_sequence();
        //-------------------------------------------------------------------------------------------
        /// @brief  Creatyes a pulse timer of 100ms interval.
        /// @param -void
        /// @return - void
        //-------------------------------------------------------------------------------------------
        void timercreate();
        //-------------------------------------------------------------------------------------------
        /// @brief  Sets the timer created to null
        /// @param -void
        /// @return - void
        //-------------------------------------------------------------------------------------------
        static void timerdelete();

        std::vector<preShutdown_procset_tst> m_aProcSet;
    };
}  /*namespace  preshutdown*/

#endif
