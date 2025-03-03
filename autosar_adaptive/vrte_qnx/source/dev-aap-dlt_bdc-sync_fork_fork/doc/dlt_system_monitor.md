# DLT System Monitor User Manual

Back to [README.md](../README.md)

## Overview

The DLT System Monitor is a new feature offered by the DLT framework to monitor
or keep track of system resources such as CPU usage, memory consumption, process
information, Network traffic etc. of a running target system (Linux). A first
version of the DLT System Monitor is available as Proof of Concept. It consists
of two main sub-components namely a System Monitor Frontend and a System Monitor
Backend. The Backend is responsible for collecting the system information while
the Frontend is responsible for presenting this information to the user.

This document provides an overview of this feature and how it can be used by the
user to monitor the target system.

## System Monitor Frontend

The System Monitor Frontend is a plugin extension of the DLT Viewer which is
loaded by the DLT viewer during startup. It comprises of about seven plugins
which make use of the DLT Viewer Plugin Interface to receive incoming messages
from the system monitor Backend running on the target. Every plugin handles a
specific feature of the system monitor and will check if these are collected
system information data from the System Monitor Backend and display the
information to the user. The Frontend provides a Lifecycle Manager to ensure a
correct behavior of the plugin. Certain user actions are only available when the
plugin is in a particular state. For details about the Life cycle please refer
to [dlt_system_monitor_design.md](design/dlt_system_monitor_design.md).

### Plugin Lifecycle

#### Description and plugin control

Every System Monitor plugin runs an instance of the Plugin Lifecycle which
handles its behavior internally. As can be seen below, a plugin can either be
loaded to the enabled or disabled state based on the last mode of the plugin.

![Plugin Lifecycle State Machine Diagram](images/system_monitor/dlt_sysmon_plugin_lifecycle.png "Plugin Lifecycle State Machine Diagram")

1. **Enabled State**: It is a composite state with different sub-states as
  described in the following sections. In this state the plugin can send trigger
  to the Backend to start collecting data, receive data from the Backend and
  present the data to the User. The enabled state is made up of the following
  sub-states.
    - **Idle**: In this state the Backend can be triggered to send data to the
      Frontend. Precondition is that the DLT Viewer must have established a
      connection to the target and the connection is still active (viewer
      online). The plugin will only transit from this state if a valid response
      message is received from the Backend Collector or the response timer
      expires before the response is received from the target although the DLT
      Viewer is connected. It shall otherwise remain in this state. The plugin
      shall start a timer to determine how long to wait for the response from
      the Backend. In case no response is received and the timer expires, the
      plugin shall transit into the *msg_timeout* state depending on the DLT
      Viewer's connection state.
      ![Plugin Menu Options in Idle State](images/system_monitor/dlt_sysmon_plugin_options_idle.png "Plugin Menu Options in Idle State")
    - **Receiving**: The START\_DATA\_COLLECTION request was successfully
      received at the System Monitor Backend and a valid response is received by
      the plugin. In this state the plugin shall start a timer to determine how
      long to wait for the messages, wait for messages from the backend, receive
      and process messages. On receiving a new message, the previously started
      timer is stopped; the plugin then extracts related data and displays them
      to the user either as a table or as a graph depending on the agreed form
      of presentation. After processing the data the plugin restarts the timer
      to wait for the next message. The plugin shall remain in this state and
      follow the described sequence as long as messages are received within the
      specified period of time. In case no message is received and the timer
      expires, the plugin shall transition to the *msg_timeout*.
      ![Plugin Menu Options in Receiving State](images/system_monitor/dlt_sysmon_plugin_options_receiving.png "Plugin Menu Options in Receiving State")
    - **Timeout**: The timer for waiting for response or data from the backend
      has expired without the response or data message being received at the
      plugin although a "START\_DATA\_COLLECTION" request was successfully sent.
      In this state the plugin shall display a warning message to the User on a
      status bar of the Plugin's GUI. The Plugin shall remain in the
      *msg_timeoutstate* until a message is received which triggers a
      transition to the *receiving* state or the process is canceled by the User
      by clicking on "stop data collection" from the plugin's menu context. This
      User action shall cause a transition to the idle state. Suppose the user
      does not cancel the process, the plugin shall wait for incoming
      response/data and once it is received, it shall trigger a "wait msg" event
      to transition to the receiving state.
      ![Plugin Menu Options in Timeout State](images/system_monitor/dlt_sysmon_plugin_options_timeout.png "Plugin Menu Options in Timeout State")
2. **Disabled State**: The trigger for transiting into this state is the user
  selecting the option *"disable"* from the menu context of any System Monitor
  plugin or by closing the plugin window. This is possible from any of the sub
  states of the composite state *"enabled"*. When entering into this state from
  the *enabled* state, the plugin shall trigger the System Monitor Backend to
  stop the collection of data.
  ![Plugin Menu Options in Disabled State](images/system_monitor/dlt_sysmon_plugin_options_disabled.png "Plugin Menu Options in Disabled State")

#### Control of Multiple Plugins

When more than one plugins are selected, the menu option as shown below is
displayed. Any entry which is selected from the menu will be applied to all
selected plugins.

![Plugin Menu Options for Multiple Plugin Control](images/system_monitor/dlt_sysmon_plugin_options_multictrl.png "Plugin Menu Options for Multiple Plugin Control")

### Description of Plugins

#### ADIT Product Information Plugin

This plugin will display the information specifying each ADIT platform product
as shown below.

![ADIT Product Information Plugin GUI](images/system_monitor/dlt_sysmon_plugin_product_info.png "ADIT Product Information Plugin GUI")

#### CPU History Plugin

This will display the CPU load for all cores of the running target. It received
information from the corresponding Backend Collector parse the information and
displays in graphical form. As can be seen from the graph below, the CPU usage
for every core is represented in a separate curve and associated to the legend
widget on the right side of the graph. Each curve can be enabled (curve shown)
or disabled (curve not visible) by toggling the legend button of the associated
core.

![CPU History Plugin GUI](images/system_monitor/dlt_sysmon_plugin_cpu_history.png "CPU History Plugin GUI")

- Besides the menu items to Enable/Disable the plugin, Start/Stop Data
  Collection, the CPU History Plugin provides an additional menu item to display
  the CPU Information from the */proc/cpuinfo* of the running target system to
  the user. This is displayed in a dialog window as process, modelname, bogomips
  and features info for each core of the processor when the user selects the
  *"Processor Info"* entry in the context menu by right clicking on the plugin.
  ![CPU Information Dialog Window](images/system_monitor/dlt_sysmon_plugin_cpu_info.png "CPU Information Dialog Window")
- It is also possible to modify the interval at which data is collected on the
  target side. Clicking on the Edit Interval menu item would provide dialog box
  to modify the interval. Minimum supported value is 0.25 seconds; there is no
  limit to the maximum value.
  ![CPU History Edit Interval Dialog](images/system_monitor/dlt_sysmon_plugin_cpu_interval.png "CPU History Edit Interval Dialog")

#### File System Plugin

The File System Plugin receives the information of device name, total blocks,
total disk space, used disk space, available disk space and mount points on the
target file system as log and display these entries in a form of a table to the
user. The following options are provided for the File System plugin:
- Allows user to sort the entries of the table by a column either in ascending
  or descending order. Simply clicking on the header of each column will sort
  the entries.
- It is also possible to modify the interval at which data is collected on the
  target side. Clicking on the Edit Interval menu item would provide dialog box
  to modify the interval.
- Start/Stop Collection of data for the corresponding backend.
- Disable/Enable Plugin.
![File System Plugin](images/system_monitor/dlt_sysmon_plugin_fs.png "File System Plugin")

#### IO History Plugin

IO plugin receives the input/output statistics for devices and partitions on the
target system from the backend collector as log messages and displays this to
the user. The IO Plugin however considers only the "NAME" "KB\_READ" and
"KB\_WRITE" parameters from the log and calculates total bytes read/written for
that entire cycle and displays this as a marker in the plot. The current bytes
read/written in KB are displayed as a graph. As in other plugins it is possible
for the user to modify the interval at which data is collected for this plugin,
Enable/Disable the plugin as well as Start/Stop Data collection. In current
implementation only one block can be selected and monitored at a time. Also the
Y-axis of the graphs shows negative scale although the data will not be
negative.

![IO History Plugin GUI](images/system_monitor/dlt_sysmon_plugin_io.png "IO History Plugin GUI")

#### Network Plugin

Network plugin receives the information regarding the network traffic from the
*/proc/net/dev* file of the target system and displays this as a graph to the
user. The plugin considers only the "NET\_IF", "RX\_BYTES" and "TX\_BYTES"
parameters from the payload of the log message. It calculates the total bytes
transmitted/received for that entire cycle and displays this as marker in the
plot. There is a separate graph for data transmitted from the network device and
another for data received on that network device. As in other plugins it is
possible for the user to modify the interval at which data is collected for this
plugin, Enable/Disable the plugin as well as Start/Stop Data collection. Current
implementation allows the presentation of data for a single network device at a
time.

![Network Plugin GUI](images/system_monitor/dlt_sysmon_plugin_network.png "Network Plugin GUI")

#### Process Monitor

Process Monitor plugin is a tabular representation of all the process related
parameters like ProcessName, User, Status, VirtualMemory, ResidentMemory,
SharedMemory, Nice, PID, Commandline etc. for each process running in the
target. This plugin provides an option to configure the information (number of
columns in the table) which is displayed for each process. The settings dialog
is displayed by clicking on the settings label of the context menu accessible
upon right clicking on the plugin. Other options for the Process Monitor plugin
include:
- Changing the order of the columns dynamically by simply "dragging and
  dropping" the column to the desired location.
- Viewing other detailed information like User Info, Thread info, Information of
  opened files and Memory Map Information for each process in separate dialogs.
  These dialogs can be displayed when the user right clicks on any of the row
  of the Process Monitor main table and selects the corresponding item (User,
  Thread, Files or MMap) from the menu context for which the detailed info is
  to be displayed.
- It is also possible to modify the interval at which data is collected on the
  target side. Clicking on the Edit Interval menu item would provide dialog box
  to modify the interval.

![Process Monitor Plugin GUI](images/system_monitor/dlt_sysmon_process.png "Process Monitor Plugin GUI")

#### Memory History Plugin

Memory History plugin receives information about the memory/swap consumption
from */proc/meminfo* as log messages from its Backend Collector running on the
target and displays this as a graph. The memory usage and swap usage are
displayed in percentage. As in other plugins, it is possible for the user to
modify the interval at which data is collected for this plugin, Enable/Disable
the plugin as well as Start/Stop Data collection at the Backend. A marker with
the total MB of memory consumption is also displayed on the graph.

![Memory History Plugin GUI](images/system_monitor/dlt_sysmon_memory.png "Memory History Plugin GUI")

## System Monitor Backend

This is a DLT Application *"dlt-monitor"* which runs on the target, collects
system status information from the */proc* filesystem and sends to the Frontend
as DLT log messages. The Backend also communicates with the Frontend via DLT
Message Injection feature to handle user requests like Start Data Collection,
Stop Data Collection, Set Interval and certain plugin specific user requests.
The Backend defines different Data Collectors as different threads registered
with different DLT contexts to separate the handling of the different system
resources being monitored by the user.

![DLT System Monitor Backend Overview](images/system_monitor/dlt_sysmon_backend.png "DLT System Monitor Backend Overview")

- **CPU**: It parses */proc/stat* file for cpu utilization info and
  */proc/cpuinfo* for cpu details. Cpu data collector reads the */proc/stat*
  file continuously in a thread with a specified time interval [in
  dlt-sysmon.conf] and logs this information to dlt-daemon.
- **Filesystem**: It parses the output of *df -hP* command in a thread at a
  specified time interval and send the data to the plugin at the Frontend.
- **IO**: It parses the output of *iostat* command in a thread at a specified
  time interval and sends the details of each available IO partition on the
  target.
- **Network**: It parses the result of the command *cat /proc/net/dev* in a
  thread at a specified time interval and send the details of each available
  network device.
- **Process**: it parses the output of *ps* utility in a thread at a specified
  time interval and sends the following details of each available process on
  target as a DLT log message.
- **Memory**: it parses the */proc/meminfo* file in a thread with a specified
  time interval and sends this to the Frontend.

## Known Limitations

As mentioned above the DLT System Monitor is just at the level of a Proof of
Concept and may not fully implement all features expected by such a monitoring
application/tool. There are therefore some limitations in current version as
given below.
1. Only real time presentation of data is supported. The collection of data to
  replay for post analysis of the system is not supported.
2. For IO History and Network History Plugins it is only possible to display
  information for one device at a time.
3. IO History and Network History Plugin: Narrowing the window (left/right)
  leads to overwriting timestamp information
4. IO History Plugin: Also the Y-axis of the graphs show negative scale although
  the data will not be negative.
5. For the CPU History only the uptime information is displayed.
6. Legends of Graphs: Selected Legends are not easily identified ("pressed"
  button nearly invisible). Much better in Windows compared to Linux version.

## Where Can I Find It?

A Linux and Windows version of the DLT System Monitor POC can be found on the
ADIT file server under *ADIT_Components/Software/_OSS___/DLT/DLT_viewer/Installation*.

## How Do I use it?

### On target

1. start dlt-daemon
  `systemctl start dlt`
2. Start the system monitor backend
  `dlt-monitor &`
  or
  `dlt-monitor -v`
  (for verbose information)
3. Run some application on target of generate cpu load, increase memory
  consumption etc.

### On Host

1. Install dlt-viewer using *tools/install/install-dlt_viewer.sh* on Linux or
  get the Windows version from the path given above)
2. Start the dlt-viewer
3. Connect to target.
4. Go to SystemMonitor Plugin tab and control tab by right clicking and
  selecting options as required.
