# DLT MultiNode Design Specification

Back to [README.md](../../README.md)

# Executive Summary

This document describes DLT MultiNode feature. It includes requirements,
software architecture and internal design specification. DLT MultiNode offers
the possibility to connect DLT Daemons running on different nodes (e.g.
partitions in a virtual Environment) via a privileged Gateway DLT Daemon with a
DLT Client (Log Viewer) running on another computer.

Usage is available in [dlt_multinode.md](../dlt_multinode.md).

## Scope

This document describes the design of DLT MultiNode logging. The design focuses
on features for forwarding log information to a connected Log Viewer, sending
commands to application from the Log Viewer (known as message injection).

## Requirements

Requirements for the DLT MultiNode implementation are written down in
[JAMA](https://jama.adit-jv.com).

## Use Case

### Log information

Use Case  | Log information
----- | ----
Responsibilities | *DLT Applications on a node without direct connection to Log Viewer*: Log application specific encoded data, *Passive DLT Daemon*: Read logged data of an application, Send retrieved logged data to Gateway DLT Daemon, *Gateway DLT Daemon*: Receive data, Send data to all connected DLT clients, *DLT Client (Log Viewer)*: Read data from physical channel
Trigger | An application calls a DLT API to log or trace data
Pre-Condition | DLT Daemon is started on both nodes and log level is configured, The DLT Client (Log Viewer) is connected to the DLT Daemon
Result | Log data is received at the DLT Client and can be processed further (e.g. viewed if Client is a Log Viewer)
Exceptions | -
Variants | Both DLT Daemons started and DLT-Client not connected: Logs from application are saved in an internal ring buffer of the Gateway DLT Daemon. Gateway DLT Daemon is not started or connection between Gateway and Passive DLT Daemon is not established: Logs from application are saved in an internal ring buffer at the Passive DLT Daemon

### Control Applications

Use Case  | Configuration
----- | ----
Responsibilities | *DLT Client (e.g. Log Viewer)*: Send user command/control message to Gateway DLT Daemon, *Gateway DLT Daemon*: Receive command/control message from DLT Client, Check message and determine the node to which the message should be forwarded, Forward command/control message to actual responsible DLT Daemon, *Passive DLT Daemon*: Receive command/control message, Send message to Application, *DLT Application*: Process the command and sends the response message
Trigger | User sends command/control message to application from DLT Client
Pre-Condition | Passive and Gateway DLT Daemons are started and connected, Application is started and its call-back function is registered at the DLT Daemon on a node without direct connection to DLT Client
Result | The Application receives the sent command
Exceptions | DLT Daemon is temporary not available: Injection message is discarded and an error message is sent to the DLT Client. The current message filter configuration does not allow to process the received message: Injection message is discarded and a permission denied message is send to the DLT Client
Variants | Message injection for an application on the directly connected node:	DLT Daemon processes the received message either by executing the control message and/or forwarding the message to the corresponding application, Application executes the command and sends response to the DLT Client via the DLT Daemon.

## Design

### Precondition

The *dlt.conf* configuration file which is read by each DLT Daemon on start-up
contains an entry to specify the ECU identifier (node identifier).

```
# Set ECU ID (Default: ECU1)
ECUId = ECU1
```

It has to be ensured, that each DLT Daemon in the System has a unique ECU
identifier specified. The ECU identifier is included in every DLT Message and is
used to distinguish if a DLT message has to be forwarded to a passive node or
handled by the Gateway DLT Daemon itself. The Gateway has to ensure, that
messages from passive nodes containing a wrong ECU identifier are discarded.

### External View

The figure below shows the external view on the DLT MultiNode. The central
component is the Gateway DLT Daemon which connects external DLT Clients, like
the DLT Viewer running on a host computer with Passive DLT Daemons running on
nodes without a physical connection to external DLT clients. All communication
between passive nodes and DLT Viewer has to be sent via the Gateway node. The
Gateway node forwards log messages coming from passive nodes to all connected
DLT clients. It also forwards command and control requests coming from DLT
clients to the corresponding passive node.

![External view](images/multinode/dlt_multinode_external.png "External view")

### DLT Gateway

The *DltGateway* structure is part of the *DltDaemonLocal* and is responsible
for initializing the passive Node connections. It reads the *dlt_gateway.conf*
configuration file and creates a *DltConnection* for every successfully
connected Passive DLT Daemon. An appropriate passive Node connection type need
to be introduced (*DLT_SERVICE_ID_PASSIVE_NODE_CONNECT*). This connection is
then added to the poll event loop by handing the connection over to the
*DltEventHandler*.

![DltGateway logical view](images/multinode/dlt_multinode_logical.png "DltGateway logical view")

#### Log message forwarding

Whenever a log message from a Passive DLT Daemon is reached at the Gateway DLT
Daemon, the provided callback function is executed. Within this function, the
message is read, checked and forwarded to the *dlt_daemon_client_send()*
function which then distributes the log message to all connected DLT clients.
If the log message is forwarded to a specific DLT client depends on the current
message filter configuration of the Gateway DLT Daemon.

![Passive node message forwarding](images/multinode/dlt_multinode_passive_msg_fwd.png "Passive node message forwarding")

#### Control message forwarding

Control messages from external DLT Clients are received by the Gateway DLT
Daemon. Usually, the Message Filter will check whether the received
control/injection message is allowed in the current filter configuration.
Because of that, the receiver needs to be examined from the message before the
message filter check is executed. If the message has to be sent to another
Passive DLT Daemon, it will be forwarded without any further check.

![Forward control to passive node](images/multinode/dlt_multinode_fwd_ctrl_to_passive.png "Forward control to passive node")

#### On demand Gateway control

The Gateway Node shall have the ability to interrupt the connection to Passive
DLT Daemons at any point in time, e.g. depending on security rules. To support
that, the DLT protocol has to be extended to provide control messages to
initiate or dessolve a certain passive node connection
(*DLT_SERVICE_ID_PASSIVE_NODE_CONNECT*).

```
DLT_SERVICE_ID_PASSIVE_NODE_CONNECT = 0xF08
DLT_SERVICE_ID_PASSIVE_NODE_CONNECTION_STATUS = 0xF09
```

The *DLT_SERVICE_ID_PASSIVE_NODE_CONNECTION_STATUS* request can be used to
get a list of passive nodes and their connection status.

### DLT Message Filter - MultiNode extension
The section above explained how messages are forwarded at the Gateway DLT
Daemon, but does not take into account the message filter. Depending on the
message filter log messages are forwarded to DLT Clients. Furthermore, control
and injection messages are executed or forwarded to the appropriate application
only if the current active filter configuration allows it. Since all messages
from and to Passive DLT Daemons are routed through the Gateway DLT Daemon, the
message filter needs to be extended.

#### Message Filter scenarios

The following different message filter scenarios exist:

- **Ignore routed data**: In this scenario, all messages which are not
  explicitly come from or send to the Gateway node are not filtered at all. The
  advantage of this approach is that there is no need to configure
  control/injection messages which are sent to Passive DLT Daemons. On the other
  hand, not filtering log messages are forwarded to DLT Clients, even if log
  messages from the Gateway DLT Daemon are filtered. This behavior might not be
  expected. Therefore, this scenario is only useful for control and injection
  messages, but not for forwarding log messages.
- **Filter all**: In this scenario, all messages independent of their origin or
  destination are filtered. That means it is not possible to distinguish the
  filter behavior of different nodes which might be an unacceptable restriction.
  Therefore, this scenario is only useful for log messages, but not for control
  and injection messages. Nevertheless, the current filter implementation
  already handles the MultiNode scenario for injection messages. It is possible
  to define injection messages for a specific node.

```
; This is an example how to configure a specific injection message
; filter for ECU2
[Injection1]
Name            = i1
LogAppName      = LOG
ContextName     = TEST
NodeID          = ECU2
ServiceID       = 4096
```

### DLT Offline Logstorage - MultiNode extension

A MultiNode configuration shall be supported by DLT Offline Logstorage as well.
This means, a DLT Offline Logstorage filter configuration shall support the ECU
ID as filter attribute as an optional parameter. A filter supporting the ECU ID
might look like this:

```
[FILTER1]
LogAppName=.*
ContextName=CON1
LogLevel=DLT_LOG_INFO
File=ecu1_con1
FileSize=10000
NOFiles=10
EcuID=ECU1
```

This filter will only store log messages coming from ECU1 with the specified
context CON1 and the log level DLT\_LOG\_INFO. Without the EcuID entry, also Log
messages from any other node would be stored in the log files, if all other
filter attributes match.

## DLT Viewer MultiNode extension

Currently the Log Viewer is able to handle several ECUs within one DLT Viewer
session, but is not able to handle MultiNode Environments correctly. For
example, it is not possible to specify the ECU identifier in the Injection
Configuration dialog when sending injection messages as shown in the figure
below. This needs to be improved.

![Injection Configuration](images/multinode/dlt_multinode_injection_conf.png "Injection Configuration")

Furthermore, the DLT Viewer needs to be updated to execute and handle the
introduced *DLT_SERVICE_ID_PASSIVE_NODE_CONNECTION_STATUS* service
request. This request could be used to update the project view by using the
information returned by the request, e.g. setup passive node ECU entries
automatically as indicated in following diagram.

![Multiple ECUs in DLT Viewer project view](images/multinode/dlt_multinode_viewer_multi_ecu.png "Multiple ECUs in DLT Viewer project view")

Nevertheless, the DLT Viewer extension is currently out of scope of the DLT
Daemon MultiNode implementation and need to be designed and implemented in a
later development step.
