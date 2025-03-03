# DLT BlockMode

Back to [README.md](../../README.md)

## Executive Summary

This document introduces the design specification of DLT BlockMode. The DLT
BlockMode is a necessary extension to DLT especially meant to be used when
engineers and tester rely on complete application logs without any loss of
messages.

Usage is available in [dlt_blockmode.md](../dlt_blockmode.md)

## Scope

This document describes the design of DLT BlockMode. The current Genivi DLT is
not expected to block any application. To achieve this, the DLT User Library as
well as the DLT Daemon implement internal buffer in case no receiver of log
messages is available. DLT Messages are stored in the DLT User Library in case
the DLT Daemon is not available (e.g. not started in early startup phase).
After the DLT Daemon is started, all stored messages are flushed to the DLT
Daemon. Same is true for the DLT Daemon itself. If no DLT Client is connected
DLT Messages are stored inside a ring-buffer. In case the DLT Daemon is started
late or no client is connected, DLT Messages are either discarded (DLT User
Library) or overwritten (DLT Daemon). An engineer or tester of a component
needs to receive all logs of the component to understand certain problems
inside the application. To ensure that no DLT Message gets lost, the DLT
BlockMode is introduced and specified in this document. In the following, the
current status of Genivi DLT User Library is explained in detail to understand
the additions and changes needed to be implemented to make the DLT BlockMode
possible.

## Use Case View

### Primary Use Case

![Primary Use Case](images/blockmode/dlt_blockmode_primary.png "Primary Use Case")

Primary use case is to support debugging IVI system by means of logging debug
messages from applications. The log messages needs to be transferred to DLT
Client running on PC via standard communications like TCP or Serial RS232.
Optionally the log messages may be stored onto removable media like USB-stick or
SD-Card.

### Primitive Use Case

![Primitive Use Case](images/blockmode/dlt_blockmode_primitive.png "Primitive Use Case")

The primitive use case is broken into the following sub use cases; Log
information, Control application, Log persistency, Log routing and Block logging.
Only Block logging will be explained in detail in the following.

Use Case  | Block Logging
----- | ----
Responsibilities | ![Block Logging](images/blockmode/dlt_blockmode_block_logging.png "Block Logging")
Trigger | Communication to DLT Daemon is interrupted (FIFO full), User Library internal buffer is full
Pre-Condition | DLT Client is connected to the head unit and BlockMode is enabled
Result | DLT User Library blocks application execution until log messages can be forwarded to DLT Daemon again (space in internal buffer is available)
Exceptions | Application is killed by external signal, BlockMode is changed to *NON-BLOCKING*
Variants | DLT Client disconnects from target. DLT Daemon updates BlockMode to *NON-BLOCKING* in DLT User Library

## Requirements

Requirements for the DLT BlockMode are written down in
[JAMA](https://jama.adit-jv.com).

## Design Considerations

**Functionality**

DLT BlockMode is designed in a way that all sent messages reach a connected DLT
Client. To overcome the problem with a complete lock of the platform, DLT will
switch into *NON-BLOCKING* mode whenever no DLT Client is connected.

**Usability**

The DLT BlockMode provides an easy to use user interface. The DLT BlockMode is
configurable during build and runtime. A user could enable and disable the DLT
BlockMode for all applications using DLT for logging or a specific application
only.

**Reuse of Existing Software**
The Genivi DLT source code is reused as much as possible. Whenever extensions
added to the code, they should not change the overall code structure of DLT.

## External View

The overall architecture of DLT does not change while introducing BlockMode.

### Process View

BlockMode related changes are described in the following.

#### Logging Information

![Logging](images/blockmode/dlt_blockmode_logging_info.png "Logging")

In the following only Register application, Connect DLT Viewer, Disconnect DLT
Viewer and Control Daemon are described in detail, because integration of
BlockMode introduces some new activities here.

##### Register Application

![Register application](images/blockmode/dlt_blockmode_reg_app.png "Register application")

After registering the application, the DLT Daemon will update the BlockMode
setting inside DLT User Library by sending a request if BlockMode was enabled by
a DLT Client. In the meanwhile, application can register its contexts.

##### Connect DLT Viewer

![Connect DLT Viewer](images/blockmode/dlt_blockmode_conn_viewer.png "Connect DLT Viewer")

When the DLT Viewer connects to DLT Daemon, the user can decide to set the
BlockMode. In case the DLT Daemon is configured to allow BlockMode setting, the
*DLT_RETURN_OK* is returned to DLT Viewer. Otherwise
*DLT_RETURN_PERM_DENIED* is returned.

##### Log information blocked

![Blocked DLT User Library](images/blockmode/dlt_blockmode_log_info_blocked.png "Blocked DLT User Library")

The diagram above shows the intention of BlockMode. Log messages will be
discarded in normal *NON-BLOCKING* mode. To stop the DLT User library of
discarding log messages, the library will block and stop execution until the
FIFO or Unix socket to DLT Daemon accepts data again. Per definition BlockMode
will be only enabled as long as a DLT Client is connected to the DLT Daemon.
Because of that, no further blocking mechanism inside DLT Daemon needs to be
introduced.

##### Control DLT Daemon

![Control DLT Daemon](images/blockmode/dlt_blockmode_ctrl_daemon.png "Control DLT Daemon")

A DLT Client can send a *setBlockMode* request (*BLOCKING*, *NON-BLOCKING*) at
any time during runtime. Whatever BlockMode state was set will be overwritten
with the specified one. As before, if BlockMode is disabled inside DLT Daemon,
a *DLT_RETURN_PERM_DENIED* reply is sent to the DLT Client.

##### Disconnect DLT Daemon

![Disconnect DLT Client](images/blockmode/dlt_blockmode_disconn_daemon.png "Disconnect DLT Client")

When a DLT Client disconnects, the DLT Daemon checks if it was the last
connected DLT Client. If no other DLT Client is connected, the DLT Daemon
updates the BlockMode state automatically to *NON-BLOCKING*.

## Interface Description

There are no changes in the interface to applications; rather new interfaces to
DLT Clients (Service ID) are defined. The additional and updated service IDs are
specified in the section that follows.

### BlockMode related DLT Control Commands

- **DLT_SERVICE_ID_SET_BLOCK_MODE** (Value: 0xf0b)
  Service ID to set a block mode to be used for logging. BLOCKING = 1 or
  NON\_BLOCKING = 0. If apid is set to "XXXX", BlockMode is set to all
  applications.
    - Payload Format

      ```
      typedef struct
      {
          uint32_t service_id;
          char apid[4];
          uint8_t blockmode;
      }DLT_PACKED DltServiceSetBlockMode;
      ```

- **DLT_SERVICE_ID_GET_BLOCK_MODE** (Value: 0xfc)
  Service ID to query the block mode set for logging. BLOCKING = 1 or
  NON\_BLOCKING = 0.
    - Payload format

      ```
      typedef struct
      {
          uint32_t service_id;
          uint8_t response_status;
          char apid[4];
          uint8_t blockmode;
      }DLT_PACKED DltServiceGetBlockMode;
      ```

## Internal View

To understand the integration of BlockMode, the normal (*NON-BLOCKING*) behavior
of DLT User Library need to be explained in detail. The DLT User Library is
linked to each application which wants to use DLT and encapsulates the
communication with the DLT Daemon. The communication is done over two channels.
Log Messages sent from an application are forwarded over a FIFO (*/tmp/dlt*).
This FIFO is established by the DLT Daemon for receiving messages from DLT User
Library. Since all applications are writing onto this FIFO, a FIFO full
situation can occur if the DLT Daemon is not fast enough reading the data. On
the other hand, the DLT User Library creates another FIFO
(*/tmp/dltpipes/dlt1234*) for receiving control messages from DLT Daemon and
DLT Clients (injection messages).

![Communication between DLT User Library and DLT Daemon](images/blockmode/dlt_blockmode_comm.png "Communication between DLT User Library and DLT Daemon")

### DLT User Library

#### Process View

The following sections describe the 'is' status of DLT User Library before
introducing BlockMode in section Blocking Main Thread.

##### Startup

![DLT User Library Startup](images/blockmode/dlt_blockmode_startup.png "DLT User Library Startup")

When an application calls the first time a DLT API (most likely
*DLT_REGISTER_APP*) the DLT User Library will be initialized. BlockMode of a
DLT User Library is always initialized to *NON-BLOCKING*. After initialization
of internal variables, the internal buffer is initialized. Afterwards the FIFOs
to communicate with DLT Daemon will be initialized. Finally, two threads will
be started to handle messages from DLT Daemon (Receiver) and send network trace
messages (Segmented).

##### Shutdown

![DLT User Library Shutdown](images/blockmode/dlt_blockmode_shutdown.png "DLT User Library Shutdown")

In case the DLT\_UNREGISTER\_APP API is called or the process exits, the DLT
User Library is cleaned up. First, the started threads are stopped, afterwards
both FIFOs are closed. Finally the internal buffer is freed.

##### Receive control requests from DLT Daemon

![Receive BlockMode update request](images/blockmode/dlt_blockmode_rcv_req.png "")

The Receiver (thread) reads data from DLT User FIFO. If a message is read, it
checks the message type. In case a *DLT_USER_MESSAGE_LOG_LEVEL* message was
received, log level and trace status are updated. Afterwards it sleeps a
certain amount of time before checking for new messages. This loop is executed
by the Receiver until it is cancelled.

##### Send Log message to DLT Daemon

![Send Log message](images/blockmode/dlt_blockmode_snd_log_msg.png "Send Log message")

Sending a log message starts with preparing the DLT Message structure. If the
connection to DLT Daemon was lost, the connection will be re-enabled if
possible. If the re-connection was successful, the content of the internal
buffer is re-sent as well. Afterwards it is checked if messages had to be
discarded because connection to DLT Daemon was broken and internal buffer was
already full. If there are messages in the internal buffer, these messages are
sent to DLT Daemon. Then the actual log data is written to the Log FIFO. If
this fails, the message is stored in the internal buffer. Afterwards, the
Segmented thread is triggered to resend the buffer (later). This is done by
creating a special message written into the message queue. Finally, the return
value of the whole function is returned. The following return values exist:

----- | ----
DLT\_RETURN\_OK | Writing Log message to FIFO was successful.
DLT\_RETURN\_PIPE\_FULL | Writing Log message to FIFO failed because FIFO is full. Log message is stored in internal buffer.
DLT\_RETURN\_PIPE\_ERROR | Writing Log message to FIFO failed due to FIFO error. Log message stored in internal buffer. FIFO is closed in this case.
DLT\_RETURN\_BUFFER\_FULL | Log message could not be written to FIFO and internal buffer is full. Messages are discarded and overflow counter increased.
DLT\_RETURN\_ERROR | Any other error happened during execution.

This behavior is also true for other messages sent from DLT User Library to DLT
Daemon like application and context registering. The implementation is slightly
different and doubled in each function.

##### Resend message buffer and network message segmentation

![Buffer resend and network trace segmentation](images/blockmode/dlt_blockmode_resend.png "Buffer resend and network trace segmentation")

The Segmenter (Segmented thread) reads a message from the message queue and
checks kind of message. If the payload length is specified as
*DLT_DELAYED_RESEND_INDICATOR_PATTERN* the Segmenter sleeps 100 ms and tries to
resend the internal buffer to DLT Daemon. If this fails, it adds another resend
trigger message to the message queue and continues with the next message on the
message queue. If a network trace message was read from the message queue the
Segmenter segments the message if needed and sends it to the DLT Daemon.

##### Introduce BLOCKING behavior

###### Problem description

Main drawback of current implementation for an easy introduction of BlockMode
is the Segmenter (Seqmented thread). It has two functions as described:
- Prepare long network trace messages to fit into DLT Messages (Segmentation)
  [Producer]
- Resend the internal buffer [Consumer]
Since both tasks cannot be handled by the same thread in a blocking
producer/consumer scenario the functionality of the Segmenter has to be split
into two separate entities (threads).

###### BlockMode event handling
Following diagram gives an overview of blocking the main task in case a log
message cannot be written to FIFO and stored to buffer. If logging to FIFO
failed, a check is introduced if the log message still fits into the internal
buffer. In case the message does not fit into the buffer, it waits until the
buffer is empty with flush\_mutex, which can be continued if
g\_dlt\_buffer\_empty variable is set to 1 in receiver thread. Afterwards, the
message is stored in the internal buffer and the task continues.

![BlockMode event handling](images/blockmode/dlt_blockmode_event_hdl.png "BlockMode event handling")

###### Switch BLOCKING to NON-BLOCKING

Switching between both modes is trivial besides the situation the library is
currently waiting on the free message from buffer flush thread - see the figure
below. In case the Receiver thread receives a control message from DLT Daemon
to switch to *NON-BLOCKING*. In this case, the Receiver Thread need to send the
free signal to the main thread which then wakes up and writes the message on
hold to buffer which finally will be most likely discarded.

![Switch to NON-BLOCKING while main thread blocks](images/blockmode/dlt_blockmode_non_blocking.png "Switch to NON-BLOCKING while main thread blocks")

### DLT Daemon

#### Logical View

![BlockMode state machine](images/blockmode/dlt_blockmode_state_machine.png "BlockMode state machine")

The DLT Daemon has to track the BlockMode setting. As already explained before,
the DLT Daemon activates *NON-BLOCKING* on startup, because no DLT Client is
connected. If a DLT Client wants to activate BlockMode, a
*set_blockmode(BLOCKING)* control message has to be send explicitly. If the DLT
Daemon receives a message, it switches to *BLOCKING*. Either all or the
specified application will be informed to switch to *BLOCKING*. If another DLT
Client requests the same mode, nothing will happen. But if another DLT Client
requests *NON-BLOCKING* setting, the DLT Daemon will switch back and inform all
applications which currently configured to use *BLOCKING*. Furthermore, the DLT
Daemon switches back to *NON-BLOCKING* if no DLT Client is connected anymore.
To track the current setting of each DLT application and avoid the need of
sending unnecessary BlockMode updates, the *DltDaemonApplication* structure
needs to be extended. A *blockmode_state* is introduced.

![DltDaemonApplication structure](images/blockmode/dlt_blockmode_dltdaemonapp_str.png "DltDaemonApplication structure")

#### Process View

![Update BlockMode setting all applications](images/blockmode/dlt_blockmode_update_setting_all.png "Update BlockMode setting all applications")

The sequence diagram above gives an overview of a BlockMode setting change
triggered by a DLT Client. The DLT Client sends a *set_blockmode* control
request. In case changing the BlockMode is not allowed, the DLT Daemon returns
permission denied message. Otherwise the DLT Daemon loops over all registered
applications and updates the application's internal BlockMode setting
(*blockmode_state*) if the requested BlockMode setting is not equal to the
already configured one. In case an update happens, a message is sent to the
application to switch the BlockMode state. It is also possible to switch the
BlockMode setting for a specific application only. In this case, the DLT Daemon
searches for the application and updates the BlockMode if necessary. The figure
below shows this scenario.

![Update BlockMode setting specific application](images/blockmode/dlt_blockmode_update_setting.png "Update BlockMode setting specific application")

## Deployment View

### Physical View

Physical view is not influenced by the introduction of BlockMode.

### Package View

The following diagram shows the ipk view of the DLT package. Additional
artifacts introduced due to the introduction of BlockMode are colored in blue.

![Package View](images/blockmode/dlt_blockmode_pkg_view.png "Package View")

## System Resource Usage

Please refer to DLT Daemon specification for information about system resource
usage. Introducing BlockMode does not influence the specification.

## Unit Test

DLT community uses Google C++ Testing Framework to implement unit tests. All
introduced functions have to be tested using this framework for alignment
reasons. Furthermore test scenarios have to be implemented to trigger the DLT
User Library to block an application to verify the behavior. This could be
achieved by slowing down the DLT Daemons main loop and flooding it with lots of
messages.
