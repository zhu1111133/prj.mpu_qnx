//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================
#include <errno.h>
#include <signal.h>
#include <sys/ioctl.h>
#include <sys/iofunc.h>
#include <sys/dispatch.h>
#include <sys/resmgr.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/iomsg.h>
#include <sys/slog.h>
#include <sys/slogcodes.h>
#include <devctl.h>
#include <time.h>

#include "Watchdog.h"
#include "WatchdogDevice.h"

// TODO:  slogf functions shall be wrapped with simplified MACROs or functions.

int32_t io_open(resmgr_context_t *ctp, io_open_t *msg, RESMGR_HANDLE_T *handle, void *extra);
int32_t io_control(resmgr_context_t *ctp, io_devctl_t *msg, RESMGR_OCB_T *ocb);
int32_t io_write(resmgr_context_t *ctp, io_write_t *msg, RESMGR_OCB_T *ocb);
static void setupWatchdogResource(void);

volatile sig_atomic_t gSignalStatus;

// Watchdog Resource attributes
dispatch_t *dispatch_p;
resmgr_attr_t rattr;
dispatch_context_t *context_p;
iofunc_attr_t ioattr;

// connect and I/O functions
resmgr_connect_funcs_t connect_funcs;
resmgr_io_funcs_t io_funcs;

char *wdgName_p = NULL;

void signal_handler(int32_t f_signal)
{
    gSignalStatus = f_signal;
}

static void setupWatchdogResource(void)
{
    int32_t pathID;
    // allocate and initialize a dispatch structure for use
    dispatch_p = dispatch_create();
    if (dispatch_p == NULL)
    {
        slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_WARNING, "Watchdog Resource Manager %s: couldn't dispatch_create: %s",
              wdgName_p, strerror(errno));
        exit(EXIT_FAILURE);
    }

    // set up the resource manager attributes structure, we'll
    // use this as a way of passing information to resmgr_attach().
    // For now, we just use defaults.
    memset(&rattr, 0, sizeof(rattr));

    //  initialize the connect functions and I/O functions tables to
    //  their defaults by calling iofunc_func_init().
    // connect_funcs, and io_funcs variables are already declared.
    iofunc_func_init(_RESMGR_CONNECT_NFUNCS, &connect_funcs,
                     _RESMGR_IO_NFUNCS, &io_funcs);

    // over-ride the connect_funcs handler for open with our io_open,
    // and over-ride the io_funcs handlers for read and write with our
    // io_read and io_write handlers

    connect_funcs.open = io_open;
    io_funcs.write = io_write;
    io_funcs.devctl = io_control;

    // initialize our device description structure
    iofunc_attr_init(&ioattr, S_IFCHR | 0660, NULL, NULL);

    //  call resmgr_attach to register our prefix with the
    //  process manager, and also to let it know about our connect
    //  and I/O functions.
    //  On error, returns -1 and errno is set.
    pathID = resmgr_attach(dispatch_p, &rattr, wdgName_p, _FTYPE_ANY, 0,
                           &connect_funcs, &io_funcs, &ioattr);
    if (pathID == -1)
    {
        slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_WARNING, "Watchdog Resource Manager %s: couldn't attach pathname: %s",
              wdgName_p, strerror(errno));
        exit(1);
    }

    context_p = dispatch_context_alloc(dispatch_p);
    if (NULL == context_p)
    {
        perror("dispatch_context_alloc");
        exit(1);
    }
}

// io_open
//  we are called here when the client does an open.
//  It is up to us to establish a context (in this
//  case NULL will do just fine), and return a status
//  code.

int32_t io_open(resmgr_context_t *ctp, io_open_t *msg, RESMGR_HANDLE_T *handle, void *extra)
{
    // TODO:  Multiple opening shall be refused. Flag mechanism can be used in opening and closing functions.
    slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_INFO,
          "Watchdog Resource Manager %s: User application opens the %s file", wdgName_p, wdgName_p);
    (void)enableWatchdog();
    return (iofunc_open_default(ctp, msg, handle, extra));
}

int32_t io_control(resmgr_context_t *ctp, io_devctl_t *msg, RESMGR_OCB_T *ocb)
{
    int32_t defaultHandlerStatus;
    int32_t *data_p;
    int32_t returnValue = EOK;

    defaultHandlerStatus = iofunc_devctl_default(ctp, msg, ocb);
    if (defaultHandlerStatus != _RESMGR_DEFAULT)
        return defaultHandlerStatus;

    data_p = (int32_t *)_DEVCTL_DATA(msg->i);

    switch (msg->i.dcmd)
    {
    case WDIOC_KEEPALIVE:
        slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_INFO,
              "Watchdog Resource Manager %s: IOCTL WDIOC_KEEPALIVE function call", wdgName_p);
        returnValue = keepAliveWatchdog();
        break;
    case WDIOC_SETTIMEOUT:
        slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_INFO,
              "Watchdog Resource Manager %s: IOCTL WDIOC_SETTIMEOUT function call", wdgName_p);
        returnValue = setTimeOutWatchdog(*data_p);
        break;
    case WDIOC_GETTIMEOUT:
        slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_INFO,
              "Watchdog Resource Manager %s: IOCTL WDIOC_GETTIMEOUT function call", wdgName_p);
        returnValue = getTimeOutWatchdog(data_p);
        break;
    case WDIOC_GETTIMELEFT:
        slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_INFO,
              "Watchdog Resource Manager %s: IOCTL WDIOC_GETTIMELEFT function call", wdgName_p);
        returnValue = getTimeLeftWatchdog(data_p);
        break;
    case WDIOC_SETOPTIONS:
        if ((*data_p) & WDIOS_DISABLECARD)
        {
            slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_INFO,
                  "Watchdog Resource Manager %s: IOCTL WDIOS_DISABLECARD function call", wdgName_p);
            returnValue = disableWatchdog();
        }
        if ((*data_p) & WDIOS_ENABLECARD)
        {
            slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_INFO,
                  "Watchdog Resource Manager %s: IOCTL WDIOS_ENABLECARD function call", wdgName_p);
            returnValue = enableWatchdog();
        }
        break;
    // TODO: For unsupported features, add a corresponding API function call
    case WDIOC_GETSTATUS:
        slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_WARNING,
              "Watchdog Resource Manager %s: IOCTL WDIOC_GETSTATUS feature is not supported", wdgName_p);
        returnValue = ENOSYS;
        break;
    case WDIOC_GETBOOTSTATUS:
        slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_WARNING,
              "Watchdog Resource Manager %s: IOCTL WDIOC_GETBOOTSTATUS feature is not supported", wdgName_p);
        returnValue = ENOSYS;
        break;
    case WDIOC_GETTEMP:
        slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_WARNING,
              "Watchdog Resource Manager %s: IOCTL WDIOC_GETTEMP feature is not supported", wdgName_p);
        returnValue = ENOSYS;
        break;
    case WDIOC_SETPRETIMEOUT:
        slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_WARNING,
              "Watchdog Resource Manager %s: IOCTL WDIOC_SETPRETIMEOUT feature is not supported", wdgName_p);
        returnValue = ENOSYS;
        break;
    case WDIOC_GETPRETIMEOUT:
        slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_WARNING,
              "Watchdog Resource Manager %s: IOCTL WDIOC_GETPRETIMEOUT feature is not supported", wdgName_p);
        returnValue = ENOSYS;
        break;
    default:
        slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_WARNING,
              "Watchdog Resource Manager %s: Invalid Command function call", wdgName_p);
        returnValue = ENOSYS;
    }
    // Clear the return message
    memset(&msg->o, 0, sizeof(msg->o));
    // Update the return message
    msg->o.ret_val = returnValue;
    msg->o.nbytes = sizeof(int32_t);
    return (_RESMGR_PTR(ctp, &msg->o, sizeof(msg->o) + sizeof(int32_t)));
}

//  io_write
//  At this point, the client has called their library "write"
//  function, and expects that our resource manager will write
//  the number of bytes that they have specified to some device.
//  Currently, for /dev/watchdog, all of the clients writes always
//  work -- they just go into Deep Outer Space.
//  After our updates, they will be displayed on standard out.

int32_t io_write(resmgr_context_t *ctp, io_write_t *msg, RESMGR_OCB_T *ocb)
{
    int32_t writeStatus;
    char *buf_p;
    uint64_t nbytes;

    if ((writeStatus = iofunc_write_verify(ctp, msg, ocb, NULL)) != EOK)
        return (writeStatus);

    if ((msg->i.xtype & _IO_XTYPE_MASK) != _IO_XTYPE_NONE)
        return (ENOSYS);

    // Extract the length of the client's message.
    nbytes = _IO_WRITE_GET_NBYTES(msg);

    // Filter out malicious write requests that attempt to write more
    //  data than they provide in the message.
    if (nbytes > (size_t)ctp->info.srcmsglen - (size_t)ctp->offset - sizeof(io_write_t))
    {
        return EBADMSG;
    }

    // set up the number of bytes (returned by client's write())
    _IO_SET_WRITE_NBYTES(ctp, (int64_t)nbytes);

    buf_p = (char *)malloc(nbytes + 1);
    if (buf_p == NULL)
        return (ENOMEM);

    //  Reread the data from the sender's message buffer.
    //  We're not assuming that all of the data fit into the
    //  resource manager library's receive buffer.

    resmgr_msgread(ctp, buf_p, nbytes, sizeof(msg->i));
    buf_p[nbytes] = '\0'; // just in case the text is not NULL terminated

    // scan to see whether or not we got the magic character
    if ((buf_p[0] == 'V') && (nbytes == 2))
    {
        slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_INFO,
              "Watchdog Resource Manager %s: Disable watchdog as magic char 'V' is read", wdgName_p);
        disableWatchdog();
        return (_RESMGR_NPARTS(0));
    }
    else
    {
        slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_INFO,
              "Watchdog Resource Manager %s: Refresh the watchdog timeout", wdgName_p);
        keepAliveWatchdog();
    }
    free(buf_p);

    if (nbytes > 0)
        ocb->attr->flags |= IOFUNC_ATTR_MTIME | IOFUNC_ATTR_CTIME;

    return (_RESMGR_NPARTS(0));
}

// Assemble watchdog device name using environemnt variables
// Sets the wdgName to /dev/watchdog* where * is the value of WDG environment variable if it exsits.
// Example:
//   WDG=1 ./rb-watchdog  -->  will create /dev/watchdog1
char *setupWatchdogName()
{
    char *name = malloc(sizeof(char) * 100);
    if (name != NULL)
    {
        strncpy(name, WATCHDOG_DEVICE, 100);
        const char *wdgEnv = getenv("WDG");
        if (wdgEnv != NULL)
        {
            strncat(name, wdgEnv, 100 - strlen(name) - 1);
        }
    }
    return name;
}

int32_t main()
{
    int result = EXIT_SUCCESS;
    wdgName_p = setupWatchdogName();
    if (wdgName_p != NULL)
    {
        // setup resource manager and corresponding I/O functions
        setupWatchdogResource();

        signal(SIGTERM, signal_handler);

        initializeWatchdog(wdgName_p);

        while (gSignalStatus != SIGTERM)
        {
            if ((context_p = dispatch_block(context_p)) == NULL)
            {
                slogf(_SLOG_SETCODE(_SLOGC_CHAR, 0), _SLOG_WARNING,
                      "Watchdog Resource Manager %s: dispatch_block failed: %s", wdgName_p, strerror(errno));
                exit(1);
            }
            dispatch_handler(context_p);
        }

        free(wdgName_p);
    }
    else
    {
        result = EXIT_FAILURE;
    }

    return result;
}
