/**
 * @swcomponent SUSDControllerProxy_Component
 * @{
 * @file qnx_ipc_types.h
 * @brief This header file defines macros, types related to QNX IPC,
 *        which are required for unit testing in host (linux) environment
 * @copyright (C) 2021 Robert Bosch GmbH.
 *                The reproduction, distribution and utilization of this file as
 *                well as the communication of its contents to others without express
 *                authorization is prohibited. Offenders will be held liable for the
 *                payment of damages. All rights reserved in the event of the grant
 *                of a patent, utility model or design.
 * @}
 */

#ifndef __H_QNX_IPC_TYPES_H__
#define __H_QNX_IPC_TYPES_H__

#include <signal.h>
#include <stdint.h>
#include <stdlib.h>
#include <time.h>
#include <sys/mount.h>
#include <net/if.h>
#include <sys/ioctl.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define ND_LOCAL_NODE 0
#define _NTO_SIDE_CHANNEL 0x40000000
#define _NTO_CHF_UNBLOCK			0x0002u
#define _IO_BASE 0x100 /* value taken from QNX's sys/iomsg.h */
#define _IO_CONNECT _IO_BASE /* value taken from QNX's sys/iomsg.h */
#define _IO_MAX 0x1FF /* value taken from QNX's sys/iomsg.h */
#define _PULSE_CODE_MINAVAIL 0
#define _PULSE_CODE_MAXAVAIL 127

#define SYSMGR_COID		((int32_t)_NTO_SIDE_CHANNEL)	/* System process connection is always the first side channel */

#define GTEST_MODULE_SYSTEM_STATE_INJECTOR "SYSTEM_STATE_INJECTOR"
#define _PULSE_CODE_UNBLOCK      (-32)	/* Took the value from qnx's sys/neutrino.h */
#define _PULSE_CODE_DISCONNECT   (-33) /* Took the value from qnx's sys/neutrino.h */
#define _PULSE_CODE_THREADDEATH  (-34)	/* Took the value from qnx's sys/neutrino.h */
#define _PULSE_CODE_COIDDEATH    (-35)	/* Took the value from qnx's sys/neutrino.h */
#define _RESMGR_CONNECT_NFUNCS  1
#define _RESMGR_IO_NFUNCS  1
#define S_IFNAM  0x5000

enum _file_type
{
   _FTYPE_ANY = 0
};

struct _io_connect
{
   uint16_t path_len;
   uint8_t extra_type;
   uint16_t extra_len;
   char path[1];
};

struct _msg_info
{
   uint32_t nd;
   uint32_t srcnd;
   int32_t chid;
   int32_t pid;
   int32_t scoid;
   int32_t coid;
   int32_t msglen;
   int32_t srcmsglen;
   int32_t dstmsglen;
   int16_t priority;
   int16_t flags;
   uint32_t reserved;
};

struct _io_connect_link_reply
{
   uint32_t reserved1[2];
   uint8_t eflag;
   uint8_t reserved2[3];
   uint32_t umask;
   uint16_t nentries;
   uint16_t path_len;
};

typedef struct _iofunc_funcs iofunc_funcs_t;

typedef struct _iofunc_mount
{
   uint32_t flags;
   uint32_t conf;
   dev_t dev;
   int32_t blocksize;
   iofunc_funcs_t *funcs;
   void *power;
} iofunc_mount_t;

#define IOFUNC_MOUNT_T iofunc_mount_t

typedef struct _iofunc_attr
{
   IOFUNC_MOUNT_T *mount;
   uint32_t flags;
   int32_t lock_tid;
   uint16_t lock_count;
   uint16_t count;
   uint16_t rcount;
   uint16_t wcount;
   uint16_t rlocks;
   uint16_t wlocks;
   struct _iofunc_mmap_list *mmap_list;
   struct _iofunc_lock_list *lock_list;
   void *list;
   uint32_t list_size;
} iofunc_attr_t;

#define IOFUNC_ATTR_T iofunc_attr_t

typedef struct _iofunc_ocb
{
   IOFUNC_ATTR_T *attr;
   int32_t ioflag;
   uint16_t sflag;
   uint16_t flags;
   void *reserved;
} iofunc_ocb_t;

#define IOFUNC_OCB_T iofunc_ocb_t

#define IOFUNC_ATTR_T iofunc_attr_t

typedef struct _resmgr_context
{
   int32_t rcvid;
   struct _msg_info info;
   int32_t id;
   int32_t reserved;
   int32_t status;
   int32_t offset;
   int32_t size;
} resmgr_context_t;

struct _iofunc_funcs
{
   unsigned nfuncs;IOFUNC_OCB_T *(*ocb_calloc)(resmgr_context_t *ctp, IOFUNC_ATTR_T *attr);
   void (*ocb_free)(IOFUNC_OCB_T *ocb);
   int32_t (*attr_lock)(IOFUNC_ATTR_T *attr);
   int32_t (*attr_unlock)(IOFUNC_ATTR_T *attr);
   int32_t (*attr_trylock)(IOFUNC_ATTR_T *attr);
};

#define RESMGR_HANDLE_T struct _iofunc_attr
#define RESMGR_OCB_T  struct _iofunc_ocb
#define IOFUNC_ATTR_CTIME 0x00000004
#define IOFUNC_ATTR_MTIME 0x00000001

typedef union
{
   struct _io_connect connect;
   struct _io_connect_link_reply link_reply;
} io_open_t;

struct _io_write
{
   uint16_t type;
   uint16_t combine_len;
   int32_t nbytes;
   uint32_t xtype;
};

typedef union
{
   struct _io_write i;
} io_write_t;

struct _io_devctl
{
   uint16_t type;
   uint16_t combine_len;
   int32_t dcmd;
   int32_t nbytes;
   int32_t zero;
};

struct _io_devctl_reply
{
   uint32_t zero;
   int32_t ret_val;
   int32_t nbytes;
   int32_t zero2;
};

typedef union
{
   struct _io_devctl i;
   struct _io_devctl_reply o;
} io_devctl_t;

typedef union
{
   struct _io_connect connect;
   struct _io_connect_link_reply link_reply;
} io_type_t;

struct _io_msg
{
   uint16_t type;
   uint16_t combine_len;
   uint16_t mgrid;
   uint16_t subtype;
};

typedef union
{
   struct _io_msg i;
} io_msg_t;

struct _io_close
{
   uint16_t type;
   uint16_t combine_len;
};

typedef union
{
   struct _io_close i;
} io_close_t;

typedef struct _resmgr_attr
{
   uint32_t flags;
   uint32_t nparts_max;
   uint32_t msg_max_size;
   int32_t (*other_func)(resmgr_context_t *ctp, void *msg);
} resmgr_attr_t;

typedef struct _resmgr_connect_funcs
{
   uint32_t nfuncs;
   int32_t (*open)(resmgr_context_t *ctp, io_open_t *msg,
   RESMGR_HANDLE_T *handle, void *extra);
   int32_t (*unlink)(resmgr_context_t *ctp, io_type_t *msg,
   RESMGR_HANDLE_T *handle, void *reserved);
   int32_t (*mknod)(resmgr_context_t *ctp, io_type_t *msg,
   RESMGR_HANDLE_T *handle, void *reserved);
   int32_t (*readlink)(resmgr_context_t *ctp, io_type_t *msg,
   RESMGR_HANDLE_T *handle, void *reserved);
} resmgr_connect_funcs_t;

typedef struct _resmgr_io_funcs
{
   uint32_t nfuncs;
   int32_t (*read)(resmgr_context_t *ctp, void *msg,
   RESMGR_OCB_T *ocb);
   int32_t (*write)(resmgr_context_t *ctp, io_write_t* msg,
   RESMGR_OCB_T *ocb);
   int32_t (*write64)(resmgr_context_t *ctp, io_write_t* msg,
   RESMGR_OCB_T *ocb);
   int32_t (*devctl)(resmgr_context_t *ctp, io_devctl_t *msg,
   RESMGR_OCB_T *ocb);
   int32_t (*close_ocb)(resmgr_context_t *ctp, void *reserved,
   RESMGR_OCB_T *ocb);
   int32_t (*openfd)(resmgr_context_t *ctp, void *msg,
   RESMGR_OCB_T *ocb);
   int32_t (*mmap)(resmgr_context_t *ctp, void *msg,
   RESMGR_OCB_T *ocb);
   int32_t (*sync)(resmgr_context_t *ctp, void *msg,
   RESMGR_OCB_T *ocb);
   int32_t (*msg)(resmgr_context_t *ctp, io_msg_t *msg,
   RESMGR_OCB_T *ocb);
   int32_t (*close_dup)(resmgr_context_t *ctp, io_close_t *msg,
   RESMGR_OCB_T *ocb);
} resmgr_io_funcs_t;

struct _dispatch
{
   int32_t (*other_func)(resmgr_context_t *ctp, void *msg);
   unsigned nparts_max;
   unsigned msg_max_size;
   int32_t block_type;
   struct timespec timeout;
   uint32_t flags;
   int32_t chid;
   uint32_t context_size;
};

typedef struct _dispatch dispatch_t;

typedef union _dispatch_context
{
   resmgr_context_t resmgr_context;
} dispatch_context_t;

#define _IOFUNC_NFUNCS ((sizeof(iofunc_funcs_t)-sizeof(unsigned))/sizeof(void*))

typedef int32_t mqd_t;

typedef struct _name_attach
{
   dispatch_t* dpp;
   int32_t chid;
   int32_t mntid;
   int32_t zero[2];
} name_attach_t;

struct _pulse
{
   uint32_t type;
   uint32_t subtype;
   int32_t code;
   uint32_t zero[3];
   union sigval value;
   int32_t scoid;
};

typedef struct
{
   uint32_t mode;
   uint32_t clock_rate;
} spi_cfg_t;

typedef struct
{
   uint32_t device; /* Device ID */
   char name[16]; /* Device description */
   spi_cfg_t cfg; /* Device configuration */
} spi_devinfo_t;

typedef struct
{
   uint32_t version;
   char name[16]; /* Driver name */
   uint32_t feature;
} spi_drvinfo_t;

struct mq_attr
{
   __syscall_slong_t mq_flags; /* Message queue flags.  */
   __syscall_slong_t mq_maxmsg; /* Maximum number of messages.  */
   __syscall_slong_t mq_msgsize; /* Maximum message size.  */
   __syscall_slong_t mq_curmsgs; /* Number of messages currently queued.  */
   __syscall_slong_t  __pad [4];
};

typedef struct iovec_stub
{
   void *iov_base;
   size_t iov_len;
} iov_t;

enum _io__Uint16types
{
   _IO_READ, _IO_WRITE, _IO_RSVD_CLOSE_OCB, _IO_STAT, _IO_NOTIFY, _IO_DEVCTL
};

struct ifdrv
{
   char ifd_name[IFNAMSIZ];
   unsigned long ifd_cmd;
   size_t ifd_len;
   void *ifd_data;
};

#define IOCPARM_MASK 0x3fffu
#define IOCPARM_LEN(x) (((x) >> 16) & IOCPARM_MASK)
#define SIOCSIFGENERIC _IOW('i', 57, struct ifreq)
#define SIOCGIFGENERIC _IOWR('i', 58, struct ifreq)
#define SIOCSETVLAN SIOCSIFGENERIC
#define SIOCGETVLAN SIOCGIFGENERIC
#define SIOCIFCREATE _IOW('i', 122, struct ifreq)
#define SIOCSDRVSPEC _IOW('i', 123, struct ifdrv)
#define SIOCGETVLANPRIO _IOWR('i', 144, struct ifreq)
#define SIOCSETVLANPRIO  _IOW('i', 143, struct ifreq)
#define SIOCDIFADDR_IN6 44
#define _MFLAG_OCB 0x80000000

struct vlanreq
{
   char vlr_parent[IFNAMSIZ];
   unsigned short vlr_tag;
};

struct sockaddr_in_
{
   uint8_t sin_len;
   sa_family_t sin_family;
   in_port_t sin_port;
   struct in_addr sin_addr;
   int8_t sin_zero[8];
};

struct in_aliasreq
{
   char ifra_name[IFNAMSIZ];
   struct sockaddr_in_ ifra_addr;
   struct sockaddr_in_ ifra_dstaddr;
#define ifra_broadaddr ifra_dstaddr
   struct sockaddr_in_ ifra_mask;
};

struct ifaliasreq
{
   char ifra_name[IFNAMSIZ];
   struct sockaddr ifra_addr;
   struct sockaddr ifra_dstaddr;
#define ifra_broadaddr ifra_dstaddr
   struct sockaddr ifra_mask;
};
#define SIOCAIFADDR _IOW('i', 26, struct ifaliasreq)

struct in6_addrlifetime
{
   time_t ia6t_expire;
   time_t ia6t_preferred;
   uint32_t ia6t_vltime;
   uint32_t ia6t_pltime;
};

struct in6_ifstat
{
   uint64_t ifs6_in_receive;
   uint64_t ifs6_in_hdrerr;
   uint64_t ifs6_in_toobig;
   uint64_t ifs6_in_noroute;
   uint64_t ifs6_in_addrerr;
   uint64_t ifs6_in_protounknown;
   uint64_t ifs6_in_truncated;
   uint64_t ifs6_in_discard;
   uint64_t ifs6_in_deliver;
   uint64_t ifs6_out_forward;
   uint64_t ifs6_out_request;
   uint64_t ifs6_out_discard;
   uint64_t ifs6_out_fragok;
   uint64_t ifs6_out_fragfail;
   uint64_t ifs6_out_fragcreat;
   uint64_t ifs6_reass_reqd;
   uint64_t ifs6_reass_ok;
   uint64_t ifs6_reass_fail;
   uint64_t ifs6_in_mcast;
   uint64_t ifs6_out_mcast;
};

struct icmp6_ifstat
{
   uint64_t ifs6_in_msg;
   uint64_t ifs6_in_error;
   uint64_t ifs6_in_dstunreach;
   uint64_t ifs6_in_adminprohib;
   uint64_t ifs6_in_timeexceed;
   uint64_t ifs6_in_paramprob;
   uint64_t ifs6_in_pkttoobig;
   uint64_t ifs6_in_echo;
   uint64_t ifs6_in_echoreply;
   uint64_t ifs6_in_routersolicit;
   uint64_t ifs6_in_routeradvert;
   uint64_t ifs6_in_neighborsolicit;
   uint64_t ifs6_in_neighboradvert;
   uint64_t ifs6_in_redirect;
   uint64_t ifs6_in_mldquery;
   uint64_t ifs6_in_mldreport;
   uint64_t ifs6_in_mlddone;
   uint64_t ifs6_out_msg;
   uint64_t ifs6_out_error;
   uint64_t ifs6_out_dstunreach;
   uint64_t ifs6_out_adminprohib;
   uint64_t ifs6_out_timeexceed;
   uint64_t ifs6_out_paramprob;
   uint64_t ifs6_out_pkttoobig;
   uint64_t ifs6_out_echo;
   uint64_t ifs6_out_echoreply;
   uint64_t ifs6_out_routersolicit;
   uint64_t ifs6_out_routeradvert;
   uint64_t ifs6_out_neighborsolicit;
   uint64_t ifs6_out_neighboradvert;
   uint64_t ifs6_out_redirect;
   uint64_t ifs6_out_mldquery;
   uint64_t ifs6_out_mldreport;
   uint64_t ifs6_out_mlddone;
};

struct in6_ifreq
{
   char ifr_name_[IFNAMSIZ]; /* renamed from ifr_name to ifr_name_ to avoid conflict in declaration */
   union
   {
      struct sockaddr_in6 ifru_addr;
      struct sockaddr_in6 ifru_dstaddr;
      short ifru_flags;
      int32_t ifru_flags6;
      int32_t ifru_metric;
      caddr_t ifru_data;
      struct in6_addrlifetime ifru_lifetime;
      struct in6_ifstat ifru_stat;
      struct icmp6_ifstat ifru_icmp6stat;
   } ifr_ifru;
};

#define _NTO_CHF_COID_DISCONNECT    0x0040u

#define SIGEV_PULSE_PRIO_INHERIT (-1)

#define SIGEV_PULSE_INIT(__e, __f, __p, __c, __v)

#define SIGEV_MAKE_UPDATEABLE(__e)

#define PROCMGR_VALUE_FREE_MEM          0x00000000u

#define PROCMGR_VALUE_TRIGGER_DOWN      0x80000000u

#endif
