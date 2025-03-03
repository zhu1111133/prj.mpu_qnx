# VRTE COM IPC examples

The example demonstrates the basic usage of COM with a PIPC binding. It utilizes Events, Fields, Methods and Fire and Forget Methods. Therefore, some sample code as showcase about using the COM API is given.
The `ipc` folder can be opened as an Adaptive Studio project to navigate through the example configuration.
For better understanding Names are written with a leading capital letter like "Example Service" or "Adaptive Autosar".
Configuration artifacts which belong to the arxml schema or CMake variables are written in capital letter like SERVICE-INTERFACE or CMAKE_MODULE_PATH.

## Brief introduction into the IPC Example

The example configures two Applications `app1`(proxy folder) and `app2` (skeleton folder). ``app1`` consumes the service which is provided by ``app2``, called Example Service. When viewing the console output, [proxy] refers to ``app1``, [skeleton] to ``app2``. The example SERVICE-INTERFACE has a member EVENT, FIELD, METHOD and FIRE-AND-FORGET-METHOD.
The example how to utilize these members in an application, ``app1`` provides dedicated methods with the example code. 

Adaptive Studio provides the possibility to conveniently describe the Application Design of your components. An example is used in ``./cfg/IpcExample_ApplicationDesign.hadl``. Further possibilities and details about the syntax to describe your Application Design can be found in the Adaptive Studio Help section.
The major advantage of using hadl is, that you do not have to write arxml on your own. Adaptive Studio converts your changes into arxml after each save of the hadl file.

## Build the IPC Example

To build the IPC Example, you need the VRTE build environment installed. 
Then you can build the example using cmake. For further details, please have a look into the root CMakeLists.txt of the example folder.
The target is called ``com_examples`` to build all examples or ``com_example_ipc`` to build just the IPC Example.
If all environment variables, CMAKE_MODULE_PATHs and find_package configurations are set appropiate, you can build and install the IPC example with:
```
cmake --build <build-folder> --target com_example_ipc --parrallel
cmake --install com_example_ipc
```

## Run the IPC Example

To run the IPC Example you have to make sure that the PIPC daemon runs, before you start the example applications. Please follow the according sequence, if you are not started by the VRTE Execution Management:
0. set ``LD_LIBRARY_PATH`` to point to your VRTE libs, normally something like /opt/vrte/lib or bin/lib
1. cd to the install folder of the PIPC daemon. 
2. start the PIPC daemon called ``arapipcd``.
3. cd to the examples folder share/examples/ipc.
4. start app2 called com_example_ipc_skeleton.
5. start app1 called com_example_ipc_proxy.
It is up to you, whether you start all processes within one terminal or whether you want to use different terminals.
A good way would be to use one terminal for the ``arapipcd`` or start it into the background, before you start the example apps.

## The expected output

The expected output is copied from a terminal which executed both apps. 

### IPC Event example

For the first entry in the log output an important note: If you do not start this example with EXM, than the ``arapipcd`` can not report its state to EXM. This error is standardized and therewith expected to be shown in this case.
If you started the pipc daemon with the EXM, and you see this log output, than something went wrong.

```
[arapipcd] 2022/12/14 13:14:01.600711     167001 000 ECU1 XXXA COM log warn V 1 [Couldn't report state kRunning to EXM!]
1: [proxy] Using FindService to find the Skeleton instance.
1: [proxy] --- Start of IPC Event example ---
1: [proxy] Subscribing and waiting for the arrival of 10 events.
1: [proxy] Received event no. 0 with value 3.
1: [proxy] Received event no. 1 with value 4.
1: [proxy] Received event no. 2 with value 5.
1: [proxy] Received event no. 3 with value 6.
1: [proxy] Received event no. 4 with value 7.
1: [proxy] Received event no. 5 with value 8.
1: [proxy] Received event no. 6 with value 9.
1: [proxy] Received event no. 7 with value 10.
1: [proxy] Received event no. 8 with value 11.
1: [proxy] Received event no. 9 with value 12.
1: [proxy] --- End of IPC Event example ---
```
If you wonder why the value does not correspond to the event no., this is because of the sequence the proxy and skeleton app is started. If the skeleton app is started, it initializes its connection to the pipc daemon and immediately offers the Example Service. Afterwards it sends events as long as the application runs. 
Therewith, if you followed the startup sequence from the previous section, some events are already sent, until the proxy app subscribed to the example service. Than, the first event no. 0 is not the very first event the skeleton app sent. 

### IPC Field example

```
1: [proxy] --- Start of IPC Field example ---
1: [proxy] Subscribing ExampleField.
1: [proxy] Received field notification no. 0 with value 0.
1: [proxy] Received field notification no. 1 with value 1.
1: [proxy] Received field notification no. 2 with value 2.
1: [proxy] Received field notification no. 3 with value 3.
1: [proxy] Received field notification no. 4 with value 4.
1: [proxy] Received field notification no. 5 with value 5.
1: [proxy] Received field notification no. 6 with value 6.
1: [proxy] Received field notification no. 7 with value 7.
1: [proxy] Received field notification no. 8 with value 8.
1: [proxy] Received field notification no. 9 with value 9.
1: [proxy] --- End of IPC Field example ---
```
The output of the Field example has to be the same as shown here. The reason is, that a ``field.Set(value)`` triggers an event, after the new value is set. To understand this behaviour, you should have a look into the skeleton app on ``exampleField.RegisterSetHandler()``. 

### IPC Method example

```
1: [proxy] --- Start of IPC Method example ---
1: [proxy] Called exampleMethod with Parameter value 0 and received return value 0.
1: [proxy] Called exampleMethod with Parameter value 1 and received return value 1.
1: [proxy] Called exampleMethod with Parameter value 2 and received return value 2.
1: [proxy] Called exampleMethod with Parameter value 3 and received return value 3.
1: [proxy] Called exampleMethod with Parameter value 4 and received return value 4.
1: [proxy] Called exampleMethod with Parameter value 5 and received return value 5.
1: [proxy] Called exampleMethod with Parameter value 6 and received return value 6.
1: [proxy] Called exampleMethod with Parameter value 7 and received return value 7.
1: [proxy] Called exampleMethod with Parameter value 8 and received return value 8.
1: [proxy] Called exampleMethod with Parameter value 9 and received return value 9.
1: [proxy] --- End of IPC Method example ---
1: [proxy] --- Start of IPC Fire and Forget Method example ---
1: [skeleton] Fire and Forget Example Method got called with paramter value 0.
1: [skeleton] Fire and Forget Example Method got called with paramter value 1.
1: [skeleton] Fire and Forget Example Method got called with paramter value 2.
1: [skeleton] Fire and Forget Example Method got called with paramter value 3.
1: [skeleton] Fire and Forget Example Method got called with paramter value 4.
1: [skeleton] Fire and Forget Example Method got called with paramter value 5.
1: [skeleton] Fire and Forget Example Method got called with paramter value 6.
1: [skeleton] Fire and Forget Example Method got called with paramter value 7.
1: [skeleton] Fire and Forget Example Method got called with paramter value 8.
1: [skeleton] Fire and Forget Example Method got called with paramter value 9.
1: [proxy] --- End of IPC Fire and Forget Method example ---
```
The first log output of [proxy] shows the output which belongs to the example METHOD call. The example method implementation returns the value which is passed as input parameter. Opposed to that, the FIRE-AND-FORGET-METHOD does not expect any return value, as the name of the method already states. 

It might happen, that the log output of the [skeleton] app is already dumped to console, when the last "[proxy] --- End of IPC Method example ---" output is dumped. Such a behaviour is ok.
