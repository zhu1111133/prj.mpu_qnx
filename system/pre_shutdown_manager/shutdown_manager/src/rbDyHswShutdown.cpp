/**
 * @copyright  (C) 2023 Robert Bosch GmbH
 *
 * The reproduction, distribution and utilization of this file as well as the
 * communication of its contents to others without express authorization is
 * prohibited. Offenders will be held liable for the payment of damages. All
 * rights reserved in the event of the grant of a patent, utility model or design.
 */
/// ---------------------------------------------------------------------------
/// @file rbDyHswShutdown.cpp
/// ---------------------------------------------------------------------------
/// @brief Source code file for HSW Shutdown feature
//=============================================================================
/// List of authors (maybe incomplete due to the right to informational self-
/// determination) It is not allowed to remove authors except the own name.
/// @author ESX
//=============================================================================
#include "rbDyHswShutdown.hpp"


int32_t chid_s32; /* PRQA S 2300 # Intentional usage it has to be in a global scope */ /*PRQA S 2641 # Intentional Usage*/
constexpr bool Shutdown_Init_b = true; /* PRQA S 2300 # Intentional usage it has to be in a global scope */
namespace rbdyhswshutdown
{
    int32_t rbdyhswshutdown::posix_shutdown(pid_t f_processid, uint8_t f_signal_u8)
    {
        return kill(f_processid, f_signal_u8);
    }

    void rbdyhswshutdown::emmc_shutdown(const char* f_dir)
    {
        static_cast<void>(umount(f_dir, _MOUNT_FORCE));
    }

    const char* rbdyhswshutdown::getdata(pid_t f_pid)
    {
        char        paths[PATH_MAX] = "";
        int32_t         fd_s32 = 0;
        constexpr const char* processName = "ENOK";

        /* 1) set up structure */
        struct procfs
        {
            procfs_debuginfo info;
            char             buff[PATH_MAX];
        };
        procfs name;

        static_cast<void>(snprintf(&paths[0], PATH_MAX, "/proc/%d/ctl", f_pid));
        fd_s32 = open(static_cast<const char*>(paths), O_RDONLY); /* PRQA S 3600 # Standard QNX method usage*/
        if (fd_s32 == -1)
        {
            return processName;
        }
        else
        {
            /*pass*/
        }
        /*2) ask for the name */
        int error =0;/* PRQA S 2427 # Intentional using */
        error = devctl(fd_s32, DCMD_PROC_MAPDEBUG_BASE, &name, sizeof(name), nullptr);/* PRQA S 3135 # Intentional using */ /* PRQA S 2427 # Standard QNX method usage*/ /* PRQA S 3080 # Standard QNX method usage*/
        if (error != EOK)
        {
            static_cast<void>(close(fd_s32));
            return processName;
        }

        static_cast<void>(close(fd_s32));
        /* 3) Return the name of the pid */
        return basename(static_cast<char*>(name.info.path));
    }

    int8_t rbdyhswshutdown::procInit()
    {
        struct dirent*              dirent = nullptr;
        DIR*                        dir = nullptr;
        pid_t                    pid = 0;
        const char*                 processName = nullptr;
        rbdyhswshutdown_procset_tst indexData;
        m_aProcSet.clear();

        dir = opendir("/proc");
        if (dir == nullptr)
        {
            return static_cast<int8_t>(rbDyHSWShutdownErrType::rbDyHSWShutdown_ErrFail_e);
        }
        dirent = readdir(dir); /* PRQA S 4741 # Intentional using */
        while (dirent != nullptr)
        {
            processName = "";
            if (0 != (isdigit(static_cast<unsigned char>(*dirent->d_name))))
            {
                pid         = atoi(static_cast<const char*>(dirent->d_name)); /* PRQA S 5023 # Intentional using of atoi call */
                processName = getdata(pid);
                const std::string check = "ENOK";
                if(0 != check.compare(processName))
                {
                    static_cast<void>(strncpy(static_cast<char*>(indexData.apname), processName, PROCLENGTH - 1));
                    indexData.apid = pid;
                    m_aProcSet.push_back(indexData);
                }
            }
            dirent = readdir(dir); /* PRQA S 4741 # Intentional using */
        }
        static_cast<void>(closedir(dir)); /* PRQA S 4741 # Intentional using */
        return static_cast<int8_t>(rbDyHSWShutdownErrType::rbDyHSWShutdown_ok_e);
    }
    bool rbdyhswshutdown::iskilled(pid_t procid)
    {

        DIR* directory = nullptr;
        bool status_b = false;
        char buffer[20] = "\0";
        static_cast<void>(snprintf(&buffer[0], sizeof(buffer),"/proc/%d",procid));
        directory = opendir(static_cast<const char*>(buffer));
        if (directory == nullptr)
        {
            status_b = false;
        }
        else {
            status_b = true;
        }
        return status_b;
    }

    void rbdyhswshutdown::hswshutdown_final_sequence()
    {
        constexpr rbdyhswshutdowncfg obj;
        const char* dir[RBDYSHUTDOWN_CFG_MAX_UMOUNT_PTS]={nullptr,nullptr,nullptr,nullptr,nullptr,nullptr,nullptr,nullptr};

        for(uint8_t i = 0;i < RBDYSHUTDOWN_CFG_MAX_UMOUNT_PTS; i++)
        {
            dir[i] = obj.rbdyshutdowncfg_getumoutnpts(i);
        }
        rbdyhswshutdown objShutdown;
        const int8_t proc_return = objShutdown.procInit();
        if(proc_return ==  static_cast<int8_t>(rbDyHSWShutdownErrType::rbDyHSWShutdown_ErrFail_e))
        {
            static_cast<void>(slogf(_SLOGC_CHAR_SER, _SLOG_ERROR, "Empty proc \n"));
        }
        /*Sigkill*/
        for (const auto& processId : objShutdown.ShutdownProcessid) /*Assuming ShutdownProcessid is a container like std::vector*/
        {
            if (objShutdown.iskilled(processId)) /*Check if the process is killed*/
            {
                const int32_t posixKill_s32 = objShutdown.posix_shutdown(processId, SIGKILL);
                if (posixKill_s32 != 0)
                {
                    static_cast<void>(slogf(_SLOGC_CHAR_SER, _SLOG_ERROR, "SIGKILL FAILED \n"));
                }
                static_cast<void>(slogf(_SLOGC_CHAR_SER, _SLOG_INFO, "Process killed\n"));
            }
        }
        /*Unmount directories*/
        for (const auto& directory : dir) /*Assuming dir is a container like std::vector*/
        {
            objShutdown.emmc_shutdown(directory);
        }
        static_cast<void>(slogf(_SLOGC_CHAR_SER, _SLOG_INFO, "EMMC files system unmounted \n"));
        for (auto& element : objShutdown.m_aProcSet)
        {
            const std::string devb_process = "devb-sdmmc-am65x";
            if (devb_process.compare(static_cast<const char*>(element.apname)) == 0)
            {
                const int32_t value_i32 = objShutdown.posix_shutdown(element.apid, SIGTERM);
                if(value_i32 != 0)
                {
                    static_cast<void>(slogf(_SLOGC_CHAR_SER, _SLOG_ERROR, "emmc SIGTERM FAILED \n"));
                }
                else {
                    static_cast<void>(slogf(_SLOGC_CHAR_SER, _SLOG_INFO, "Name  --  %s \n",static_cast<const char*>(element.apname)));
                }
            }
            else
            {
                /*pass*/
            }
        }
    }

    void rbdyhswshutdown::hswshutdown_init_sequence()
    {
        constexpr rbdyhswshutdowncfg obj;

        const char* process_name[RBDYSHUTDOWN_CFG_MAX_PROCESS]={nullptr,nullptr,nullptr};
        for(uint8_t j = 0;j < RBDYSHUTDOWN_CFG_MAX_PROCESS;j++)
        {
            process_name[j] = obj.rbdyshutdowncfg_getprocesslist(j);
        }
        rbdyhswshutdown objShutdown;
        const int8_t proc_return = objShutdown.procInit();
        if(proc_return ==  static_cast<int8_t>(rbDyHSWShutdownErrType::rbDyHSWShutdown_ErrFail_e))
        {
            static_cast<void>(slogf(_SLOGC_CHAR_SER, _SLOG_ERROR, "Empty proc \n"));
        }
        constexpr size_t numName = RBDYSHUTDOWN_CFG_MAX_PROCESS;
        /*Sigterm*/
        for (auto& element : objShutdown.m_aProcSet)
        {
            for (size_t i = 0; i < numName; i++)
            {
                const std::string processname = process_name[i];
                if (processname.compare(static_cast<const char*>(element.apname)) == 0)
                {
                    const int32_t posix_shutdown_value = objShutdown.posix_shutdown(element.apid, SIGTERM);
                    if (posix_shutdown_value != 0)
                    {
                        static_cast<void>(slogf(_SLOGC_CHAR_SER, _SLOG_ERROR, "SIGTERM FAILED \n"));
                    }
                    else
                    {
                        objShutdown.ShutdownProcessname[i]=element.apname;
                        objShutdown.ShutdownProcessid[i]=element.apid;
                        static_cast<void>(slogf(_SLOGC_CHAR_SER, _SLOG_INFO, "Terminated process list: \n"));
                        static_cast<void>(slogf(_SLOGC_CHAR_SER, _SLOG_INFO, "Name  --  %s \n",static_cast<const char*>(element.apname)));
                    }
                }
            }
        }
    }
    void rbdyhswshutdown::timercreate()
    {
        rbdyhswshutdown objShutdown;
        const pid_t pid = getpid();
        int32_t coid_s32 = 0;
        coid_s32 = ConnectAttach(0, pid,chid_s32, 0, 0);
        objShutdown.event.sigev_notify = SIGEV_PULSE;
        objShutdown.event.sigev_coid = coid_s32;
        objShutdown.event.sigev_priority = -1;
        objShutdown.event.sigev_code = 2;
        static_cast<void>(timer_create(CLOCK_MONOTONIC, &objShutdown.event, &timerId));
        objShutdown.timer.it_value.tv_sec = 0;
        objShutdown.timer.it_value.tv_nsec = RBDYHSWSHUTDOWN_PULSE_INTERVAL;
        objShutdown.timer.it_interval.tv_sec = 0;
        objShutdown.timer.it_interval.tv_nsec = 0;
        static_cast<void>(timer_settime(timerId, 0, &objShutdown.timer, nullptr));
    }

    void rbdyhswshutdown::timerdelete()
    {
        const rbdyhswshutdown objShutdown {}; /* PRQA S 2427 # required usage */
        static_cast<void>(timer_settime(objShutdown.timerId, 0, &objShutdown.timer, nullptr));
    }
}  /*namespace rbdyhswshutdown*/

static void * Shutdown(void *args) /* PRQA S 2000 # Intentional usage as pthread has to be in a global scope */ /*PRQA S 4327 # intentional usage for thread function*/
{
    static int8_t timercount=0;
    struct _pulse pulse;
    static_cast<void>(memset(&pulse, 0, sizeof(pulse))); /* PRQA S 5017 # Intentional usage */
    while(Shutdown_Init_b)
    {
        const int32_t rcvid_s32 = MsgReceivePulse(chid_s32, &pulse, sizeof(struct _pulse), nullptr);
        if(rcvid_s32 == -1)
        {
            static_cast<void>(slogf(_SLOGC_CHAR_SER, _SLOG_ERROR, "Msg Receive Pulse \n"));
            break;
        }
        else
        {
            int8_t rmsg = 0;
            rbdyhswshutdown::rbdyhswshutdown newobj;
            const int32_t coid_s32 = name_open(RBDYHSWSHUTDOWN_ATTACH_POINT, 0);
            switch (pulse.code)
            {
                case 1:
                {
                    newobj.hswshutdown_init_sequence();
                    newobj.timercreate();
                    break;
                }
                case 2:
                {
                    timercount++;
                    int8_t counter = 0;
                    if(timercount >= 20)
                    {
                        newobj.timerdelete();
                        newobj.hswshutdown_final_sequence();
                        constexpr rbdyhswshutdown::rbDyMessageType_ten smsg = rbdyhswshutdown::rbDyMessageType_ten::rbDyMessageType_UpdateStatus_e;
                        const int64_t sendstatus_s64 =MsgSend(coid_s32, &smsg,sizeof(smsg),&rmsg,sizeof(rmsg));
                        if (sendstatus_s64== -1)
                        {
                            static_cast<void>(slogf(_SLOGC_CHAR_SER, _SLOG_ERROR, "Msg send update Status after timer \n"));
                        }
                        else
                        {
                            /*pass*/
                        }
                    }
                    else
                    {
                        for (size_t i = 0; i < RBDYSHUTDOWN_CFG_MAX_PROCESS; i++)/* PRQA S 4687 #intentional usage*/
                        {
                            if (!newobj.iskilled(newobj.ShutdownProcessid[i]))
                            {
                                counter++;
                            }
                        }
                        if (counter == RBDYSHUTDOWN_CFG_MAX_PROCESS)
                        {
                            newobj.timerdelete();
                            newobj.hswshutdown_final_sequence();
                            constexpr rbdyhswshutdown::rbDyMessageType_ten smsg = rbdyhswshutdown::rbDyMessageType_ten::rbDyMessageType_UpdateStatus_e;
                            const int64_t sendstatus_s64 =MsgSend(coid_s32, &smsg,sizeof(smsg),&rmsg,sizeof(rmsg));
                            if (sendstatus_s64== -1)
                            {
                                static_cast<void>(slogf(_SLOGC_CHAR_SER, _SLOG_ERROR, "Msg send update Status in pulse timer \n"));
                            }
                            else
                            {
                                /*pass*/
                            }
                        }
                    }
                    break;
                }
                default:
                {
                    break;
                }
            }
        }
    }
    return nullptr;
}

int32_t main()
{
    int32_t rcvid_s32 = 0;
    static uint8_t rbdyShutdownCheck_u8 = 0;
    rbdyhswshutdown::rbDyMessageType_ten value =  rbdyhswshutdown::rbDyMessageType_ten::rbDyMessageType_NotStarted_e;
    try {
        chid_s32  =   ChannelCreate(1);
        static_cast<void>(memset(&value, 0, sizeof(value))); /* PRQA S 5017 # Intentional usage */
        pthread_t receiverThreadId{};
        static_cast<void>(pthread_create(&receiverThreadId, nullptr,&Shutdown,nullptr));/* PRQA S 0228 # Intentional usage for pthread*/
        rbdyhswshutdown::rbDyHSWShutdownStatus_ten status = rbdyhswshutdown::rbDyHSWShutdownStatus_ten::rbDyHSWShutdownStatus_NotStarted_e;
        rbdyhswshutdown::rbdyhswshutdown obj;
        const name_attach_t * const attach = name_attach(nullptr, RBDYHSWSHUTDOWN_ATTACH_POINT, 0);
        while(Shutdown_Init_b)
        {
            rcvid_s32 = MsgReceive(attach->chid, &value, sizeof(value), nullptr);
            switch (value)
            {
                case  rbdyhswshutdown::rbDyMessageType_ten::rbDyMessageType_GetStatus_e:
                {
                    static_cast<void>(MsgReply(rcvid_s32,EOK,&status,sizeof(status)));
                    break;
                }
                case  rbdyhswshutdown::rbDyMessageType_ten::rbDyMessageType_TriggerShutdown_e:
                {
                    rbdyhswshutdown::rbDyHSWShutdownTrigger_ten rmsg;
                    if (rbdyShutdownCheck_u8 > 0)
                    {
                        rmsg = rbdyhswshutdown::rbDyHSWShutdownTrigger_ten::rbDyHSWShutdownTrigger_MultipleTriggers_e;
                        static_cast<void>(MsgReply(rcvid_s32,EOK,&rmsg,sizeof(rmsg)));
                        break;
                    }
                    else {
                        rmsg = rbdyhswshutdown::rbDyHSWShutdownTrigger_ten::rbDyShutdownTrigger_OK_e;
                        constexpr int8_t pulseCode = 1;
                        constexpr int8_t pulsePriority = -1;
                        struct _pulse pulse;
                        static_cast<void>(memset(&pulse, 0, sizeof(pulse))); /* PRQA S 5017 # Intentional usage */
                        static_cast<void>(memset(&obj.event, '\0', sizeof(struct sigevent))); /* PRQA S 5017 # Intentional usage */
                        pulse.code  = pulseCode;
                        const pid_t pid = getpid();
                        int32_t coid_s32= 0;
                        coid_s32 = ConnectAttach(0, pid,chid_s32, 0, 0);
                        const int32_t SendStatus_s32 = MsgSendPulse(coid_s32, pulsePriority, pulse.code, pulse.value.sival_int);
                        if (SendStatus_s32 == -1)
                        {
                            status = rbdyhswshutdown::rbDyHSWShutdownStatus_ten::rbDyHSWShutdownStatus_Failed_e;
                        }
                        else
                        {
                            status = rbdyhswshutdown::rbDyHSWShutdownStatus_ten::rbDyHSWShutdownStatus_InProgress;
                        }
                        static_cast<void>(MsgReply(rcvid_s32,EOK,&rmsg,sizeof(rmsg)));
                        rbdyShutdownCheck_u8++;
                        break;
                    }
                }
                case  rbdyhswshutdown::rbDyMessageType_ten::rbDyMessageType_UpdateStatus_e:
                {
                    status = rbdyhswshutdown::rbDyHSWShutdownStatus_ten::rbDyHSWShutdownStatus_Success_e;
                    static_cast<void>(MsgReply(rcvid_s32,EOK,&status,sizeof(status)));
                    break;
                }
                default :
                {
                    static_cast<void>(MsgError(rcvid_s32,ESRCH));
                    break;
                }
            }
        }
        static_cast<void>(pthread_join(receiverThreadId,nullptr));/* PRQA S 2810 # Intentional usage for pthread*/ /* PRQA S 2880 #Intentional usage to keep shutdown server running */
    }
    catch (...) {
        /*pass*/
    }
    return 0;
}
