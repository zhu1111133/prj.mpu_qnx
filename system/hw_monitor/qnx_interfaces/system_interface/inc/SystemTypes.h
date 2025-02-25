/******************************************************************
 *FILE: SystemTypes.h
 *SW-COMPONENT: qnxinterface_Component
 *DESCRIPTION: QNX Macros and Types file of System class
 *COPYRIGHT: © 2019 Robert Bosch GmbH
 *
 *The reproduction, distribution and utilization of this file as
 *well as the communication of its contents to others without express
 *authorization is prohibited. Offenders will be held liable for the
 *payment of damages. All rights reserved in the event of the grant
 *of a patent, utility model or design.
 ******************************************************************/

/* **************** MACROS Definitions from devctl.h *********/

#ifndef __H_QNX_SYSTEM_TYPES_WRAPPER_H__
#define __H_QNX_SYSTEM_TYPES_WRAPPER_H__

//#include <sys/procfs.h>

/*
 * Flag bits applied to dcmd parameter of devctl()
 * Note that we limit the cmd portion to the low order 16 bits for
 * compatibility with UNIX ioctl's.
 */
#define _POSIX_DEVDIR_NONE      0
#define _POSIX_DEVDIR_TO        0x80000000
#define _POSIX_DEVDIR_FROM      0x40000000
#define _POSIX_DEVDIR_TOFROM    (_POSIX_DEVDIR_TO | _POSIX_DEVDIR_FROM)
#define _POSIX_DEVDIR_CMD_MASK  0x0000FFFF

#define DEVDIR_NONE             _POSIX_DEVDIR_NONE
#define DEVDIR_TO               _POSIX_DEVDIR_TO
#define DEVDIR_FROM             _POSIX_DEVDIR_FROM
#define DEVDIR_TOFROM           _POSIX_DEVDIR_TOFROM
#define DEVDIR_CMD_MASK         _POSIX_DEVDIR_CMD_MASK
/*
 * ioctl is built() on top of devctl().
 * Both devcmd() and ioctl() encode the direction in the command using
 * the same 2 high order bits.
 *
 * All QNX devctl's are defined in this file. Other codes may exist for
 * 3rd party products in files provided by the 3rd party.
 *
 *
 * The dcmd codes are subdivided into the following classes:
 *
 *      QNX reserved            0x000 - 0x0ff
 *      common (all io servers) 0x100 - 0x1ff
 *      Fsys/Block              0x200 - 0x2ff
 *      Character               0x300 - 0x3ff
 *      Network                 0x400 - 0x4ff
 *      Misc                    0x500 - 0x5ff
 *      IP                      0x600 - 0x6ff
 *      Mixer                   0x700 - 0x7ff
 *      Proc                    0x800 - 0x8ff
 *      Memory card             0x900 - 0x9ff
 *      Input devices           0xA00 - 0xAff
 *      CAM                     0xC00 - 0xCff
 *      USB                     0xD00 - 0xDff
 *      MEDIA                   0xE00 - 0xEff
 *      CAM - SIM               0xF00 - 0xFff
 *
 * Add new ranges here and create a header file in <sys/dcmd_???.h>
 * which you include at the bottom of this file.
 *
 *      QNX reserved            0x000 - 0xfff
 */
#define _DCMD_ALL       0x01
#define _DCMD_FSYS      0x02
#define _DCMD_BLK       _DCMD_FSYS
#define _DCMD_CHR       0x03
#define _DCMD_NET       0x04
#define _DCMD_MISC      0x05
#define _DCMD_IP        0x06
#define _DCMD_MIXER     0x07
#define _DCMD_PROC      0x08
#define _DCMD_MEM       0x09
#define _DCMD_INPUT     0x0A
#define _DCMD_PHOTON    0x0B
#define _DCMD_CAM       0x0C
#define _DCMD_USB       0x0D
#define _DCMD_MEDIA     0x0E
#define _DCMD_CAM_SIM   0x0F
#define _DCMD_MEMCLASS  0x10
#define _DCMD_PARTITION 0x11
#define _DCMD_FSEVMGR   0x12
#ifndef __DIO_RAW
#define __DIO_RAW(__class, __cmd, __size, __dir) (int)(((__size)<<16) + ((__class)<<8) + (__cmd) + (__dir))
#endif
#ifndef __DIOF
#define __DIOF(class, cmd, data)    (int)((sizeof(data)<<16) + ((class)<<8) + (cmd) + _POSIX_DEVDIR_FROM)
#endif
#ifndef __DIOT
#define __DIOT(class, cmd, data)    (int)((sizeof(data)<<16) + ((class)<<8) + (cmd) + _POSIX_DEVDIR_TO)
#endif
#ifndef __DIOTF
#define __DIOTF(class, cmd, data)   (int)((sizeof(data)<<16) + ((class)<<8) + (cmd) + _POSIX_DEVDIR_TOFROM)
#endif
#ifndef __DION
#define __DION(class, cmd)          (int)(((class)<<8) + (cmd) + _POSIX_DEVDIR_NONE)
#endif
#ifndef _DEVCTL_DATA
#define _DEVCTL_DATA(msg)           ((void *)(sizeof(msg) + (char *)(&msg)))
#endif
/* ****************End of MACROS Definitions from devctl.h *********/

/* ****************Start of PROCS Definitions from sys/procfs.h *********/
typedef struct _debug_process_info {
    pid_t      pid;
    pid_t      parent;
    uint32_t   flags;
    uint32_t   umask;
    pid_t      child;
    pid_t      sibling;
    pid_t      pgrp;
    pid_t      sid;
    uint64_t   base_address;
    uint64_t   initial_stack;
    uid_t      uid;
    gid_t      gid;
    uid_t      euid;
    gid_t      egid;
    uid_t      suid;
    gid_t      sgid;
    sigset_t   sig_ignore;
    sigset_t   sig_queue;
    sigset_t   sig_pending;
    uint32_t   num_chancons;
    uint32_t   num_fdcons;
    uint32_t   num_threads;
    uint32_t   num_timers;
    uint64_t   start_time;     /* Start time in nsec */
    uint64_t   utime;          /* User running time in nsec */
    uint64_t   stime;          /* System running time in nsec */
    uint64_t   cutime;         /* terminated children user time in nsec */
    uint64_t   cstime;         /* terminated children user time in nsec */
    uint8_t    priority;       /* process base priority */
    uint8_t    reserved2[7];
    uint8_t    extsched[8];
    uint64_t   pls;            /* Address of process local storage */
    uint64_t   sigstub;        /* Address of process signal trampoline */
    uint64_t   canstub;        /* Address of process thread cancellation trampoline */
    uint64_t   private_mem;    /* Amount of MAP_PRIVATE memory */
    uint32_t   appid;          /* Application id */
    uint32_t   type_id;        /* Security type id */
    uint64_t   reserved[8];
} debug_process_t;

typedef debug_process_t procfs_info;

typedef struct _debug_thread_info64 {
    pid_t                       pid;
    pthread_t                   tid;
    uint32_t                    flags;
    uint16_t                    why;
    uint16_t                    what;
    uint64_t                    ip;
    uint64_t                    sp;
    uint64_t                    stkbase;
    uint64_t                    tls;
    uint32_t                    stksize;
    uint32_t                    tid_flags;
    uint8_t                     priority;
    uint8_t                     real_priority;
    uint8_t                     policy;
    uint8_t                     state;
    int16_t                     syscall;
    uint16_t                    last_cpu;
    uint32_t                    timeout;
    int32_t                     last_chid;
    sigset_t                    sig_blocked;
    sigset_t                    sig_pending;
//    __siginfo32_t                __info32;
    siginfo_t					__info32;


    // blocked thread information deleted (see next section)

    uint64_t                    start_time;
    uint64_t                    sutime;
    uint8_t                     extsched[8];
    uint64_t                    nsec_since_block;

    union {
//        __siginfo32_t           info32;
//        __siginfo64_t           info64;
        siginfo_t               info;
    };

    uint64_t                    reserved2[4];
} debug_thread64_t;

typedef debug_thread64_t procfs_status;


#define DCMD_PROC_INFO          0xF1
#define DCMD_PROC_TIDSTATUS     0xF2

enum
{
    EOK                   = 0,
    ENG					  = 1,
};

#define _NTO_PF_ZOMBIE          0x01




/* ****************Start of PROCS Definitions from sys/procfs.h *********/


#endif /* -- End of check for __H_QNX_SYSTEM_TYPES_WRAPPER_H__*/
