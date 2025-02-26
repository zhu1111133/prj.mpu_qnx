# DLT Message Filter

Back to [README.md](../../README.md)

## Executive Summary

The DLT Daemon is a central component in the ADIT Gen3Flex/Evo platform to log
and trace applications. To do so, applications have to register themselves at
the DLT Daemon. Log messages could then be sent to the DLT Daemon. The DLT
Daemon itself forwards these messages to all connected DLT Clients. On the
other hand DLT Clients can send control and injection messages to the DLT
Daemon and connected applications. This is a normal scenario during development
phase. But the DLT Daemon also runs in production phase on the target. In this
phase, the described behavior is not suitable, because an end user should not
be able to view logs and send control messages to the e.g. head unit to change
the configured behavior. The initial design of DLT Daemon did not consider
these security related requirements. Therefore the message filter mechanism
needs to be redesigned.

Usage is available in [dlt_message_filter.md](../dlt_message_filter.md)

## Scope

The design described below is the consequent result from an analysis of the
current implementation found in DLT\_034. Furthermore the proposed design based
the DLT Daemon event handling redesign described in DLT\_035. These documents
can be found under ADIT server.

## Requirements

Requirements for the DLT Message Filter component are written down in
[JAMA](https://jama.adit-jv.com).

## Design Considerations

### Extendibility

The DLT Message Filter component design shall reflect the need for extendibility
in the future. This will be reached by defining a general interface that hided
the actual implementation.

## Use Case
The main use case "Filter log data and control messages" can be broken down into
the following three use cases "Filter log data", "Filter control messages", and
"Security level change request" which are described below.

### Filter log data

Use Case  | Filter log data
----- | ----
Responsibilities | Application: Send log data to DLT Daemon, DLT Daemon: Filters log data, forward log data to connected DLT Clients, if allowed
Trigger	| Log data sent to DLT Daemon
Pre-Condition | Application (can) send log data to the DLT Daemon
Result | Log data is forwarded to connected DLT Clients
Exceptions | -
Variants | Log data is not forwarded to a DLT Client. In case the forwarding is denied by the filter, the log data is not forwarded to the DLT Client

### Filter control/injection messages

Use Case  | Filter control/injection messages
----- | ----
Responsibilities | DLT Client: Send control message to DLT Daemon, DLT Daemon: Filters control message, Executes control message or forward it to an application
Trigger	| Control message sent to DLT Daemon
Pre-Condition | Control message received by DLT Daemon
Result | Control message is executed or forwarded to an application
Exceptions | An unknown control message was received. In case of an received unknown control message, an error response will be sent to the DLT Client
Variants | Control message not executed or forwarded. In case the control message is filtered out, the control message will not forwarded or executed and a DLT\_SERVICE\_RESPONSE\_PERM\_DENIED response will be sent to the DLT Client

### Security level change request

Use Case  | Security level change request
----- | ----
Responsibilities | ALD: Send security level change request to DLT Daemon, DLT Daemon: Check the requested level for validity and change filter level of the configuration
Trigger	| Security level change request sent to DLT Daemon
Pre-Condition | ALD send security level change request to DLT Daemon
Result | Filter level is changed in DLT Daemon
Exceptions | A level out of range was requested (e.g. -1, 101, etc.). In case a level which is out of range was requested from ALD, the filter level won’t be changed in DLT Daemon and an error response will be send to ALD
Variants | Filter level is not changed. In case ALD requests the level which is out of range, the filter level won’t be changed in DLT Daemon and DLT\_SERVICE\_RESPONSE\_ERROR will be sent to ALD

## Design

### Structural View

![Internal structural view](images/message_filter/dlt_message_filter_structural_view.png "Internal structural view")

Basically, a new object, *DltMessageFilter*, is added to the *DltDaemonLocal*
structure. This structure holds all valid filter configurations, created from
information gathered in a configuration file as described above and the current
active filter. A list of known injection messages is stored as well.

### Dynamic View

#### Initialization

![Message Filter initialization](images/message_filter/dlt_message_filter_dynamic_view_init.png "Message Filter initialization")

When the DLT Daemon initializes itself, it initializes the message filter after
the event handler. The message filter will look for its configuration file and
setup internal data structures and the current active configuration by checking
the level. Afterwards it registers itself at the event handler to be able to
receive external events, e.g. to change the filter level. While the message
filter registers itself at the event handler, the event callback *level_changed*
will be registered. This allows the message filter to react on requests to
change the filter level.

#### Initialize connections

![Connection Initialization](images/message_filter/dlt_message_filter_dynamic_view_initconn.png "Connection Initialization")

During DLT Daemon initialization, DLT Clients will be registered at the event
handler. The event handler itself will check if a client can be registered by
calling the message filter interface *is_connection_allowed* function. In case
of an allowed connection type, the connections corresponding file descriptor
will be registered at the poll instance. If not, the client will not be
registered.

#### Change filter level

![Change filter level](images/message_filter/dlt_message_filter_change_filter_level.png "Change filter level")

Whenever a *level_change* event is received at the DLT Daemon, the event
handler looks up the corresponding connection and calls its registered callback.

First, the message filter will check if the received filter level is valid. If
it is the case, it changes the current filter configuration to the received
level. Afterwards it activates or deactivates the TCP\_CLIENT\_CONNECT
connection depending on the new filter configuration. In fact this means, it
removes or adds this connection type from/to the event handling loop. When this
connection is disabled, there is no possibility for a TCP client to connect to
the DLT Daemon and receive log messages.

#### Change filter level control application

It is also possible to change the filter level without a configured backend like
ALD. For this, two new control messages types are available:
- *DLT_SERVICE_ID_SET_FILTER_LEVEL*: Set filter configuration
- *DLT_SERVICE_ID_GET_FILTER_STATUS*: Retrieve current filter configuration

#### Filter control messages

![Command filtering](images/message_filter/dlt_message_filter_filter_control_msg.png "Command filtering")

When a command message is received at the DLT Daemon, the daemon processes this
message and extracts the service ID. The service ID is used in the filter to
determine, if a control message can be executed in the current filter
configuration or not. If it is the case, the command is executed. Otherwise, a
*PermissionDenied* response will be sent back to the sender of the control
message. Filtering Injection messages works in the same way. The main difference
is, that for injection messages the given application identifier, context
identifier, node identifier and service identifier need to be evaluated.

## ALD integration

The described design above makes the integration of ALD easy. During message
filter initialization, the ALD plugin initialization function is called, and
the retrieved file descriptor added to the poll event handling. During
initialization the following callbacks need to be registered:
- *connection_clbk*: called after connection between DLT Daemon and ALD is
  established
- *disConnection_clbk*: called if the connection between DLT Daemon and ALD is
  lost
- *calculate_log_level_clbk*: called after the security level changed
Whenever the ALD sends a request, the procedure as described in
[Change filter level](#change-filter-level) that the appropriate callback is
called. Within this callback, the ALD plugin dispatch function
(*ald_plugin_dispatch()*) needs to be called and the event is then forwarded
to one of the three callbacks described above.

### Change security level

![ALD security level change request](images/message_filter/dlt_message_filter_change_security_level.png "ALD security level change request")

If a security level change request is sent from ALD, the message filter will
check if the received level is valid. If it is the case, it changes the current
active filter level to the level in which level range the value is. For example,
if ALD sends a request to change the level to 35, the current active level is
set to Service because its level range is 20-39.
