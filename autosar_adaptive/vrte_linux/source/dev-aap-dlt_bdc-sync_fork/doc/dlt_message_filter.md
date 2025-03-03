# DLT Message Filter

Back to [README.md](../README.md)

## Overview

The first goal of the message filter implementation is to define a standardized
way to filter the forwarding of log messages to different connected DLT Clients
(Offline Trace, Offline Logstorage, DLT Viewer connected via TCP or serial
connections). Furthermore, incoming control and injection messages need to be
filtered as well to secure the system against unintended usage.

The second goal of the message filter introduction to DLT is the harmonization
of the earlier available LogMode implementation and the integration of an ALD
based security level concept. Especially the LogMode implementation has the
drawback that hardcoded checks in the DLT Daemon source code make its modes very
static. Changing the behavior is only possible by changing the source code. In
contrast the older ALD related implementation introduced some kind of
configurability, but its implementation was tightly coupled to ALD itself which
makes it difficult to harmonize it with the OSS community code.

The introduced message filter enables users to create and adapt filter
configurations to their needs by editing a message filter configuration file
which is read by the DLT Daemon during its initialization.

## Configuration

The configuration file consists of several sections which are explained below
in detail. The configuration file is written in the INI file format and uses the
Config File Parser component internally to parse the configuration.

The first section of the configuration file is *[General]*. This section has the
properties:
- **Name**: Name of the filter configuration
- **DefaultLevel**: Set the default level which is set during DLT Daemon startup
- **Backend**: Name of the message filter backend (Optional)

It is possible to define up to 100 different filter configurations. A filter
configuration is configured in a separate section with the section header
*[FilterX]* whereas *X* is a unique number. A filter configuration consists of:
- **Name**: Name of the configuration
- **Level**: The upper bound of the level range. Different filter configurations
  shall be sortable by their level. A lower level indicates a higher security
  level, whereas the value 0 indicates the most secure level.
- **Clients**: A comma separated list of allowed DLT Clients specified by their
  type. It is possible to specify a list of DLT Clients, "*" to allow all DLT
  Clients as well as "None/NONE/none" to indicate that messages will not be
  forwarded at all.
    - TCP: log data send via TCP connection
    - Serial: log data send via Serial connection
    - Trace: Offline Trace is allowed to store log data
    - Logstorage: Offline Logstorage is allowed to store log data
- **ControlMessages**: A list of allowed control messages. If None is specified,
  no control message is allowed, a '*' can be used to indicate that all control
  messages are allowed; otherwise a list of control message codes can be given
  in hexadecimal notation, e.g. 0x01, 0x02, 0x03, 0x13
  (DLT\_SERVICE\_ID\_SET\_LOG\_LEVEL, DLT\_SERVICE\_ID\_SET\_TRACE\_STATUS,
  DLT\_SERVICE\_ID\_GET\_LOG\_INFO, DLT\_SERVICE\_ID\_GET\_SOFTWARE\_VERSION).
- **Injection**: A list of allowed injection messages specified by names; if
  "None" is specified, no injection message is allowed, a '*' can be used to
  indicate that all injection messages are allowed.

An injection message filter configuration is written in a separate section with
the section header *[InjectionX]* whereas *X* is a unique number. An injection
is defined by:
- **Name**: A unique name of the injection
- **LogAppName**: An application identifier (e.g. LOG)
- **ContextName**: A context identifier (e.g. TEST)
- **NodeID**: Node identifier (ECUid; e.g. ECU1)
- **ServiceID**: One or more service identifier, separated by a comma; it is
  also possible to specify "*" to indicate that all service identifier of the
  given application/context is valid.

### Genivi Default *LogMode* Configuration

To illustrate the description above the *LogMode* message filter configuration
file is given here.

```
[General]
Name = Genivi-LogMode
DefaultLevel = 100

[Filter1]
Name            = Off
Level           = 24
Clients         = NONE
ControlMessages = NONE
Injections      = NONE

[Filter2]
Name            = Internal
Level           = 49
Clients         = TRACE, LOGSTORAGE
ControlMessages = NONE
Injections      = NONE

[Filter3]
Name            = External
Level           = 99
Clients         = Serial, TCP
ControlMessages = *
Injections      = *

[Filter4]
Name            = Both
Level           = 100
Clients         = *
ControlMessages = *
Injections      = *
```

## Message Filter Control

The DLT Daemon Message Filter can be controlled with the command line
application *dlt-filter-ctrl*.

```
Usage: dlt-filter-ctrl [options]
Send a trigger to DLT daemon to set the filter configuration or print filter status information

Options:
  -e         Set ECU ID (Default: ECU1
  -h         Usage
  -l         Set filter level [0..100]
  -s         Get filter status information
  -t         Specify connection timeout (Default: 10s)
  -S         Send message with serial header (Default: Without serial header)
  -R         Enable resync serial header
  -v         Set verbose flag (Default:0)

```

The parameter *-l <level>* can be used to change the filter level of the DLT
Daemon. The parameter *-s* can be used to retrieve information about the current
filter configuration. An example output of the application is shown in the
figure below.

```
$ dlt-filter-ctrl -s
-----------------------------
Current filter configuration:
-----------------------------
Name:
	Both
Level:
	100
Clients:
	ALL
Control:
	ALL
Injections:
	ALL
-----------------------------
```

**IMPORTANT NOTE**: It is only possible to retrieve and change the filter
configuration if this is explicitly configured in the message filter
configuration file. Normally this application only works if it is running in the
same ECU as the DLT Daemon. The communication between the DLT Daemon and the
application is done via a special UNIX control socket.

## Message Filter Control Backend and ALD

As already mentioned, it is possible to specify a backend for the message filter
implementation in the DLT Daemon by setting the *Backend* property in the
*General* section of the configuration file accordingly. This new event channel
is integrated into the connection based event handling. To add a specific event
handling backend, its implementation has to be added in a few places in the
message filter implementation source code:
- **Initialization**: the *dlt_daemon_prepare_message_filter()* function is
  used to initialize the message filter and therefore the backend initialization
  should be added in this function as well. In this function, the connection to
  the ALD is initialized by calling *ald_plugin_init()*. ALD callback functions
  will be registered as well.
- **De-initialization**: the *dlt_daemon_cleanup_message_filter()* function is
  used to clean up the message filter and the backend clean up should be added
  in this function as well. For ALD, this is done by calling *dlt_ald_deinit()*.
- **Event callback**: the *dlt_daemon_filter_process_filter_control_messages()*
  is the standard callback function when an event from the backend is received.
  The event handling has to be added here as well. When an event from ALD is
  received, the *ald_plugin_dispatch()* function is called which distributes the
  event to the appropriate callback function, e.g.
  *ald_daemon_filter_ald_filter_level_changed()* which changes the filter
  configuration based on the security level received by ALD.

### Authorization Level Daemon Security Levels

The ALD defines four different security levels:
- **Customer**: This level (value "9") is the most restrictive one. No DLT logs
  are sent to external clients (TCP, Serial); only storing into Logstorage is
  allowed. No control and injection messages will be executed or forwarded by
  the DLT Daemon.
- **Resident**: This level (value "19") generally allows forwarding of DLT logs
  to external and internal DLT clients, but no execution of control messages.
- **Service**: This level (value "39") allows forwarding of DLT logs to all DLT
  clients and a limited set of control and injection commands.
- **Production**: This level (value "100") provides full access to all DLT features
  without any restriction.

### ADIT Default DLT Configuration File

To show how the different security levels are configured, the ALD backend based
filter configuration file is given. Especially *[Filter3]*, the *Service* Level
configuration has to be seen as example how to configure a subset of allowed
control and injection messages. A security level can be represented by a certain
number which indicates upper bound of the level range. The filters will be
sorted by the level and automatically lower bound will be set to each filter.

```
[General]
Name            = ALD-backend-filter
DefaultLevel    = 40
Backend         = ALD

[Filter1]
Name            = Customer
Level           = 9
Clients         = LOGSTORAGE
ControlMessages = NONE
Injections      = NONE

[Filter2]
Name            = Resident
Level           = 19
Clients         = *
ControlMessages = NONE
Injections      = NONE

[Filter3]
Name            = Service
Level           = 39
Clients         = *
ControlMessages = 0x01, 0x02, 0x03, 0x13
Injections      = i1

[Filter4]
Name            = Production
Level           = 100
Clients         = *
ControlMessages = *
Injections      = *

[Injection1]
Name            = i1
LogAppName      = LOG
ContextName     = TEST
NodeID          = ECU1
ServiceID       = 4096
```

## Message Filter in case of MultiNode

As described above, the message filter handles the two directions:
- **Log messages from applications to connected DLT Clients** - All log messages,
  independent of their origin (same node or passive node), are filtered by the
  message filter component. E.g. if only Logstorage is configured as possible
  log message source, no log messages from passive nodes will reach a connected
  DLT Viewer.
- **Control/injection messages from DLT Clients to the DLT Daemon or DLT
  applications** - The Gateway DLT Daemon checks the destination of the control
  message and forwards it to the corresponding passive DLT Daemon before the
  message filter component checks the message.
