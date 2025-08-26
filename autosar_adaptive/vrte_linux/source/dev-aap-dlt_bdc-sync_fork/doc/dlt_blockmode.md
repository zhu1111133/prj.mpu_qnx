# DLT BlockMode

Back to [README.md](../README.md)

## Overview

BlockMode feature provides a mechanism where messages are not discarded by DLT
applications when the library's internal buffer is completely full. This
feature is helpful for developers and testers who need all logged and traced
data to analyze and reproduce an exact error scenario in detail. Instead of
discarding, the application process is **blocked** until the message can be
written into the internal buffer of the DLT User Library.

## BlockMode behavior

One of BlockMode's implementation goals is to reduce the possibility of a
complete system lock as much as possible. To achieve this goal, the BLOCKING
behavior has to be explicitly requested by a DLT Client. In case all DLT Clients
disconnect from the DLT Daemon, the DLT Daemon will automatically switch to
normal (NON-BLOCKING) behavior to reduce the risk of locking the system.
Furthermore, if several DLT Clients request BlockMode, always the last requested
setting is active. E.g. DLT Client *A* connects and requests BLOCKING behavior.
The DLT Daemon will switch to BLOCKING. Afterwards, DLT Client *B* connects and
request NON-BLOCKING. In this case, the DLT Daemon will switch to NON-BLOCKING.
If DLT Client *B* afterwards disconnect from DLT Daemon, the current BlockMode
setting is *NOT* changed. It is up to the user to understand which DLT Clients
connect to the DLT Daemon and which mode they enable. Because of the described
behavior above, it is currently not possible to start an application in BLOCKING
mode or change its behavior without a running DLT Daemon and DLT Client.

## BlockMode configuration

Any DLT Client (e.g. Offline Logstorage device or DLT Viewer) can specify the
applications mode (BLOCKING / NON-BLOCKING), if the BlockMode setting is allowed
by the DLT Daemon. This option can be set in the DLT-Daemon's configuration file
(dlt.conf) as shown below.

1. Set "AllowBlockMode = 1" in dlt.conf file

```
##############################################################################
# Application Specific settings                                              #
##############################################################################
# When this option is activate, a client (e.g. DLT Viewer or Logstorage device) can enable
# BlockMode in user applications.
# If disabled (0 or commented out), BlockMode can never be enabled by a client.
AllowBlockMode = 1
```

2. Configure BlockMode from Offline Logstorage device

A new section name called *General* needs to be added in dlt\_logstorage.conf
with key as *BlockMode* and value can be *ON* or *OFF*.
- ON - Request DLT Daemon to set all applications to BLOCKING
- OFF - Request DLT Daemon to set all applications to NON-BLOCKING

```
[General]
BlockMode=<ON><OFF>
```

3. Configure BlockMode from DLT Viewer

Blockmode request (BLOCKING/NON-BLOCKING) can be sent from DLT Viewer using ECU
configuration dialog as shown below:

![BlockMode control from DLT Viewer](images/dlt_viewer_blockmode.png "BlockMode control from DLT Viewer")

The current BlockMode setting is shown in the ECU configuration section. The
current BlockMode can be requested/set per ECU context menu as shown below:

![BlockMode setting in ECU context menu](images/dlt_viewer_blockmode_ecu.png "BlockMode setting in ECU context menu")

It is furthermore possible to set BlockMode for a specific application. This can
be done by using the Application's specific context menu.

![Set application specific BlockMode](images/dlt_viewer_blockmode_app.png "Set application specific BlockMode")

4. Configure BlockMode using control application

It is also possible to change the BlockMode setting of the DLT Daemon or a
specific application using a control application available on the target.
The following parameters can be set:
- The parameter *-e* can be used to enable BlockMode
- The parameter *-d* can be used to disable BlockMode (set to NON-BLOCKING mode)
- The parameter *-s* can be used to retrieve information about the current
  BlockMode status. An example output of the application is shown below
- If the parameter *-a* is specified as well, the BlockMode is set/retrieved for
  the specified application. In case this application is not running, an error
  message is printed to the user.

```
Usage: dlt-blockmode-ctrl [options]
Send a trigger to DLT daemon to enable/disable the block mode or get current BlockMode status

Options:
  -a         Specify specific application (optional)
  -e         Enable Block mode (mandatory)
  -d         Disable Block mode (mandatory)
  -s         Show current BlockMode setting
  -h         Usage
  -t         Specify connection timeout (Default: 10s)
  -S         Send message with serial header (Default: Without serial header)
  -R         Enable resync serial header
  -v         Set verbose flag (Default:0)
```

```
root@gr-mrb-64:~# dlt-blockmode-ctrl -s
Daemon BlockMode status: NON-BLOCKING
root@gr-mrb-64:~# dlt-blockmode-ctrl -s -a LOG
Application 'LOG' BlockMode status: NON-BLOCKING
root@gr-mrb-64:~# dlt-blockmode-ctrl -s -a NONE
Error response received
```

Using *dlt-blockmode-ctrl* application user can enable/disable BlockMode
dynamically only if at least one DLT Client is connected.

## Start Application in BLOCKING Mode

Current configuration of BlockMode expects that a DLT Client requests BlockMode
to DLT Daemon. When an application is started, the DLT Daemon sends a request to
the application to switch to the configured BlockMode. This might result in
missing logs during startup phase of an application when a huge number of logs
are sent before the BlockMode request reaches the application. To start an
application in BLOCKING mode, the following environment variable has to be set:

```
export DLT_FORCE_BLOCKING=1
```

**Caution**: The DLT Daemon requests to change the BlockMode setting are ignored
when BLOCKING is forced by the user
