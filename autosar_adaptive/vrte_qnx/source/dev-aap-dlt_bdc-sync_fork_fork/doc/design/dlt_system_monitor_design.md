# DLT System Monitor Design Specification

Back to [README.md](../../README.md)

## Executive Summary

This document describes the design of a remote System Monitor using the DLT
framework. A DLT application runs on the target and collects information about
the running Linux system by executing standard Linux tools or reading
information directly from /proc file system. This information is sent to the
host using the DLT logging facilities. The collected system information is
presented to the user inside the DLT Viewer, the DLT community's standard
application to view DLT logs and interact with the DLT Daemon and applications.
The System Monitor provides an easy to use graphical user interface to view
system information. The user does not need to login into the target system or to
have deep knowledge of the different Linux command line tools to gather the
desired information.

Usage is available in [dlt_system_monitor.md](../dlt_system_monitor.md).

## Scope

This document explains the design of a remote System Monitor built on top of the
DLT framework. The System Monitor consists of two main parts; one runs on the
target system to gather information about the target system status (backend)
and the other runs on the host system to display the collected information
(frontend). Both parts and their communication protocol are described within
this document. The host part of the System Monitor is integrated in the DLT
Viewer. It displays the collected system status information and provides an
interface to control the backend on the target. The document explains how the
DLT Viewer is extended to integrate the System Monitor presentation modules.
Furthermore, this document describes how the System Monitor can be extended;
and is therefore recommended to be read by users and developers who want to
extend the System Monitor.

## Use Case View

### Primary View

![Primary Use Cases](images/system_monitor/dlt_sysmon_primary.png "Primary Use Cases")

The Primary Use Case of the System Monitor is to provide system status
information to the user. The data needs to be collected on the head unit and
transferred to the host. The DLT Logging mechanism is used as transport
protocol. On the host side the collected data is presented to the user.

### Primitive View

![Primitive Use Cases](images/system_monitor/dlt_sysmon_primitive.png "Primitive Use Cases")

The primitive use cases are broken into the following sub use cases which are
further explained using use case contracts and Activity diagrams.

#### Activate data collection

Use Case  | Activate data collection
----- | ----
Responsibilities | ![Activate Data Collection](images/system_monitor/dlt_sysmon_active_data_collection.png "Activate Data Collection")
Trigger | User activates CPU usage data collection
Pre-Condition | CPU usage data collection is deactivated
Result | CPU usage data collection is activated
Exceptions | -
Variants | Disable CPU usage data collection if the user triggers a deactivation

#### Configure data collection
Use Case  | Configure data collection
----- | ----
Responsibilities | ![Configure Data Collection](images/system_monitor/dlt_sysmon_conf_data_collection.png "Configure Data Collection")
Trigger | User changes CPU usage data collection sample rate
Pre-Condition | CPU usage data collection is activated
Result | CPU usage data collection sample rate is changed
Exceptions | The user specifies a negative value. An error message should be returned to the user to indicate the error
Variants | -

#### Read system information

Use Case  | Read system information
----- | ----
Responsibilities | ![Read System Information](images/system_monitor/dlt_sysmon_read_sys_info.png "Read System Information")
Trigger | Sample rate timer hit
Pre-Condition | CPU usage data collection is activated
Result | CPU usage data is read and temporary stored inside the System Monitor
Exceptions | CPU usage data cannot read. An error message should be send to host indicating the problem
Variants | -

#### Forward data

Use Case  | Forward data
----- | ----
Responsibilities | ![Forward Data](images/system_monitor/dlt_sysmon_fwd_data.png "Forward Data")
Trigger | CPU usage data is ready to be forwarded to host
Pre-Condition | CPU usage data is read and temporary stored inside the System Monitor
Result | Host side received the data
Exceptions | Transport channel is interrupted (e.g. DLT Daemon stopped execution)
Variants | -

#### Present data

Use Case  | Present data
----- | ----
Responsibilities | ![Present Data](images/system_monitor/dlt_sysmon_present_data.png "Present Data")
Trigger | Host side received the data
Pre-Condition | CPU usage data is successfully transferred to host
Result | CPU usage data is updated in the GUI
Exceptions | Error while reading the received data. In this case the user is informed about the error via a message.
Variants | -

#### Store data

Use Case  | Store data
----- | ----
Responsibilities | ![Store Data](images/system_monitor/dlt_sysmon_store_data.png "Store Data")
Trigger | Host side received the data
Pre-Condition | Database connection is open and CPU table has been successfully created in the database.
Result | CPU usage data is stored in the CPU table in the database.
Exceptions | Error while reading the received data. In this case the user is informed about the error via a message. Error occurred while saving to the database or table was not previously created in the database.
Variants | CPU usage data is only stored in the log file on the Host system.

#### Replay data

Use Case  | Replay data
----- | ----
Responsibilities | ![Replay Data](images/system_monitor/dlt_sysmon_replay_data.png "Replay Data")
Trigger | User requests for stored CPU data within a time stamp frame to be replayed
Pre-Condition | CPU data has been successfully stored in the database
Result | CPU usage data is read from the database and presented to the user
Exceptions | Error occurred while reading the CPU Usage data from the database. In this case the user is informed about the error via a message.
Variants | Scroll to CPU usage data received at an earlier timestamp

## Requirements

Requirements for the DLT System Monitor implementation are written down in
[JAMA](https://jama.adit-jv.com).

## Design Considerations

**Platform independency of data presentation**

The data presentation of the System Monitor shall run on Linux and Windows
platforms. This is ensured by integrating the data presentation into the DLT
Viewer which is available for Linux and Windows.

**Extendibility**

The System Monitor shall easily be extendible with new functionalities, like
adding other system resources to be monitored.

**Modularity**

The System Monitor shall be designed modular to be easily configurable for the
user (e.g. start/stop different data collectors at any time). Furthermore, some
system resources might need root access to be monitored. (E.g. network devices).
In case these devices cannot be monitored due to security restrictions or not
available on the system, the overall functionality of the System Monitor shall
not be affected.

**Reuse of Existing Software**

The System Monitor reuses a combination of available tools to monitor the system
status (e.g. ps), transfer the collected data (DLT) and present the data to the
user (DLT Viewer, qwt library).

## External View

The described use cases are realized by introducing a centralized System Monitor
in the system. On the target, the System Monitor is a central unit to collect
and forward system status information which is also called the System Monitor
Backend. Since a lot of standard Linux tools already exist, the System Monitor
will make use of these components instead of trying to reinvent the wheel. The
collected data will then be forwarded to a connected host using DLT. System
Monitor Frontend provides a Graphical User Interface to the user to present the
collected data and control the System Monitor Backend. Also the host part reuses
an available tool namely the DLT Viewer to reduce development time and provide
system status information to the user along with DLT logs of other applications
inside one analysis tool.

### Logical View

The System Monitor Frontend extends the DLT. The integration of the System
Monitor into the DLT Viewer makes use of the provided Plug-in mechanisms which
makes the reception of relevant DLT messages and extension of the DLT Viewer's
GUI relatively easy. The System Monitor Backend is a user land application
linked to the DLT User library to forward system status information to the
System Monitor Frontend. The System Monitor Backend itself will capture system
status information by reading the /proc file system and other available tools.

![System Monitor Logical View](images/system_monitor/dlt_sysmon_logical.png "System Monitor Logical View")

### Dynamic View
Diagram below gives an overview of the System Monitor at runtime. A user
usually starts the DLT Viewer and connects it to the target system. The DLT
Viewer itself loads all available plugins. Some of these plugins are data
presenters which are displayed in a System Monitor window. Automatically or on
behalf of the user, the System Monitor Frontend configures and/or starts its
Backend by sending a command via DLT (injection message). At this point in time,
the Backend has already configured itself and its data collectors. In case the
Frontend sends a configuration signal, the Backend will reconfigure the data
collectors. After receiving the start signal, the data collectors will start
collecting the requested system status information. This information then will
be sent via the DLT Daemon to the DLT Viewer. The System Monitor Frontend data
presenters receive the data; present it to the user through their GUIs.

![Dynamic View](images/system_monitor/dlt_sysmon_dynamic.png "Dynamic View")

## Internal View

While External View gave an overview of the System Monitor as a whole, the
following section will explain technical details about the internal structure
and behavior of the System Monitor.

### Data Collector / Data Presenter

The collection and presentation of data will be done inside separated data
collector / data presenter pairs as shown below.

![Data Collector/Data Presenter components](images/system_monitor/dlt_sysmon_data_collector_presenter.png "Data Collector/Data Presenter components")

Data Collectors running on target system, gathering their specific data of
interest and sending this data via DLT to their corresponding Data Presenters.
The Data Presenter is responsible for post-processing of the data and displaying
it to the user. The following sections describe both components in more detail.

### System Monitor Frontend

The System Monitor frontend is an extension of the DLT Viewer to reuse already
implemented DLT Viewer functionalities like Plugin System. To understand the
integration of the System Monitor relevant parts of the DLT Viewer architecture
are explained in the following sections before describing the System Monitor
extension itself.

#### Structural View

![DLT Viewer Plugin Interfaces](images/system_monitor/dlt_sysmon_structural.png "DLT Viewer Plugin Interfaces")

##### DLT Viewer Plugin Interfaces

The diagram shows the different DLT Viewer plugin interfaces. The main interface
is the *QDLTPluginInterface*. All DLT Viewer plugins need to implement this
interface. It provides functions to access general information like name and
description as well as functionality to persistently load and store plugin
specific configurations. To get access to incoming DLT messages, the
*QDLTPluginViewerInterface* has to be implemented. By implementing this
interface, a plugin gets informed when a new DLT message is received and added
to the active DLT file by calling the *updateMsg(int, QDltMsg &)* function of
every enabled plugin. Inside this function a plugin has full access to the DLT
message. In case of a *Data Presenter*, the plugin need to evaluate if the
message contains data from the corresponding Data Collector by checking the
Application and Context Identifier. The *QDLTPluginControlInterface* has to be
implemented if the plugin need to send injection messages to DLT applications
on the target. These messages can be sent by using the
*controlMsg(int, QDltMsg &)* function. Since the user shall be able to change
the behavior of the System Monitor backend, Data Presenter plugins need to
implement this interface. *QDLTCommandInterface* and *QDLTDecoderInterface* are
not needed for the System Monitor. Figure gives an overview of the plugin
interfaces. To differentiate all System Monitor Data Presenter plugins from
other DLT Viewer plugins, the System Monitor Data Presenters must implement the
*QDLTPluginSystemMonitorInterface* shown below.

![DLT Viewer Plugin Interface](images/system_monitor/dlt_sysmon_interface.png "DLT Viewer Plugin Interface")

The *QDLTPluginSystemMonitorInterface* provides a list of function prototypes
which are described in the bullet points that follow:

- *addContextMenuItems(QMenu \*menu))*: To create plugin specific context menu
  entries .(The context menu shall provide access to the System Monitor plugin
  specific control and configuration options.
- *getCollectorLibName()*: returns the name of the Data Collector library loaded by the System Monitor backend.
- *QDltPluginLifeCycle\* getLifeCycleInstance()*: To get the Plugin Life Cycle
  instance of a specific plugin. The Plugin Life Cycle defines a state machine
  to manage and control the behavior of each plugin. More details on this are
  described later.
- *onEntryLCState(QString stateName)*: To implement plugin specific actions
  which are to be executed once the plugin's life cycle enters a particular
  state.
- *onExitLCState(QString stateName)*: To implement plugin specific actions which
  are to be executed once the plugin's life cycle exits a particular state.
- *initDBmgr(QDltDBManager &dltDBMgr, QThread &workerThread)*: pass the
  reference of the database handle  needed to create a plugin specific database
  table for storing received System Monitor data. The workerThread reference is
  also passed to the instance of the PluginPlayBackEngine class for each Plugin.
  This reference is futher passed to the PluginDataReplayWorker instance of the
  PluginPlayBackEngine which is used to change the affinity of the
  PluginDataReplayWorker instance object. Each PluginDataReplayWorker instance
  shall run within the context of the workerThread.
- *initCtrlItf(SystemMonitorControl &ctrlItf)*: The System Monitor provides a
  centralized control panel for controlling all System Monitor plugins at the
  same time. This is defined by the SystemMonitorControl interface. This
  prototype is used to provide the plugins access to this control interface.
- *getPlayBackMode()*: returns the current playback mode of the plugin's
  playback engine. Defined playback modes are:
    - *Live*: Plugin is receiving and displaying data from the target.
    - *Scroll*: Plugin is receives data, but does not display data as user is
      scrolling the already displayed data.
    - *ReplayActive*: Plugin is replaying data from the database and presenting
      to user.
    - *ReplayPause*: The user pause the playback of data.
- *getPrevPlayBackMode()*: Returns the previous playback mode of a plugin's
  playback engine.
- *on_click_backToLiveButton(bool flag)*: Calls the
  *on_click_backToLiveButton* operation of its playback engine and further
  implements plugin specific actions for switching from Scroll, ReplayActive or
  ReplayPause mode to the Live mode.
- *on_click_moveToBeginButton(bool flag)*: Calls the
  *on_click_moveToBeginButton* operation of its playback engine and further
  implements plugin specific actions for replaying of the collected data from
  the beginning (when the Data Collector started collecting data).
- *on_click_liveAndReplayButton(bool flag)*: Calls the
  *on_click_liveAndReplayButton* operation of its playback engine. Any other
  plugin specific actions can be implemented here.
- *on_speed_slider_valueChanged(int currentPos)*: Calls the
  *on_speed_slider_valueChanged* operation of its playback engine and further
  implements plugin specific actions to be executed when the speed slider is
  moved. The speed slider is used to set or alter the speed at which the stored
  data is replayed.
- *on_click_JumpToTimeButton(bool flag)*: Calls the
  *on_click_JumpToTimeButton* operation of its playback engine and further
  implements plugin specific actions when user request for data of a specific
  timestamp by clicking on the JumpToTime Button from the control panel.
- *handle_scrollBar_sliderMoved(int currentPos)*: Calls the
  *handle_scrollBar_sliderMoved* operation of its playback engine and plugin
  specific actions to be executed when value of the scrollbar of the control
  panel is changed.
- *handle_scrollBar_sliderPressed()*: Calls the
  *handle_scrollBar_sliderPressed* operation of its playback engine and
  further implements plugin specific actions to be executed when the scrollbar
  is pressed.
- *handle_scrollBar_sliderReleased()*: Calls the
  *handle_scrollBar_sliderReleased* operation of its playback engine and
  further implements plugin specific actions to be executed when the scrollbar
  is released.
- *handle_scrollBar_valueChanged(int currentPos)*: Calls the
  *handle_scrollBar_valueChanged*  operation of its playback engine and
  further implements plugin specific actions to be executed when the scrollbar's
  current position is changed.
- *updateInterval(double interval)*: updates the interval of data collection for
  each plugin when the update interval button is clicked from the control panel.

To summarize, a *System Monitor Data Presenter* plugin need to implement
- *QDLTPluginInterface*
- *QDLTPluginViewerInterface*
- *QDLTPluginControlInterface*
- *QDLTPluginSystemMonitorInterface*

##### DLT Viewer plugin access class

The DLT Viewer accesses the plugin functionality by calling functions of
*QDltPlugin* class, which is shown in following diagram (interface member
functions are omitted). The class object then forwards the call to the specific
implementation inside the plugin code, if the corresponding interface is
implemented. The following code gives an example of forwarding a request to the
corresponding plugin interface code:

```
void QDltPlugin::updateMsg(int index, QDltMsg &msg)
{
if(pluginviewerinterface)
    pluginviewerinterface->updateMsg(index,msg);
}
```

![DLT Viewer plugin access class](images/system_monitor/dlt_sysmon_plugin_access_class.png "DLT Viewer plugin access class")

In order for the System Monitor Plugins to be identified, the *QDltPlugin*
structure is extended with a member variable *QDltPluginSystemMonitorInterface*
*\*pluginsystemmonitorinterface* and a function *isSystemMonitor()*. Following
diagram gives an overview of the Plugin infrastructure.

![DLT Viewer Plugin Infrastructure](images/system_monitor/dlt_sysmon_interface_overview.png "DLT Viewer Plugin Infrastructure")

#### Dynamic View
The DLT Viewer's main window is implemented in the *MainWindow* class. It
contains a plugin manager class (*PluginManager*) which is responsible for
loading the plugins (*QDltPlugin*; see DLT Viewer plugin loading). Furthermore,
the *MainWindow* contains a Project class containing DLT Viewer project
specific information. The Project class also contains a *QTreeWidget* plugin
which is the container for *PluginItems*. A *PluginItem* is a subclass of
*QTreeWidgetItem* and owns a *QDltPlugin*. To distinguish between DLT Viewer
plugins and System Monitor plugins, another *QTreeWidget* is added to the
Project class. It provides the same functionality, but only shows System
Monitor plugins.

##### DLT Viewer plugin loading
When the DLT Viewer is started, it loads all available plugins. This is shown
in diagram below. The *PluginManager* is responsible for finding and loading
plugins. Plugins are either loaded from "./plugins" directory or a directory
stored in the configuration file. In order to load plugins, the *MainWindow*
owns a list of plugins (*QDltPlugin*). For each found plugin entry in the list,
a *PluginItem* is created, initialized and added to the *QTreeWidget* plugin.
In case the plugin is a SystemMonitor plugin it is added to the SytemMonitor
*QTreeWidget*.

![Loading Plugins](images/system_monitor/dlt_sysmon_loading_plugins.png "Loading Plugins")

The user can interact with plugins through the *QTreeWidget* plugin shown in
below diagram. There is another tab for System Monitor plugins which shows the
System Monitor plugins.

![DLT Viewer plugin tree widget](images/system_monitor/dlt_sysmon_tree_widget.png "DLT Viewer plugin tree widget")

#### System Monitor Life Cycle

The use cases described in [Primitive View](#primitive-view) are the baseline
for the definition of the life cycle for the System Monitor Frontend. The
different plugins are analyzed to capture common states and provide a generic
state machine which could be reused by the newly added plugins with minimal
modification and adaptations. The System Monitor life cycle shall describe the
handling of all different System Monitor related plugins of the DLT Viewer. It
must also be noted here that the handling of each Plugin's state machine is
done independent of the Backend. Both Frontend and Backend should be able to
function robustly without error even if there is an error at the other end.

##### Definition of the Life Cycle

The Life Cycle of the plugin is defined based on the consideration that some
plugins shall present static while others periodic data. Both types of plugins
are similar and only differ in that the static data presenters (Plugins)
receive a single data set and display it to the user; whereas the periodic data
presenters (Plugins) receive a continuous update of data set at a defined
interval and display this by updating the data presentation GUI. Based on the
similarity of the System Monitor plugins, the following generic state machine
is designed for each plugin. It must also be noted that the behavior of the
plugin in each state and the transition to another state is dependent on the
DLT Viewer's connection state (offline or online). The plugin may behave
differently or transit to another state if the DLT Viewer suddenly disconnects
from the target or establishes a connection to the target. The Plugin can be
either in an enabled or disabled state. Following figure shows the top level
view of the plugin states.

![System Monitor Life Cycle - Top Level View](images/system_monitor/dlt_sysmon_lifecycle_top.png "System Monitor Life Cycle - Top Level View")

When the plugin is enabled, it can be in different sub states namely the
*"idle"*, *"receiving"*, *"timeout"* and *"incompatible"* states.

![System Monitor Life Cycle - Version Mismatch Case](images/system_monitor/dlt_sysmon_lifecycle_version.png "System Monitor Life Cycle - Version Mismatch Case")

Figure above displays the state diagram in the enabled state when the plugin
detects a version mismatch and transitions from an *"idle"* state to the
*"incompatible"* state. Following diagram displays a normal use case without
error handling and displays the enabled states with timeout handling in case of
no messages are received from the Backend Data Collector even though the request
was successfully sent.

![System Monitor Enabled State - Normal Case without Error Handling](images/system_monitor/dlt_sysmon_enabled_no_error_hdl.png "System Monitor Enabled State - Normal Case without Error Handling")
![System Monitor Enabled State – Normal Case with Error Handling](images/system_monitor/dlt_sysmon_enabled_error_hdl.png "System Monitor Enabled State – Normal Case with Error Handling")

1. **Enabled State**: This is a composite state with different sub states as
  given below. In this state the plugin can trigger the Backend to start
  collecting data, receive data from the backend and present the data to the
  user. Besides triggering the Backend to start collecting data, the plugin
  shall also validate the version compatibility of its Backend in the enabled
  state. The following section gives a detailed description of the sub-states
  within the enabled state.
    - **Idle**: This is the initial state of the plugin when loaded in the
      enabled state. In this state the plugin shall first send a GET\_VERSION
      request to the backend to determine if it is compatible with the Backend
      running on the target. In case of a version mismatch, the plugin shall
      transit to the *"Incompatible"* state. If the received version is
      compatible with the Frontend, then the plugin shall send a
      START\_DATA\_COLLECTION request for the Backend to start collecting data.
      The plugin shall start a timer to determine how long to wait for the
      response from the Backend. The plugin will only transition from this state
      if a valid response message is received from the Backend Collector or the
      response timer expires before the response is received from the Backend
      although the DLT Viewer is connected. In case no response is received and
      the timer expires, the plugin shall transit into the *"timeout"* state
      irrespective of the DLT Viewer's connection state, otherwise it shall
      transit to the *"receiving"* state.
    - **Incompatible**: The state signifies a mismatch in the version between
      the Frontend and its Backend Collector. In this state, only the *"Enable"*
      and *"Disable"* menu context options as well as control panel buttons
      shall be activated. The plugin shall inform the user about the identified
      version mismatch once it enters into this state.
    - **Receiving**: The START\_DATA\_COLLECTION request was successfully sent
      to the System Monitor Backend and a valid response is received by the
      plugin. In this state the plugin shall start a timer to determine how long
      to wait for messages from the backend, receive and process messages. On
      receiving a new message, the previously started timer is stopped; the
      plugin then processes the related data and displays them to the user
      either as a table or as a graph depending on the agreed form of
      presentation. After processing the data the plugin restarts the timer to
      wait for the next message. The plugin shall remain in this state and
      follow the described sequence as long as messages are received within the
      specified period of time. In case no message is received and the timer
      expires, the plugin shall transition to the *"timeout"*. It is important
      to note here that the timer is set for a specified set of data which
      consists of n messages depending on each plugin. Data set is identified by
      first message "BEG" and last message "END".
    - **Timeout**: The timer waiting for response or data from the backend has
      expired without the response or data message being received at the plugin
      although a "START\_DATA\_COLLECTION" request was successfully sent. In
      this state the plugin shall display an information message to the user
      about the delayed message from the target. The Plugin shall remain in the
      *"timeout"* state until a message is received which triggers a transition
      to the *"receiving"* state or the process is canceled by the User by
      clicking on "stop data collection" from the plugin's menu context. This
      User action shall cause a transition to the *"idle"* state. Suppose the
      user does not cancel the process, the plugin shall wait for incoming
      response/data and once it is received, it shall trigger a *"message
      received"* event to trigger a transition to the *"receiving"* state.
2. **Disabled State**: The trigger for transiting into this state is the user
  selecting the option *"disable"* from the menu context of any System Monitor
  plugin or by closing the plugin's Dock Widget window. This is possible from
  any of the sub states of the composite state *"enabled"*. When entering into
  the *"disabled"* state from the *"enabled"* state, the plugin shall trigger
  the System Monitor Backend to stop the collection of data. Enabling the plugin
  from the *"disable"* will cause the plugin to transition to its last enabled
  sub-state.

###### Structural View

![Life Cycle Class Diagram](images/system_monitor/dlt_sysmon_lifecycle_class.png "Life Cycle Class Diagram")

**Description of the Attributes**

The *QDltPluginLifeCycle* runs a *QStateMachine* instance to which manages the
transition from one state to the other. Besides the *QStateMachine* two QTimers
*"m_msgRecvTimer"* and *"m_respTimer"* are defined to ensure that response to
request from the System Monitor Frontend to the Backend are received within a
defined time frame. Also the collected data sent form the Backend to the
Frontend must arrive within a predefined interval. The value of the predefined
interval for each plugin is stored in the CollectorInfo instance of each plugin
*"m_pluginCollectorInfo"*. For proper handling of the plugin states and
updating the plugin information on the System Monitor Tab of the MainWindow and
ProjectWindow, the address of the Project instance of the MainWindow and the
QPlugin are stored in the QDltPluginLifeCycle object of each plugin.

**Operations**

- *init(QDltPlugin &pluginObject, Project &project)*
- *getCurrentStateName()*: Returns the current state name of the plugin's state
  machine.
- *updatePlugin(PluginItem \*item)*: Update the plugin item in the *QTreeWidget*
  of the System Monitor Pane of the Project Window. This is called when the
  plugin is transitions from the disabled state to the enabled state and vice
  versa.
- *initControl(QDltControl \*dltControl)*: Initializes the dltControl object in
  a *QDltPluginLifeCycle* object which is used to send control messages to the
  Backend Collector or target system. Since the type of trigger or control
  request sent to the Backend Collector is dependent on the state of the plugin,
  the control messages are sent from the Life Cycle object.
- *customContextMenuRequested(QMenu \*menu)*: This function is called when the
  user right clicks on the System Monitor pane of the project Window.
- *addStateBasedContextMenuItems(QMenu \*menu)*: Add contextMenu entries for a
  single plugin based on the state of the plugin. For example when the plugin is
  in the *"disabled"* state, only the option *"enable"* is added to the
  ContextMenu or if plugin is in the *"idle"* state, then the "Stop Data
  Collection" option shall not be added to the ContextMenu.
- *addMultiPluginStateBasedContextMenu(QMenu \*menu)*: Add contextMenu entries
  for multiple selected plugin irrespective of the state of the individual
  plugins. All options are displayed whenever multiple plugins are selected and
  right clicked. However, the action of the selected menu entry shall be
  executed for the plugins based on the state of the plugin. For example when
  the plugin in the *"disabled"* state is selected with a plugin in the *"idle"*
  state and "Start Data Collection" is selected from the Menu context; data
  collection shall not be started for the plugin in the *"disabled"* state.
- *on_entry_xxx*: All the *on_entry_xxx* funtions are called when the
  *m_stateMachine* option enters a state where *xxx* corresponds to the state
  name. In this function, all actions to be executed when the plugins enters
  this state are executed. Also plugin specific actions also executed by calling
  the corresponding function of the *m_plugin* object. An example action could be
  updating the plugin DockWigdet window title when the plugin enters the
  *"Timeout"* state to inform user about the delay of messages or disabling
  certain buttons on the control panel when the all plugin enter the disable
  state. The buttons shall be disabled by the last plugin that enters the
  disabled state.
- *on_exit_xxx*: Similar to the *on_entry_xxx* functions, the
  *on_exit_xxx* funtions are called when the *m_stateMachine* option exits a
  state where *xxx* corresponds to the state name. In this function, all actions
  to be executed when the plugins exits this state are executed. Also plugin
  specific actions also executed by calling the corresponding function of the
  *m_plugin* object. An example action could be updating the plugin DockWigdet
  window title when the plugin leaves the *"Timeout"* state.

###### Dynamic View

**Life Cycle - Startup Sequence**

![Plugin Life Cycle Startup Sequence Diagram](images/system_monitor/dlt_sysmon_startup_sequence.png "Plugin Life Cycle Startup Sequence Diagram")

Each System Monitor plugin shall have an instance of the *QDltPluginLifeCycle*
which is instantiated once the plugin is loaded. As shown in the diagram above,
the plugins are loaded by the MainWindow with the help of the PluginManager when
the DLT viewer is started. The plugin's Life Cycle instance shall run a state
machine to ensure a proper behavior of the plugin. While loading the plugins,
the saved last mode for the plugin is read from the last mode configuration. The
MainWindow then initializes the Life Cycle of each plugin by calling its
*"init"* function. Depending on the last mode the plugin, the Life Cycle's state
machine shall be initialized to the *"enable"* state if the last mode of plugin
was enabled or initialized to the *"disabled"* state if the plugin was disabled
in the previous session of the DLT Viewer. Since the *"enabled"* state is a
composite state, it shall immediately transition to its initial state which is
the *"idle"* state.

**Life Cycle - Trigger Data Collection Sequence**

![Life Cycle - Trigger Data Collection Sequence](images/system_monitor/dlt_sysmon_data_collection_sequence.png "Life Cycle - Trigger Data Collection Sequence")

Data collection can be triggered from the plugin either automatically within the
plugin during startup or by right clicking on the plugin and selecting the menu
option "Start Data Collection". When a user clicks on the "Start Data
Collection" from the menu context a signal is sent to that plugin and the
function *"on_click_menuItem_startDataCollection"* shall be called from the
Plugin's Life Cycle instance. This will send an Injection message "START DATA
COLLECTION" to its Backend Collector and start a timer to wait for the response
from the Backend that the collector is started. Once a response "COLLECT\_OK" is
received from the Backend, the Life Cycle instance shall post a "Data Collection
Started" event to the state machine which shall trigger a transition from the
*"idle"* state to the *"receiving"* state. Assuming no response was received and
the timer expires, then the Life Cycle will trigger a transition of the state
machine from the *"idle"* to the *"timeout"* state.

**Life Cycle - Update Data Presentation Sequence**

![Life Cycle - Update Data Presentation Sequence Diagram](images/system_monitor/dlt_sysmon_data_presentation_sequence.png "Life Cycle - Update Data Presentation Sequence Diagram")

The diagram above depicts the sequence of interactions between the Plugin and
the Backend Collector in order to display requested data to the User. Here it is
assumed that the plugin is in the *"receiving"* state. On entering the
*"receiving"* state a timer is started. As long as there are incoming messages
from the Backend within the interval set for the timer, the messages are
received, processed and displayed to the User. The timer is started whenever a
message indicating the begin of a new data set is received. When the message
indicating the end of data set is received, the timer is stopped.

For plugins displaying static data, a STOP DATA COLLECTION request is sent to
the Backend Collector after displaying the data. The plugin's life cycle then
post a "Data Collection Stopped" event to the state machine and triggers a
transition to the idle state. The following section describes the sequence of
interactions between the user, Frontend and Backend Collector for error handling
when receiving and displaying data to the User. Handling of the error conditions
for the START\_DATA\_COLLECTION request has been described in "Life Cycle -
Trigger Data Collection Sequence".

**Update Data Presentation Sequence in Timeout Case**

The message timeout situation occurs when no message is received or the messages
are delayed while the plugin is in the receiving state and the timer expires
even though the DLT Viewer is online. As depicted in the diagram below, it could
be as a result of message loss or the Backend Collector is not responding. In
this case the plugin will transition from the *"receiving"* state to the
*"timeout"* state. Handling in the *"timeout"* state is shown on the diagram
that follows.

![Life Cycle - Timeout in Update Data Presentation Sequence Diagram](images/system_monitor/dlt_sysmon_data_presentation_sequence_timeout.png "Life Cycle - Timeout in Update Data Presentation Sequence Diagram")

#### System Monitor plugin interaction

The user can interact with the System Monitor through the Menu Context and the
Central Control Panel. A proper functioning interaction is made possible by the
System Monitor Life Cycle described in the previous section.

##### System Monitor plugin specific context menu

Each System Monitor plugin might have unique control and configuration options;
therefore a specific context menu is created within each plugin. With this
approach all plugin specific implementations are encapsulated within the plugin.
Whenever a plugin is selected (right click) by a user a customized context menu
is created and displayed. Following diagram shows the context menu creation.

![Context Menu Creation](images/system_monitor/dlt_sysmon_ct_menu_creation.png "Context Menu Creation")

It is also possible to select more than one plugin and right click to execute an
action. When multiple plugins are selected from then menu context, then it is
possible to execute the following actions for all selected plugins *"Enable"*,
*"Disable"*, *"Start Data Collection"* and *"Stop Data Collection"*. However,
the actions are only executed when the following conditions are fulfilled. If no
system monitor plugin is currently in the Scoll, Replay\_Active or Replay Mode
then all options can be executed for plugins not in the *"incompatible"* state.
If any plugin is in the *"incompatible"*, then only the *"Enable"* and
*"Disable"* options are displayed to the user.

#### System Monitor Control Panel

In addition to controlling the plugins from the context menu, a central control
panel is provided as part of the DLT Viewer's MainWindow to control all plugins
at the same time. The control panel provides options to enable and disable all
plugins, control the Backend (Start Data Collection, Stop Data Collection and
update collection interval) and playback of collected data stored at Frontend.

![System Monitor Control Panel Class Diagram](images/system_monitor/dlt_sysmon_ctrl_panel_class.png "System Monitor Control Panel Class Diagram")

The class diagram above gives an overview of the System Monitor Control Panel.
The MainWindow's GUI is extended by the objects listed below to control the
System Monitor plugins. In order to access these objects for the System Monitor
plugins a class *SystemMonitorControl* is defined which provides access to these
objects from the plugins from the MainWindow. Therefore the MainWindow shall
create a single instance of this class whose objects point to the GUI objects of
the MainWindow's System Monitor Control Panel user interface. For harmonizing
the handling of the control panel objects, a SystemMonitorControlPanel class is
defined which implements the control of these objects for all plugin alike. Each
plugin shall create an instance of the *SystemMonitorControlPanel* class in
order to access, deactivate and activate these objects depending on the playback
mode of the plugins. A list of all objects on the control panel is given below:
- *ScrollBar*: Provides a possibility for the user to scroll back and forth
  within the received/stored collected data.
- *LiveAndReplayButton*: Indicates the current playback mode of the plugin.
  Different supported playback modes are defined in section
  [DLT Viewer Plugin Interfaces](#dlt-viewer-plugin-interfaces).
    - When in the *"Live"* mode (data is received and displayed at the Frontend)
      the icon ![Live Button](images/system_monitor/dlt_sysmon_icon_live.png "Live Button")
      shall be displayed on the button.
    - When the scrollbar is moved from initial position, the icon
      ![Scroll Mode](images/system_monitor/dlt_sysmon_icon_scroll.png "Scroll Mode")
      shall be displayed indicating that the plugins are in the *"Scroll"* mode.
      If clicked when plugins are in the *"Scroll"* mode, the plugins shall
      start a replay of data from the current scroll position to the timestamp
      when the live playback was interrupted. Once playback of data is started
      the icon ![ReplayActive Mode](images/system_monitor/dlt_sysmon_icon_pause.png "ReplayActive Mode")
      shall be displayed indicating the plugins are in the *"ReplayActive"*
      mode and the playback can be paused.
    - When plugins are in the *"ReplayActive"* and the button is clicked, the
      playback of data shall be paused and the icon
      ![Scroll Mode](images/system_monitor/dlt_sysmon_icon_scroll.png "Scroll Mode")
      displayed to enable user to resume the playback.
- *BackToLive Button*: When clicked all plugins shall switch back to the
  *"Live"* mode stopping the replay of collected data if data was being
  replayed. This button shall be identified by the icon
  ![BackToLive Button](images/system_monitor/dlt_sysmon_icon_backtolive.png "BackToLive Button").
- *JumpToTimeButton*: With the help of this button identified by the icon
  ![JumpToTime Button](images/system_monitor/dlt_sysmon_icon_jumptotime.png "JumpToTime Button"),
  the user can request for data from a specific timestamp position. This is only
  possible *"Scroll"* or *"Replay"* mode and the time must be given by the user
  in the provided text field. For plugins with graphical data presentation, the
  data within the range requested timestamp - 30 seconds to requested timestamp
  + 30seconds shall be displayed.
- *MoveToBeginButton*: When clicked all plugins shall start the replay of data
  from the beginning of the collected data. This button shall be identified by
  the icon ![MoveToBegin Button](images/system_monitor/dlt_sysmon_icon_movetobegin.png "MoveToBegin Button").
- *EnableAllButton*: Buttton to enable all plugins.
- *DisableAllButton*: Button to disable all plugins
- *StartDCButton*: Button to start data collection for all Backend Collectors.
- *StopDCButton*: Button to stop data collection for all Backend Collectors.
- *EditIntervallButton*: For a proper or synchronized playback of all plugins,
  it is recommended to collect data for all plugins at the same interval.
  Therefore this button is provided to set the interval for all plugins.
- *SpeedSlider*: The speed slider provides the user the possibility to alter the
  speed at which the collected data is replayed. The replay of data can be done
  at faster speed to the speed at which data was played while collected by
  moving the slider.
- *ActualTimeField*: A text field indicating the actual timestamp of the
  displayed data. It can also be used by the user to request the display of a
  data set. Time stamp of the requested data is given in to this text field.
  Depending on the different playback modes of the plugins some of these control
  objects shall be deactivated to prevent unwanted usage by the users.

#### System Monitor Data Storage and Replay

This section describes the detail extension of the DLT Viewer and System Monitor
Frontend for the storage and replay of System Monitor. The System Monitor
feature is meant to monitor the behavior of the target system with respect to
CPU usage, network transactions, memory usage etc. over a period of time.
However, the data is displayed on the fly, but to be able to analyze suspicious
behavior of the running system, the data collected must be stored and replayed.

The DLT Viewer stores received data in a DLT File and this has some drawbacks
when logging over a very long period of time. These drawbacks can be summarized
as listed below:
- The total size of the DLT Log file easily grows up and may exceed the
  available memory for storing when the target system generates huge amounts of
  logs.
- All DLT Messages are saved in the single set of files and the indexing is
  based on the entire DLT messages and not on the fields. Therefore searching
  logs for based timestamp or payload information may be impact the performance.
- In the current implementation filtering based on timestamp information is not
  supported, there is also no mapping between timestamps and the saved indexes
  therefore there would be no possibility for better analysis of suspicious
  target system behavior by scrolling back / forth.
- In the current implementation every received DLT message is passed to all
  enabled plugins and processed within the thread of the main window. This may
  have an impact on the performance of the system monitor plugins when replaying
  the collected data. Based on the reasons given above, a database shall be
  introduced as additional data storage for System Monitor data. From the
  analysis documented in the XXXXX, the SqLite DB was selected since this is the
  most cost effective solution as there is no need for a prior installation of a
  DB server.

##### Structural View

The class diagram below gives an overview of the Frontend with respect to the
data storage and replay features. Details of both features are explained in the
subsections that follow.

![Class Diagram - Data Storage and Replay](images/system_monitor/dlt_sysmon_data_storage_replay.png "Class Diagram - Data Storage and Replay")

###### Data Storage

As shown in above diagram, a new class is introduced *"QDltDBManager"* which
uses the QSqlDatabase and QSqlQuery libraries to provide database related
operations for storing, manipulating and retrieving data to and from the
database.

The attributes and operations of this class are defined below:
- **Attributes**:
    - *m_dltDB*: This is the database handle which stores all information
      related to the Database connection. The database connection is opened when
      this class is instantiated. Only one instance of this class shall be
      created and the handle shall be passed to other classes which need to
      access the database.
    - *m_dbQuery*: QSqlQuery variable which provides a means for executing and
      manipulating SQL statements.
    - *m_lastDBIndex*: returns the last created database index.
- **Operations**:
    - *createLogTable(QString)*: Creates a table in the database. The context ID
      of each plugin Data Collector is passed as argument to create a separate
      table for each plugin. This approach provides a better handling of the
      stored data when being replayed from the database in that each plugin's
      workerObject shall only retrieve data to be processed by the plugin;
      thereby avoiding the unnecessary overhead in filtering messages at the
      plugin before being processed.
    - *prepareInsertStatement(QString)*: This will prepare the SQL statement to
      insert logs into the database. This enhances the performance of the
      database access.
    - *insertMsgToDB(QString,QDltMsg&)*: inserts a DLT log message into the
      database. The table name and reference to the log message are required as
      input parameters.
    - *queryMsgDBRecord(Qstring, int, QDltMsg&)*: Queries the database table for
      a record with the unique index. The table name and index are required as
      input parameters while a reference to a *QDltMsg* is passed as output
      parameter. The retrieved *QSqlrecord* shall be reconstructed to a
      *QDltMsg*.
    - *constructDltMsg(QSqlQuery&,QDltMsg&)*: reconstructs the *QDltMsg* from a
      *QSqlQuery* vaiable which stored records read from the database. The
      record at the current cursor of the query object shall be reconstructed.
    - *getNewMsgSample*: retrieves a data record having the time stamp specified
      via the 3rd parameter.
    - *getNewMsgSampleInt(QSqlQuery, double, double)*: retrieves a set of data
      between the time stamp interval specified via the 2nd and 3rd parameters .
    - *getDBHandle*: returns the database handle. This stores the connection
      related information and status of the database.

###### Data Replay
For the replay of stored data two new classes *"PluginDataPlayBackEngine"* and
*"PluginDataReplayWorker"* are introduced. The *PluginDataPlayBackEngine* shall
manage all playback, scroll and user control features triggered from the Control
Panel while the *PluginDataReplayWorker* shall serve as a "Worker" object for
executing different requests from the *PluginDataPlayBackEngine*. Each System
Monitor Plugin shall have an instance of the *PluginDataPlayBackEngine* which
shall also have an instance of the *PluginDataReplayWorker*. The
*PluginDataReplayWorker* shall run within the context of a separate thread
during playback to avoid too much load on the MainWindow's Thread; as this shall
still be receiving data from the Backend Collectors and storing to the database.
Qt infrastructure provides the possibility to change the thread affinity for
created Objects thus making possible for the *PluginDataReplayWorker* object of
the *PluginDataPlayBackEngine* to run in a separate thread. The details of these
classes are described below:

**PluginDataReplayWorker**
- **Attributes**:
    - *m_dltDBMgr*:  This is a pointer to the address of database handle
      created by the MainWindow.
    - *m_dbQuery*: QSqlQuery variable which provides a means for executing and
      manipulating SQL statements.
    - *m_workerThread*: Points to the workerThread created by the MainWindow
      object. Used by all instances of this class to change its thread affinity.
    - *m_replayTimer*: An instance of a timer object used to set at the
      interval at which a dataset is sent to the plugin for procession and
      representation. When this timer signals a timeout, a data set is read from
      the QSqlQuery and sent to the plugin for procession.
    - *m_WorkerID*: the PluginDataReplayWorker instance for each plugin shall
      be identified by a unique Identifier. This *m\_WorkerID* is also used by
      the instances to know which from which database table to query and
      manipulate data.
    - *m_graphBufferSize*: This specifies the maximum size of data in seconds
      which can to be displayed to the user. This is needed when switching from
      the *"ReplayActive"* or *"ReplayPaused"* or *"Scroll"* mode to the
      *"Live"* mode.
    - *m_stopped*: When set to "1", it indicates that the worker has been
      stopped from replaying the stored data. This has nothing to do with the
      WorkerThread. The workerThread shall be started by the first instance of
      *PluginDataReplayWorker* class and only stopped and deleted when the
      MainWindow is closed.
    - *m_playbackSpeed*: this specifies the speed at which the data shall be
      replayed.
    - *m_interval*: the interval at which a data set is sent to the plugin to
      be processed and displayed. The replayTimer shall be started with the
      interval set to (m\_interval/m\_playbackspeed).
- **Operations**:
    - *initDB(QDltDBmanager&, QThread&)*: pass the reference of the database
      handle needed to execute database related operations from
      *PluginDataReplayWorker*. The workerThread is also passed as reference to
      enable the thread affinity of this object to be changed. Each
      *PluginDataReplayWorker* instance shall run within the context of the
      workerThread.
    - *getWorkerThread()*: returns the pointer to the workerThread.
    - *isWorkerBusy()*: Returns true if the worker is currently busy retrieving
      and sending data to the plugin for presentation.
    - *startElapsedTimer()*: Start timing the duration since the *"Live"* mode
      was interrupted.
    - *getElapsedTime()*: Returns the time elapsed since the timer was started.
      This value is useful for updating the graph with the most recent data
      before switching back to *"Live"* mode.
    - *hdlBufferSwitchedSignal(QString, int)*: This will signal the plugin that
      all data read from the database has been sent for presentation. Each
      plugin will be signaled only be its instance of the
      *PluginDataReplayWorker*. The first input parameterof type  QString
      specifies which function call shall be called internally to execute the
      signal. The value of the input parameter shall be the workerID which is
      unique for each *PluginDataReplayWorker* of each plugin. Depending on the
      mode which shall be indicated by the required input parameter, the plugin
      shall switch to the appropriate mode once all received data are processed.
      A buffer switch shall be signal at the end of a replay request or when
      switching back to *"Live"* mode.  In case of switching back to *"Live"*
      mode, data within timestamps X and Y shall be retrieved and presented to
      the user before displaying *"Live"* data.
        - *X*: represents the startTime which is the last displayed timestamp
          value in previous *"Live"* mode + elapsed time (duration of replay or
          scroll) - specified buffersize in seconds.
        - *Y*: represents the endTime which is the last displayed timestamp
          value in previous *"Live"* mode + elapsed time (duration of replay or
          scroll).
    - *hdlProcessMsgSignal(QString)*: This will signal the plugin that data is
      available for presentation. Each plugin will be signaled only be its
      instance of the *PluginDataReplayWorker*. The first input parameter of
      type QString specifies which function shall be called internally to send
      the signal. The value of the input parameter shall be the workerID which
      is unique for each *PluginDataReplayWorker* of each plugin.
    - *setGraphBufferSize*: sets the maximum size of data in seconds which can
      be displayed to the user.
    - *setNumMsgPerDataSet*: sets the number of messages contained in the
      dataset. This is useful to ensure that playback of data is done in the
      similar way as presenting live data. This value is determined and set by
      the plugin in the *"Live"* mode and used by each plugin's
      *PluginDataReplayWorker* instance to read records from the QSqlQuery and
      sent to the plugin when the replay timer signals a timeout. At every
      timeout the number of messages per data set shall be sent to the plugin.
    - *getNumMsgPerDataSet*: gets the number of messages contained in the
      dataset.
    - *replayGraph(double, double, int, int)*: called when a signal is received
      requesting the replay of data. The input parameters start time; end time,
      playback speed and the update interval are required.
    - *stopReplaying()*: This function is called when a request to stop the
      playback of data.
    - *setNextSample()*: is called within the timeout handle function of the
      replayTimer. When called a dataset is read from the QSqlQuery and sent to
      the corresponding plugin

**PluginDataPlayBackEngine**

- **Attributes**:
    - *m_pluginLifeCycle*: Stores the pointer to the LifeCycle instance of its
      plugin. This to get the current state of the plugin which is needed to
      ensure proper implementation of the playback engine.
    - *m_worker*: An instance of the plugin data replay worker which handles
      the replaying of data triggered by the playback engine when the user
      executes an action from the system control panel.
    - *m_firstTimeStamp*: This stores the timestamp of the first message
      received processed by a System Monitor plugin in Live mode.
    - *m_lastTimeStamp*: This stores the timestamp of the last message received
      processed by a System Monitor plugin in Live mode.
    - *m_ctrlPanel*: Stores the address of the SystemMonitorControlPanel
      object. This is needed to access the control buttons to get information
      needed during playback.
- **Operations**
    - *initDBMgrAndWorkerThread(QDltDBManager &dltDbMgr, QThread &workerThread,
      QString ctxID)*: Pass the reference of the database manager, the worker
      thread and System Monitor Plugin context ID to the
      *PluginDataReplayWorker* instance.
    - *initCtrlItf(SystemMonitorControl &ctrlItf)*: Pass the reference of the
      *SystemMonitorControl* interface to the playback engine.
    - *getPlayBackMode()*: returns the current playback mode of the plugin's
      playback engine. Defined playback modes are listed in
      [DLT Viewer Plugin Interfaces](#dlt-viewer-plugin-interfaces).
    - *getPrevPlayBackMode()*: Returns the previous playback mode of the
      plugin's playback engine.
    - *updatePlayBackMode(PluginPlayBackMode mode)*: Update the playback mode of
      the playback engine.
    - *on_click_backToLiveButton(bool flag)*: Implements generic or plugin
      common actions for switching from Scroll, ReplayActive or ReplayPause mode
      to the Live mode. Plugin specific actions are implemented in the
      respective plugins.
    - *on_click_moveToBeginButton(bool flag)*: Implements generic actions
      (common for all plugins) for replaying of the collected data the beginning
      (when the Data Collector started collecting data). Plugin specific actions
      are implemented in the respective plugins.
    - *on_click_liveAndReplayButton(bool flag)*: Implements generic actions
      (common for all plugins) when the Live and Replay button is clicked.
    - *on_speed_slider_valueChanged(int currentPos)*: Implements generic
      actions (common for all plugins) when the value of the speed slider is
      changed. This is used to set or alter the speed at which the stored data
      is replayed.
    - *on_click_JumpToPosButton(bool flag)*: Implements generic actions when
      user request for data of a specific timestamp by clicking on the
      JumpToTime Button form the control panel. Plugin specific actions are
      implemented in the respective plugins.
    - *handle_scrollBar_sliderMoved(int currentPos)*: Implements generic
      actions (common to all plugins) to be executed when value of the scrollbar
      of the control panel is changed.
    - *handle_scrollBar_sliderPressed()*: Implements generic actions (common
      to all plugins) to be executed when the scrollbar is pressed.
    - *handle_scrollBar_sliderReleased()*: Implements generic actions (common
      to all plugins) to be executed when the scrollbar is released.
    - *handle_scrollBar_valueChanged(int currentPos)*: Implements generic
      actions (common to all plugins) to be executed when the scrollbar's
      current position is changed.
    - *triggerReplayData(int startTime, int endTime)*: Implements generic
      actions (common to all plugins) to be executed when a trigger is to be
      sent to the *PluginDataReplayWorker* instance of the playback engine. The
      startTime and endTime parameters specify the range within which data
      should be replayed or queried from the database.
    - *startDataPlayback(double startTS, double endTS, int speed, int rate)*:
      signals the *PluginDataReplayWorker* instance to start the job of
      replaying the data. The data start timestamp, end timestamp, the playback
      speed and playback rate are given as parameters.
    - *startPlotTimer(int speed)*: Send a signal to the *PluginDataReplayWorker*
      to set the speed at which data will be replayed. This is also used to
      alter the playback speed in case the playback is already started.
    - *queryNewDataBuffer(QSqlQuery &dataQuery)*: Query Data from the database
      during scrolling of graphical plugins incase data is not present in the
      current buffer.
    - *setBufferRefilled(bool value)*: Sets the flag if the second buffer for
      graphical plugins has been filled with data.
    - *switchBuffer(void)*: switch between playback buffers when scrolling
      graphical plugins.
    - *queryDataAtTimeStamp(QSqlQuery &dataQuery,double curTimeStamp)*: Query
      the database for the data record having the specified timestamp value in
      the parameter curTimeStamp.
    - *isTimeStampDataInBuffer(double curTimeStamp)*: Checks if the data of the
      specified timestamp is present in the current playback buffer.

##### Dynamic View

For a better understanding of the data storage and replay feature different
sequences are explained.

###### Data Storage and Replay Startup

![Sequence Diagram - Data Storage and Replay Startup](images/system_monitor/dlt_sysmon_data_storage_replay_sequence.png "Sequence Diagram - Data Storage and Replay Startup")

During startup of the DLT Viewer, the MainWindow class shall create a new
instance of the QDltDBManager and a QThread (WorkerThread). While loading each
System Monitor plugin into the DLT Viewer, the MainWindow shall call the
*initDB* function of each System Monitor plugin and pass the reference of the
QDltDBManager instance and the WorkerThread as arguments. These references are
used to initialize member attributes of the *PluginDataReplayWorker* instance
instantiated by each plugin when loaded. The worker instance mainly runs within
the context of the WorkerThread to avoid overloading the MainWindow's thread
which shall continuously receive data from the Backend Collectors and store this
to the database. It must be noted here that the update of the GUI shall mainly
be done by the MainWindow within its thread context.

###### Storing Data to Database

The diagram below explains the interaction between objects of classes to store
data to the database.

![Sequence Diagram - Storing Data to Database](images/system_monitor/dlt_sysmon_str_data_db_sequence.png "Sequence Diagram - Storing Data to Database")

###### Replaying Data from Database

For a better understanding of the sequence or interaction of the classes in
order to replay of data from the database, the sequence diagram is split into
two diagrams; the first shows the sequence from when the button is clicked by
the user to when the plugin's PlayBackEngine triggers its PluginDataReplayWorker
instance to start replaying data. The second sequence diagram then explains the
actions executed when the trigger is received at the PluginDataReplayWorker
instance.

![Sequence Diagram Data Replay Triggered](images/system_monitor/dlt_sysmon_data_replay_sequence.png "Sequence Diagram Data Replay Triggered")
![Sequence Diagram Replay Data](images/system_monitor/dlt_sysmon_replay_data_sequence.png "Sequence Diagram Replay Data")

###### Scrolling Graphical Plugins from Database

With the help of the provided APIs it is possible to scroll within the data
buffer of a plot area of a graph, however because the size of the buffer may be
limited scrolling beyond this buffer is not possible (no data (curve) is
presented). For scrolling beyond the available buffer data a double buffering
concept is introduced.

### System Monitor Backend

On target, the System Monitor consists of a single DLT user application. This
application will load different data collectors. Data collectors are implemented
as shared libraries to be able to deploy different sets of collectors to certain
Hardware. This approach allows an easy extension of the System Monitors
functionality.

#### Configuration

The System Monitor configuration file has the INI file format. The following
options can be configured:

```
[General]
# DLT application name (max 4 chars)
ApplicationName=SYMO
# DLT main application context name (max 4 chars)
ContextName=MAIN
# start data collection (on demand - wait for trigger from Frontend, on startup)
StartDataAquisition=OnDemand
# update interval (in ms), can be overwritten by each data collector
UpdateInterval=1000

# one configuration per data collector
[DataCollector1]
# name of the data collector, expected library name is lib<Name>.so (not case sensitive)
Name=Example
# flag to enabled it on startup (0 or 1)
Enable=1
# used context name
ContextName=SMC1
# Injection Service IDs
InjectionServiceIDs=4096
# update interval (in ms)
UpdateInterval=2000
```

#### Structural View

As shown in diagram below, the System Monitor backend application consists of a
main application (System Monitor) and one or more data collectors
(DataCollector), implemented as shared libraries.

![System Monitor backend](images/system_monitor/dlt_sysmon_backend.png "System Monitor backend")

The System Monitor is able to control data collectors. This includes
initialization, start, stop and cleanup of all or a specific data collector.
There are two types of data collectors namely:
- **Periodic data collectors**: Periodic data collectors read data that change
  over the time. This data might be CPU load, IO load, processes etc.
- **Static data collectors**: Static data collectors read data that does not
  change, like configuration and release information files, CPU architecture
  information etc.

##### Data Collector Interface

Each data collector has to implement the interface as class description
*DataCollector*. A data collector has to implement the functions
*init(DataCollector \*)*, *collect(DataCollector \*)*, and
*cleanup(DataCollector \*)*. The *init(DataCollector \*)* function is used to
setup internal data structures. These data structures are private to the
*DataCollector* and must not be modified by the System Monitor. They are
therefore stored within the *DataCollector* and cleaned inside the
*cleanup(DataCollector \*)* function. The *collect(DataCollector \*)* function
is used as the data collectors main function (thread function). In case of a
periodic data collector, this function has to contain a loop for collecting the
data. A static data collector can read the needed information, forward them to
the frontend and exit afterwards.

#### Dynamic View

##### System Monitor initialization

Following diagram shows the startup of the System Monitor backend. First of all,
the System Monitor backend reads its configuration file and registers itself at
the DLT daemon. Afterwards, it loads all data collectors and calls their
initialization function. In the figure below, the startup behavior *"OnDemand"*
is shown. The System Monitor backend will wait for a trigger (injection message)
before calling the *collect(DataCollector \*)* function of each data collector
to collect data.

![System Monitor backend initialization](images/system_monitor/dlt_sysmon_backend_init.png "System Monitor backend initialization")

##### System Monitor remote control

The user shall be able to control the system using DLT's injection message
mechanism. The following table contains control messages that are to be
supported.

Command  | ServiceID | Parameter | Description
----- | ---- | ----- | -----
START\_DATA\_ACQUISITION | 0x2000 | - | If received, the complete data acquisition shall be initiated
STOP\_DATA\_ACQUISITION | 0x2001 | - | If received, the complete data acquisition shall be stopped
START\_DATA\_COLLECTOR | 0x2002 | Name | Start a data collector, identified by its name
STOP\_DATA\_COLLECTOR | 0x2003 | Name | Stop a data collector, identified by its name
SEND\_COLLECTOR\_DETAILS | 0x2004 | - | Sends the number of collectors available and its information
GET\_VERSION | 0x1001 | - | Receive the backend’s version

##### Periodic data collector

After starting the data collector, it will run as a separate thread in an
endless loop within which it collects, prepares and sends data to its
corresponding data receiver. Preparing data for sending, if needed, should be
done as little as possible, as much as needed. Post-processing of the data should
be done on the host side to save CPU time on the target. The user should have
the possibility to interact with the data collector; therefore, each data
collector can register injection message callbacks.

![Periodic Data Collector Data Gathering](images/system_monitor/dlt_sysmon_periodic_data_collector.png "Periodic Data Collector Data Gathering")

##### Static data collector

In contrast to the Periodic data collector, the static data collector gathers
static data. Therefore the *collect(DataCollector \*)* is an ordinary function
call that returns after data has been send to its corresponding date presenter.
However it should be possible for the user to interact with static data
collectors via injection messages. This can be done by registering injection
message callbacks in the corresponding DLT context.

### Communication

#### Message format

The message format is defined as follows:

```
DLT Header; Content / Synchronization
```

#### Protocol

Because it might be possible that certain information might exceed a single DLT
message, synchronization messages have to be sent to allow a receiver inside the
DLT Viewer to understand where new information starts and ends. So before
sending information, the sender has to send a start message to signal a new
bunch of information. This **\<BEG\>** message should look as below:

```
DLT_LOG(my_ctx, DLT_LOG_INFO, DLT_STRING("BEG"), DLT_UINT32(msg_id));
```

After sending information, the sender has to send another message to signal that
this bunch of information is finished. This **\<END\>** message should look as
below:

```
DLT_LOG(my_ctx, DLT_LOG_INFO, DLT_STRING("END") DLT_UINT32(msg_id));
```

By sending synchronization messages, the receiver side is able to understand and
react on incoming data. E.g. when data is received before a **\<BEG\>** message is
sent, the receiver should ignore that data and inform the user about potentially
lost data. A gap in the message identifier also indicates lost messages.

#### Host to Target communication

To send commands from host to target, the already available injection message
mechanism is used.

## Data acquisition modules

### ADIT Product information

The ADIT product information module gathers product specific information of the
target system.

#### ADIT Product data collection

Each ADIT product comes with a file (*/etc/issue*) that contains information
specifying the product. It consists of information about
- **ADIT release tag**: Weekly build release tag, e.g. *inte_r3_e45*
- **ADIT product name**: Name of the product, e.g. *mgc-imx6-arm*
- **Distribution**: Information about the Mentor distribution,
  e.g. *MGC_20140501 spring-2014-05*
- **Hotfix**: Information about a hotfix release,
  e.g. *E22-G3-MC0_HF371_post_build_01*
- **Architecture**: Information about target architecture,
  e.g. *mx6q - cortexa9-vfp-neon*

Since this is static data, it is enough to send this data only once, either on
startup or on request. The data will be sent in one DLT message containing all
information:

```
DLT_LOG(ctx, DLT_LOG_INFO, DLT_STRING(tag), DLT_STRING(name),
        DLT_STRING(distro), DLT_STRING(hotfix), DLT_STRING(arch));
```

#### ADIT Product data presentation
The ADIT Product information is presented in an Info Box as shown in figure
below.

![ADIT Product Information](images/system_monitor/dlt_sysmon_product_info.png "ADIT Product Information")

### CPU history

The CPU history module gathers information about the current load of all CPU
cores in the system and sends this information to the System Monitor Frontend.
At the Frontend, the received information is presented to the user in form of
history graphs.

#### CPU data collection

The CPU data collector should read the proc file system and send the CPU usage
details as dlt log messages. The collector should read the */proc/stat* file and
store only the CPU usage info into the local structure. The collector thread
should send the read information periodically with the interval specified in the
configuration file.

![CPU Collector Class](images/system_monitor/dlt_sysmon_cpu_collector_class.png "CPU Collector Class")

The data sent should be as follows:

For total CPU

```
DLT_LOG(cpu_context, DLT_LOG_INFO,
                     DLT_STRING("CPU"),
                     DLT_UINT64(data.user_mode),
                     DLT_UINT64(data.nice),
                     DLT_UINT64(data.system_mode),
                     DLT_UINT64(data.idle_time),
                     DLT_UINT64(data.iowait),
                     DLT_UINT64(data.irq),
                     DLT_UINT64(data.softirq),
                     DLT_UINT64(data.steal),
                     DLT_UINT64(data.guest),
                     DLT_UINT64(data.guest_nice));
```

For individual cores, the string CPU should be suffixed with core number.

#### CPU data presentation

The CPU usage information should be presented to user in graph format as below.
The CPU usage for all the available cores/cpu should be displayed in the same
graph plot. The user should be able to select the CPU which he wants to monitor
by selecting the corresponding legend on the right of the graph plot. The plugin
should support fixed scaling for the graph and user should be able to select
multiple CPUs at a time.

![CPU History Plugin GUI](images/system_monitor/dlt_sysmon_cpu_history_gui.png "CPU History Plugin GUI")

The CPU History Plugin class association is as follows

![CPU History Plugin Class](images/system_monitor/dlt_sysmon_cpu_history_class.png "CPU History Plugin Class")

The CPU History Plugin interaction is as follows

![CPU History Plugin Interaction](images/system_monitor/dlt_sysmon_cpu_history_interaction.png "CPU History Plugin Interaction")

### File System Information

The File system module gathers information about the list of all partitions
information in the system and sends this information to the System Monitor
Frontend. At the Frontend, the received information is presented to the user in
form of a table.

#### File system data collection

The FS data collector should read the output of *df -h* command and send the
partition related information as DLT logs. The collector should read the output
of *df -h* command and store the partition info into the local structure. The
collector thread should send the read information periodically with the interval
specified in the configuration file. The output data of df -h command is as
follows:

```
root@gr-mrb-64:~# df -h
Filesystem                Size      Used Available Use% Mounted on
192.168.2.11:/export/target/qnx/h26/RFS1
                        496.0G    385.5G     85.3G  82% /
devtmpfs                496.9M     56.0K    496.9M   0% /dev
tmpfs                   498.5M         0    498.5M   0% /dev/shm
tmpfs                   498.5M      1.2M    497.3M   0% /run
tmpfs                   498.5M         0    498.5M   0% /sys/fs/cgroup
tmpfs                   498.5M         0    498.5M   0% /var/volatile
tmpfs                   498.5M         0    498.5M   0% /media
/dev/vda5               239.9M      2.1M    221.0M   1% /var/ADIT/persistent
```

The data collector will tokenize these output and send each and every token as
an argument in DLT\_LOG. The data is logged as follows:

```
DLT_LOG(fs_context, DLT_LOG_INFO,
                    DLT_STRING(fields[0]),
                    DLT_STRING(fields[1]),
                    DLT_STRING(fields[2]),
                    DLT_STRING(fields[3]),
                    DLT_STRING(fields[4]),
                    DLT_STRING(fields[5]));
```

#### File system data presentation

The File System information should be presented to user in table format as
below. The list of mounted file systems and its information should be displayed
in table. The plugin should support sorting for table on all the columns. The
data in the table should be refreshed only when there is a change in the
displayed data.

![File System Plugin GUI](images/system_monitor/dlt_sysmon_fs_gui.png "File System Plugin GUI")

The File System plugin class association is as follows:

![File System Plugin Class](images/system_monitor/dlt_sysmon_fs_class.png "File System Plugin Class")

The File system plugin interaction is as follows:

![File System Plugin Interaction](images/system_monitor/dlt_sysmon_fs_interaction.png "File System Plugin Interaction")

### Input and Output History

#### IO data collection

The IO data collector, should read the output of *iostat* command and send the
IO usage details as dlt log. The collector should redirect the iostat output to
a temporary file in a configured path. The file should then be parsed and store
only the io usage info into the local array which should be sent as a LOG to
dlt. The collector thread should send the read information periodically with the
interval specified in the configuration file. The IO collector should send the
usage data in the following format.

The data sent should be as follows:

```
DLT_LOG(io_context, DLT_LOG_INFO,
                    DLT_STRING(fields[DEV_NAME]),
                    DLT_STRING(fields[TPS]),
                    DLT_STRING(fields[KB_READ_SEC]),
                    DLT_STRING(fields[KB_WRITE_SEC]),
                    DLT_STRING(fields[KB_READ]),
                    DLT_STRING(fields[KB_WRITE]));
```

#### IO data presentation

The IO usage information should be presented to user in graph format as below.
The IO read and IO write details should be plotted in two different graphs. The
user should be able to select the IO device which he wants to monitor by
selecting the corresponding legend on the right of the graph plot. The plugin
should support auto scaling feature for the graph and the usage information
should also be displayed as a marker on each plots for the corresponding device.

![IO History Plugin GUI](images/system_monitor/dlt_sysmon_io_gui.png "IO History Plugin GUI")

The IO plugin class association is as follows:

![IO History Plugin Class](images/system_monitor/dlt_sysmon_io_class.png "IO History Plugin Class")

The IO History plugin interaction is as follows:

![IO History Plugin Interaction](images/system_monitor/dlt_sysmon_io_interaction.png "IO History Plugin Interaction")

### Memory History

#### Memory data collection

The Memory data collector, should read the proc file system and send the memory
usage details as dlt log. The collector should read the */proc/meminfo* file
and store only the memory usage info into the local structure. The collector
thread should send the read information periodically with the interval
specified in the configuration file. The Memory collector should store the usage
data in the following format.

The data sent should be as follows:

```
DLT_LOG(mem_context, DLT_LOG_INFO,
                     DLT_STRING(mem_info.mem_total),
                     DLT_STRING(mem_info.mem_free),
                     DLT_STRING(mem_info.swap_total),
                     DLT_STRING(mem_info.swap_free));
```

#### Memory History data presentation

The Memory usage information should be presented to user in graph format as
below. The total memory and swap memory should be plotted in the graph. The user
should be able to select the memory which he wants to monitor by selecting the
corresponding legend on the right of the graph plot. The plugin should support
fixed scaling for the graph and the usage information should also be displayed
as a marker on graph plot.

![Memory History Plugin GUI](images/system_monitor/dlt_sysmon_memory_gui.png "Memory History Plugin GUI")

The Memory history plugin class association is as follows:

![Memory History Plugin Class](images/system_monitor/dlt_sysmon_memory_class.png "Memory History Plugin Class")

The Memory history plugin interaction is as follows:

![Memory History Plugin Interaction](images/system_monitor/dlt_sysmon_memory_interaction.png "Memory History Plugin Interaction")

### Network History

#### Network data collection

The Network data collector should read the proc file system and send the Network
usage details as dlt log. The collector should read the */proc/net/dev* file and
store only the Network usage info into the local structure. The collector thread
should send the read information periodically with the interval specified in the
configuration file. The Network collector should store the usage data in the
following format.

The data sent should be as follows:

```
DLT_LOG(net_context, DLT_LOG_INFO,
                     DLT_STRING(fields[NET_IF]),
                     DLT_STRING(fields[RX_BYTES]),
                     DLT_STRING(fields[RX_PACKETS]),
                     DLT_STRING(fields[RX_ERRORS]),
                     DLT_STRING(fields[RX_DROP]),
                     DLT_STRING(fields[RX_FIFO]),
                     DLT_STRING(fields[RX_FRAME]),
                     DLT_STRING(fields[RX_COMPRESSED]),
                     DLT_STRING(fields[RX_MULTICAST]),
                     DLT_STRING(fields[TX_BYTES]),
                     DLT_STRING(fields[TX_PACKETS]),
                     DLT_STRING(fields[TX_ERRORS]),
                     DLT_STRING(fields[TX_DROP]),
                     DLT_STRING(fields[TX_FIFO]),
                     DLT_STRING(fields[TX_COLLS]),
                     DLT_STRING(fields[TX_CARRIER]),
                     DLT_STRING(fields[TX_COMPRESSED]));
```

#### Network data presentation

The Network usage information should be presented to user in graph format as
below. The TCP receive and transmit details should be plotted in two different
graphs. The user should be able to select the network device which he wants to
monitor by selecting the corresponding legend on the right of the graph plot.
The plugin should support auto scaling feature for the graph and the usage
information should also be displayed as a marker on each plots for the
corresponding device.

![Network History Plugin GUI](images/system_monitor/dlt_sysmon_network_data_presentation_gui.png "Network History Plugin GUI")

The Network History plugin class association is as follows:

![Network History Plugin Class](images/system_monitor/dlt_sysmon_network_data_presentation_class.png "Network History Plugin Class")

The Network history plugin interaction is as follows:

![Network History Plugin Interaction](images/system_monitor/dlt_sysmon_network_data_presentation_interaction.png "Network History Plugin Interaction")

### Process Information

#### Process data collection

The Process data collector should read the output of *ps* command and send the
process related information as dlt log. The collector should read the output of
*"ps -e -o %s -o user,stat,vsz,rss,vsz,sz,rss,%s,cpu,etime,ni,pid,label:5,%s,wchan:45,f,pri,ppid,cmd"*
command and store the process related info into the local structure. The
collector thread should send the read information periodically with the interval
specified in the configuration file. The output data of *ps* command is as
follows [with user defined options]:

![Output result of ps command](images/system_monitor/dlt_sysmon_process_ps.png "Output result of ps command")

The data collector will tokenize these output and send each and every token as
an argument in DLT\_LOG. The data is logged as follows:

```
DLT_LOG(ps_context, DLT_LOG_INFO,
                    DLT_STRING(fields[TP_PID]),
                    DLT_STRING(fields[TP_USER]),
                    DLT_STRING(fields[TP_PRIORITY]),
                    DLT_STRING(fields[TP_NICE]),
                    DLT_STRING(fields[TP_VMEM]),
                    DLT_STRING(fields[TP_RMEM]),
                    DLT_STRING(fields[TP_SMEM]),
                    DLT_STRING(fields[TP_STATE]),
                    DLT_STRING(fields[TP_PCPU]),
                    DLT_STRING(fields[TP_MEMORY]),
                    DLT_STRING(fields[TP_TIME]),
                    DLT_STRING(fields[TP_PROC_NAME]));
```

#### Process data presentation

![Process Data Presentation GUI](images/system_monitor/dlt_sysmon_process_gui.png "Process Data Presentation GUI")

Class Association Diagram:

![Process Data Presentation Class](images/system_monitor/dlt_sysmon_process_class.png "Process Data Presentation Class")

Factory Design for ProcessMonitor Plugin:

![ProcessMonitor Plugin - Factory Design](images/system_monitor/dlt_sysmon_process_design.png "ProcessMonitor Plugin - Factory Design")

Interaction for ProcessMonitor Plugin:

![Process Monitor Plugin Interaction](images/system_monitor/dlt_sysmon_process_interaction.png "Process Monitor Plugin Interaction")

Sequence Diagram for Process Monitor Plugin:

![ProcessMonitor Plugin Sequence Diagram](images/system_monitor/dlt_sysmon_process_sequence.png "ProcessMonitor Plugin Sequence Diagram")

Update Table Data for Process Monitor Plugin:

![ProcessMonitor Plugin - Update Table Data](images/system_monitor/dlt_sysmon_process_update_table.png "ProcessMonitor Plugin - Update Table Data")

## Graphical User Interface

This section presents and describes the Graphical User Interface of the System
Monitor Frontend and provides information on how the different features can be
used by the user. As mentioned in section 10.2.2.1 all System Monitor plugins
are loaded in the SystemMonitor MainWindow of the DLT Viewer and listed in the
SystemMonitor tab pane of the project window as can be seen on in the screen
shot below.

![System Monitor Main Window and Plugin Tab](images/system_monitor/dlt_sysmon_main_window.png "System Monitor Main Window and Plugin Tab")

Each plugin is loaded as a Qt DockWidget object and by calling the
tabifyDockWidget function of the SystemMonitor MainWindow. Every newly added
dock widget is moved on top of lastly added dock widget, creating a tabbed
docked area. To view a plugin presentation the corresponding tab having the
plugin name is selected.

### User Control

#### Via Context Menu Options

Once the DLT Viewer is connected, a "Start Data Collection" request shall be
triggered for the Backend to start collecting data. It is possible to control a
single plugin, its Backend Collector or multiple plugins and multiple Backend
Collectors at the time. This is done by selecting the plugin(s) and right
clicking to select the provided context menu options. The provided context menu
options depend on the current state of the plugin's Life Cycle and the selected
plugin as shown below:

##### Single Plugin Selection

If the plugin is enabled it can be in the *"idle"*, *"Receiving"*, *"TimeOut"*
or *"incompatible"* state.

**Idle**:

- *Disable*: Clicking on this will disable the plugin.
- *Start Data Collection*: Selecting this will send a trigger for the
  corresponding Backend Collector to start collecting data.
- *Edit Plugin*: Update the interval at which data is collector for the selected
  plugin.
- *Plugin Specific Entries*: Options which are specfic to the selected plugin.

![Plugin Context Menu Entry - Idle State](images/system_monitor/dlt_sysmon_plugin_idle.png "Plugin Context Menu Entry - Idle State")

**Receiving / Timeout State**:

![Plugin Context Menu Entry - Receiving and Timeout State](images/system_monitor/dlt_sysmon_plugin_receiving_timeout.png "Plugin Context Menu Entry - Receiving and Timeout State")

- *Stop Data Collection*: Selecting this will send a trigger for the
  corresponding Backend Collector to stop collecting data.

**Disable / Incompatible State**:

![Plugin Context Menu Entry - Disabled State](images/system_monitor/dlt_sysmon_plugin_disabled.png "Plugin Context Menu Entry - Disabled State")

##### Multiple Plugin Selection

Selecting more than one plugin from the SystemMonitor project window of the DLT
Viewer will display the following options to control all selected plugins.

![Multiple Plugin Selection Context Menu Options](images/system_monitor/dlt_sysmon_plugin_multi.png "Multiple Plugin Selection Context Menu Options")

Please note that the options selected will be executed depending on the state
of the selected plugin. For example if a disabled plugin is selected with other
enabled plugins and the "Start Data Collection" is selected, it shall be
executed only for the enabled plugins; no action will be done for the disabled
plugin.

#### User Control from Control Panel

From the control panel the following icons can be used to control all system
monitor plugins.

![System Monitor Control Panel](images/system_monitor/dlt_sysmon_ctrl_panel.png "System Monitor Control Panel")

### Overview Plugins

#### ADIT Product Information

![ADIT Product Information](images/system_monitor/dlt_sysmon_product_info.png "ADIT Product Information")

#### CPU History

**CPU Usage Information**

The diagram below shows the CPU History graph of a connected target system where
the CPU usage for each processor core is presented in a separate curve.

![CPU Usage Presentation](images/system_monitor/dlt_sysmon_cpu_usage.png "CPU Usage Presentation")

**CPU Processor Information**

Right clicking on the CPU History plugin and selecting the Processor Information
option from the menu context shall display the CPU information of the target
hardware. Diagram below shows an example of the CPU Information.

![Example CPU Processor Information](../images/system_monitor/dlt_sysmon_plugin_cpu_info.png "Example CPU Processor Information")

#### File System Information

![File System Monitor Plugin Table View](images/system_monitor/dlt_sysmon_fs_gui.png "File System Monitor Plugin Table View")

#### Network Information

Network plugin receives the information regarding the network traffic from the
*/proc/net/dev* file of the target system and displays this as a graph to the
user. The plugin considers only the *"NET_IF"* *"RX_BYTES"* and *"TX_BYTES"*
parameters from the payload of the log message. It calculates the total bytes
transmitted/received for that entire cycle and displays this as marker in the
plot. There is a separate graph for data transmitted from the network device and
another for data received on that network device. As in other plugins it is
possible for the user to modify the interval at which data is collected for this
plugin, Enable / Disable the plugin as well as Start / Stop Data collection.
Current implementation allows the presentation of data for a single network
device at a time.

![Network History Plugin Presentation View](images/system_monitor/dlt_sysmon_network_data_presentation_gui.png "images/system_monitor/dlt_sysmon_network_data_presentation_gui.png")

#### Process Monitor Plugin

The Process Monitor plugin is a tabular representation of all the process
related parameters like ProcessName, User, Status, VirtualMemory,
ResidentMemory, SharedMemory, Nice, PID, Commandline etc. for each process
running in the target.

![Process Monitor Plugin Table View](images/system_monitor/dlt_sysmon_process_monitor_gui.png "dlt_sysmon_process_detail_options.png")

This plugin provides an option to configure the information (number of columns
in the table) which is displayed for each process. The settings dialog is
displayed by clicking on the settings label of the context menu accessible upon
right clicking on the plugin.

![Process Monitor Plugin - Setting Dialog](images/system_monitor/dlt_sysmon_process_setting.png "Process Monitor Plugin - Setting Dialog")

Other options for the Process Monitor plugin include:
1. Changing the order of the columns dynamically by simply "dragging and
  dropping" the column to the desired location.
2. Viewing the detailed information like User Info, Thread info, Information of
  opened files and Memory Map of a selected process. These dialogs can be
  displayed when the user right clicks on any of the row of the Process Monitor
  main table and selects the corresponding item (User,Thread, Files or MMap)
  from the menu context for which the detailed info is to be displayed.

![Process Monitor Plugin - Process Detail Information Options](images/system_monitor/dlt_sysmon_process_detail_options.png "Process Monitor Plugin - Process Detail Information Options")
![Process Monitor Plugin - Process Thread Information Dialog](images/system_monitor/dlt_sysmon_process_thread.png "Process Monitor Plugin - Process Thread Information Dialog")
