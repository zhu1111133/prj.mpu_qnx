#############################
Configuration and Integration
#############################

********************************
Configuration Files for VRTE COM
********************************

.. uml:: tool_flow.plantuml

The AUTOSAR Adaptive service interfaces with its events, methods and fields and the used complex datatypes are modelled in VRTE Adaptive Studio in a hadl-file using the built-in editor.
The deployment of the services on SOME/IP can then be modelled in the VRTE Adaptive Studio Instance Manifest Editor. The VRTE Platform Types are provided with the VRTE Adaptive Studio.
Only the machine designs of the AUTOSAR adaptive network need to be configured beforehand via standard arxml. The arrows above are meant to depict the workflow from configuration to
the generation of configuration files for the target and finally the usage of these files by the different processes. 

There are two main options for configuration:

1. SOME/IP-Deployment for services which are used over the (SOME/IP) network.
2. IPC-deployment for services which are only used on the same node.

COM supports two IPC-deployment types:

1. Explicit, used when the user provides an IPC deployment with the User-Defined-Service-Design and -Deployment artifacts which the AUTOSAR arxml schema proposes. This shall be the default way of configuring IPC deployments. IAM support is available exclusively for explicit IPC deployment.
2. Implicit, used when the user provides no deployment (just the AUTOSAR Design configuration elements). Then COM generates IDs by hashing the names from the hadl file. Therefore green parts in the diagram can be omitted for an implicit IPC-only configuration. This option shall just be used for prototyping that a developer does not have to configure all the AUTOSAR Deployment configuration to test something.

Of course, local processes can also use SOME/IP-deployed services provided on the same node, this might be needed when a service should be used locally as well as remotely.

The following are generated out of the arxml-files:

- configuration files for the binary ``someip_domain_gateway``, see :ref:`CONFIGURATION_FILES_FOR_SOMEIP_GATEWAY`
- configuration files containing the deployment configuration, one for each user process
- needed code for the user-applications

To have a working adaptive application it is vital to provide all arxml beneath the root folder of an Adaptive studio project
to each generator of configuration files (i.e. the Flatbuffers Configuration generator (flatcfg output), the ara::com API generator (C++ output) and the
SOME/IP Configuration generator (JSON output)). For the command-line generation (in a build pipeline for example) the vrte_fs tool can be used. 


****************************
Configuration files arapipcd
****************************

The binary ``arapipcd`` does not need any extra configuration files.

.. _CONFIGURATION_FILES_FOR_SOMEIP_GATEWAY:

*****************************************
Configuration files someip_domain_gateway
*****************************************

The binary ``someip_domain_gateway`` obtains from the conversion of AUTOSAR arxml to configuration three files:

- 1 flatcfg config files ending in ``.bin`` (+ 1 flatcfg file for its log configuration)
- 1 json configuration file ending in ``.json``

The flatcfg config files configure the ``someip_domain_gateway`` binary in such a way that local events or method calls
with a SOME/IP binding are forwarded/received (depending whether a service is used or provided) by the ``someip_domain_gateway`` via the network as SOME/IP packets and they also
configure the logging behavior of ``someip_domain_gateway``.
The flatcfg file in VRTE configuring the COM behavior is called ``com__SWCL_1_flatcfg.bin`` or ``com_<proc name>__SWCL_1_flatcfg.bin`` (This
depends if a process was defined in arxml or not). The location of the ``com__SWCL_1_flatcfg.bin`` is determined by the environment variable ``ECUCFG_ENV_VAR_ROOTFOLDER``.
If ``ECUCFG_ENV_VAR_ROOTFOLDER``=``/opt/vrte/etc/config/`` then the flatcfg file should be copied on the filesystem at ``/opt/vrte/etc/config/com__SWCL_1_flatcfg.bin``.
The flatcfg file configuring logging for ``someip_domain_gateway`` is called ``log_<proc name>__SWCL_flatcfg.bin`` and also resides in the directory specified by ``ECUCFG_ENV_VAR_ROOTFOLDER``.
The flatcfg files are not human readable. In order to generate the flatcfg .bin files, besides ``vrte_fs`` or VRTE Studio also ``flatc`` must be used.
``vrte_fs <arxmls> flatbuffers -sc SWCL_1 -fc com -o <gen-dir>`` will generate ``com_flatcfg.fbs`` and ``com_flatcfg.json``.
The output of the ``vrte_fs`` can be used by ``flatc`` to generate the flatcfg bin files. The following command can be used to generate the .bin files:
``flatc -o <gen-dir> -b -c com_flatcfg.fbs com_flatcfg.json``.  The correct file name pattern of the flatcfg bin file must be ``com_<proc name>__<software cluster>_flatcfg.bin``.
If the output .bin of the ``flatc`` doesn't have the correct pattern as previous stated, then it must be renamed to that specific pattern. 
``com__SWCL_1_flatcfg.bin`` has missing ``<proc name>`` but will also work.

The json config file of the ``someip_domain_gateway`` configures the SOME/IP library. It specifies which IP-Addresses,
network ports, network protocols (UDP or TCP) are used for the deployed services.
The name of the json file is usually ending with ``_someip.json``.
The location of the file can be any directory. On startup the binary ``someip_domain_gateway`` reads the env 
variable ``DSOMEIP_CONFIGURATION`` to find the full path of the json file. For instance::

   # define ECUCFG_ENV_VAR_ROOTFOLDER
   export ECUCFG_ENV_VAR_ROOTFOLDER=/opt/vrte/etc/data
   # com__SWCL_1_flatcfg.bin is then under /opt/vrte/etc/data/com__SWCL_1_flatcfg.bin
   # log_<proc name>__SWCL_flatcfg.bin is then under  /opt/vrte/etc/data/log_<proc name>__SWCL_flatcfg.bin
   # and ...
   export DSOMEIP_CONFIGURATION=/opt/testapps/config/Machine_IT_UsrDoc_SomeNode_someip.json
   someip_domain_gateway

The allocation mode of listener threads for the ``someip_domain_gateway`` can be configured be setting the `connectionThreadpoolSize` parameter for the process, for more details see :ref:`CONFIGURATION_ALLOC_MODE_LISTENER_THREADS`.

**********************
COM client flatbuffers
**********************

Flatbuffer bin files are used to hold the deployment configuration of services. For each configured process, one flatbuffer bin is needed.

- The configuration steps needed to create the COM client flatbuffers are described in :ref:`COM_CLIENT_FLATBUFFER_ROLLOUT`.
- How to install the client flatbuffer bin files is described in :ref:`COM_CLIENT_FLATBUFFER_DEPLOYMENT`.

******************
hadl Configuration
******************

To get started look at the COM example projects in VRTE Adaptive Studio and the `Adaptive Studio step-by-step example <https://docs.platform.ara.bosch-cloudia.com/develop/VRTE-AdaptiveTooling/vrte-adaptive-studio/ud-edtr-hadl-editor.html>`_

.. _COM_FIREANDFORGET_METHOD:
FireAndForget Method
~~~~~~~~~~~~~~~~~~~~
For FireAndForget methods it is necessary to annotate the *fireAndForget* keyword to the Method. 
.. code-block::
   :caption: HADL extract how to configure a FireAndForget method
   interface interface_name {
		method method1(in input of uint32_t, out output of uint32_t) fireAndForget
	}

.. _COM_SIZE_OF_EVENTS_AND_METHODS:

Data Sizes for Events and Methods
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

In pipc we have one dedicated Shared Memory Pool for each Skeleton Event / Proxy Method. These Memory Pools are created once upon Skeleton/Proxy creation,
their size needs to be known *before* chunks are allocated. Hence the chunk sizes have to be configured properly.

TOOL introduced a functionality to optionally annotate events, methods and fields with such a configuration.
We support the following two use cases:

1. No annotation is provided by the user, then we will use chunks with 10 kB payload size.
2. The user provides an annotation, then we will use chunks with the annotated payload size. The specified size is automatically rounded up to a multiple of 8. 

Example for providing data size annotations:

.. code-block::
    :caption: Example on how to use size annotation in .hadl

    package com.annotation.example {
        struct Data200KB {
            Data of vector<uint8_t>
        }

        struct Data100KB {
            Data of vector<uint8_t>
        }

        struct Data5KB {
            Data of vector<uint8_t>
        }

        interface AnnotationExample namespace com.annotation.example {
            event SmallEvent of Data5KB
            method SmallMethod (in SmallIn of Data5KB, SmallOut of Data5KB)
            
            @size("103000")
            event LargeEvent of Data100KB
            
            @size("103000")
            method LargeMethod (in LargeIn of Data100KB, LargeOut of Data100KB)

            @size("206000")
            method VeryLargeMethod (in LargeIn of Data200KB, LargeOut of Data100KB)
        }

        component app1 {
            require rp_app1_AnnotationExample id single for AnnotationExample
        }
        
        component app2 {
            provide pp_app2_AnnotationExample id single for AnnotationExample
        }
    }


Please note that for Methods only one annotated size value is used, which means that you need to set it to max(MethodArgs, MethodOutput).
The annotation will be applied for both data elements *separately*.
This means for VeryLargeMethod of the above example that for method arguments 206000 Bytes are reserved and for the method output 206000 Bytes are reserved.

There is one caveat for the size annotation:

In fact the annotation refers to the *serialized size* of the data to be sent and received.
Unfortunately there is no mechanism to derive an upper bound of the serialized data size from the data size annotation and the serializer configuration.

When specifying the size parameter, the following should be considered:

- Payload
- E2E serialization
- SOMEIP header

As a rule of thumb, it is recommended to reserve approx. 10% of the payload size for the last two points. Not specifying a size can lead to wasted memory.

Maximum Slots per Publisher and Maximum Slots per Subscriber
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
In COM, you can set a maximum number of slots per publishers and subscribers per event to limit the number of samples slots. The value restricts the number of samples which can be on the fly. 

TOOL introduced a functionality to optionally annotate events with such a configuration:

- maxslotsperpublisher: Maximum number of samples slots of the publisher
- maxslotspersubscriber: Maximum number of samples slots of a subscriber

Notes:
1. If no annotation is provided by the user, default values are used, 20 for maxslotsperpublisher and 10 for maxslotspersubscriber

Example for providing maxslotsperpublisher (6) and maxslotspersubscriber (5) annotations:

.. code-block::
    :caption: Example on how to use maxslotsperpublisher and maxslotspersubscriber annotations in .hadl

    package com.annotation.example {
        
        interface AnnotationExample namespace com.annotation.example {
            @maxslotsperpublisher("6")
            @maxslotspersubscriber("5")
            event ExampleEvent of uint8_t
        }

        component app1 {
            require rp_app1_AnnotationExample id single for AnnotationExample
        }
        
        component app2 {
            provide pp_app2_AnnotationExample id single for AnnotationExample
        }

        component app3 {
            provide pp_app3_AnnotationExample id single for AnnotationExample
        }
    }


.. _STRUCT_TLV:

Defining TLV Data Ids Within Structs
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

This section explains how to configure TLV for struct and method arguments within Adaptive AUTOSAR applications. It also
provides a reference to detailed documentation on defining `TlvId` within structs.

To configure TLV for struct and method arguments, you need to define `TlvId` within the struct elements. This involves
assigning unique TLV IDs to each struct member, which helps in the identification and processing of these members.

Below is an example of how a service interface event with a TLV struct data type can be configured in an HADL file. This
example defines a struct named `StructTlv` with various fields, each having an associated TLV ID. The interface `IStructTlv`
is then defined with an event `EStructTlv` using the `StructTlv`.

.. code-block:: hadl

    struct StructTlv {
        a(tlvId:4087) of optional<uint8_t>
        b(tlvId:4088) of optional<uint8_t>
        d(tlvId:4090) of uint8_t
        f(tlvId:4092) of optional<string>
        g(tlvId:4093) of optional<variant<int32_t, uint16_t, uint8_t>>
        h(tlvId:4094) of optional<vector<uint16_t>>
        i(tlvId:4095) of optional<array<uint8_t, 100>>
    }

For more details on defining `TlvId` within structs, refer to the documentation on `Defining TlvId within Structs`_.

.. _Defining TlvId within Structs: https://docs.platform.ara.bosch-cloudia.com/develop/VRTE-AdaptiveTooling/vrte-adaptive-studio/ud-edtr-hadl-editor.html#defining-tlvid-within-structs


.. _CONFIGURATION_SLOW_EVENT_RECEIVERS:

*******************************************************
Handling of Slow or Unresponsive Communication Partners 
*******************************************************
There are two scenarios which are considered by the Slow-Event-Receiver-Mechanism of COM:

- A process is slow to receive events
- A process is in a state as such it does not handle the received data

The Goal is that no event receiver can interfere other event receivers and the event sender. The provider should not be blocked by a slow event receiver.
Therefore, each event subscriber requests during the connection establishment the number of samples it wants to handle, it is the `maxSampleCount` passed as parameter of the Subscribe function (see AUTOSAR requirement SWS_CM_00141).
This `maxSampleCount` is processed by the sender during the service discovery phase, and either acknowledged or acknowledged with a lower value. There is no mechanism to deny the subscription based on a `maxSampleCount` which cannot be handled by the sender.
Therewith the event sender knows the amount of samples which can be send to an event receiver. 
If the event receiver is blocked/slow and the number of samples sent by the sender is equal to `maxSampleCount`, the provider will silently discard the next sample(s) for the blocked/slow receiver until it is unblocked.
If all active event receivers are blocked and their maxSampleCount is reached, the provider will not send any more samples but will return an error. Samples are successfully sent again as soon as at least one receiver is no longer blocked.

The illustration below shows an example how the event samples are handled based on the Slow-Event-Receiver-Mechanism.

.. figure:: SlowEventReceiverMechanism.drawio.svg
   :scale: 100%
   :align: center

   Slow Event Receiver Mechanism Illustration

The picture shows two important aspects of the Slow-Event-Receiver-Mechanism:

- Slow subscribers might detect that samples are missed (Example is Subscriber 3).
- The Queue Size increases or decreases the probability that the Slow-Event-Receiver-Mechanism is triggered.


.. _CONFIGURATION_MAX_SLOTS_PER_PUBLISHER_SUBSCRIBER:

Configuring Maximum Slots per Publisher and Maximum Slots per Subscriber
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

In COM, you can set a maximum number of slots per publishers and subscribers per event to limit the number of samples slots. The value restricts the number of samples which can be on the fly. 
On the fly means, that a provider sent an event, but the subscriber did not handle the event sample. Then the sample resides in the sample storage until the subscriber handles it. Afterwards the sample is deleted.
Depending on the system design it might be worth to restrict the number of samples during design phase of the service interface. Because setting the maximum number of sample slots to e.g. 5 samples leads to the restriction of the application developer, 
that a ``proxy.event.Subscribe((6UL)`` will not be able to get the maxSampleCount of 6, a COM error will be returned ``kMaxSampleCountNotRealizable``. 

The illustration below shows an example how the event samples are handled based on maxslotsperpublisher and maxslotspersubscriber.

.. figure:: MaxSlotsPerPublisherAndSubscriber.drawio.svg
   :scale: 100%
   :align: center

   "maxslotsperpublisher" and "maxslotspersubscriber" Illustration

In the picture above, when the "maxslotsperpublisher" is set to 6, this means that the maximum amount of data chunks temporary storage that the event sender can retain, 
till they are handled by all the event receivers is 6. and "maxslotspersubscriber" means that the maxSampleCount that an event receiver can subscribe with, cannot exceed that number.

Let's take the following example, we configure maxslotsperpublisher (6) and maxslotspersubscriber (5), we have one event sender and 2 event receivers :
Here we have one event sender with a maximum temporary storage of 6 chunks and we will use 2 receiver apps that subscribe with 5 and 4 maxSampleCount for first and second applications.

First, subscription status:
The first application maxSampleCount will be 5, since we set "maxslotspersubscriber" be with a maximum of 5, the maxSampleCount is still within the configured limits, the second application maxSampleCount will remain as configured (4).

Second, event handling:
Sender will send 5 events, then first receiver handles all 5 events, but second receiver handles only 2 events, this means the Publisher memory will still have 3 slots occupied (out of 6), since second sender event
didn't handle all the previous sent events, and is blocking these 3 slots.
When the sender tries to send more 4 events now, only the first 3 of them will be sent, then the configured 6 slots (maxslotsperpublisher) will be full, the last event of these 4 newly sent events will send an error code.

Conclusion:
- Configuring the parameter `maxslotsperpublisher` has to be done with respect to maximum needed size fo sample storage by the publisher before it is handled by the subscriber(s).
- Configuring the parameter `maxslotspersubscriber` should have a value equal to or greater than `maxSampleCount` needed by event receivers.



*************************************
Temporary Files generated by VRTE COM
*************************************

The communication manager generates various temporary files during runtime:

+---------------------------------------+-----------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
| Linux Path                            | QNX Path                                | Description                                                                                                             |
+=======================================+=========================================+=========================================================================================================================+
| /dev/shm/<a>_<b>_<c> :sup:`1`         | /dev/shmem/<a>_<b>_<c> :sup:`1`         | Shared memory segments used for the actual communication between the client and service application (provider segments) |
+---------------------------------------+-----------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
| /dev/shm/<a>_<b>_<c>_<d>_<e> :sup:`2` | /dev/shmem/<a>_<b>_<c>_<d>_<e> :sup:`2` | Shared memory segments used for the actual communication between the client and service application (user segments)     |
+---------------------------------------+-----------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
| /dev/shm/pipc_sd_<node id>            | /dev/shmem/pipc_sd_<node id>            | Shared memory segments for communication between service discovery server and client                                    |
+---------------------------------------+-----------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
| /dev/shm/pipc_proc_<socket id>        | /dev/shmem/pipc_proc_<socket id>        | Shared memory segments used by the processes connection registry                                                        |
+---------------------------------------+-----------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
| /tmp/pipc_sd_daemon                   | /dev/name/local/pipc_sd_daemon          | UNIX socket/QNX channel for UDS communication                                                                           |
+---------------------------------------+-----------------------------------------+-------------------------------------------------------------------------------------------------------------------------+

:sup:`1` File names have the pattern ``<a>_<b>_<c>`` with the following
components encoded in hexadecimal:

* ``a`` and ``b`` are the provider id data prefixed with 0 to 16 digits.
* ``c`` is the provider id context prefixed with 0 to 2 digits.

:sup:`2` File names have the pattern ``<a>_<b>_<c>_<d>_<e>`` with the following
components encoded in hexadecimal:

* ``a`` and ``b`` are the provider id data prefixed with 0 to 16 digits.
* ``c`` is the provider id context prefixed with 0 to 2 digits.
* ``d`` is the socket node id prefixed with 0 to 4 digits.
* ``e`` is the segment suffix prefixed with 0 to 4 digits.

************************************************************************************
Synchronous calls between user-process and ``arapipcd`` or ``someip_domain_gateway``
************************************************************************************

The following calls from a user-process are waiting for a reply and may block
indefinitely if the reply is never sent (due to e.g. a full queue).

- ``registerSkeleton``
- ``FindService``
- ``StartFindService``
- ``OfferService``
- ``StopOfferService``

.. _CONFIGURATION_ALLOC_MODE_LISTENER_THREADS:

****************************************
Allocation mode for the Listener Threads
****************************************

Each connection between 2 processes use a listener thread per process. These threads can be preallocated at startup in order to avoid dynamic memory allocation after kRunning is reported.

Configuring the Listener Threads for someip_domain_gateway
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
In order to configure the Listener Threads for the someip_domain_gateway, you need to have a process defined for it in the arxml file. Configuring is done by setting the parameter connectionThreadpoolSize for the someip_domain_gateway process:
    - in case connectionThreadpoolSize is not configured, or is set to 0, the listener threads will be created dynamically at new connection requests. In this case the threads will be marked with the name `ara_com_conn_th`.
    - in case connectionThreadpoolSize is bigger then 0, a number of listener threads equal with the value provided will be created at the startup of the someip_domain_gateway process.

Configuring the Listener Threads for user-process
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
You can configure the allocation mode for Listener Threads by setting the parameter `connectionThreadpoolSize` per process:
    - in case connectionThreadpoolSize is not configured, or is set to 0, the listener threads will be created dynamically at new connection requests. In this case the threads will be marked with the name `ara_com_conn_th`.
    - in case connectionThreadpoolSize is bigger then 0, a number of listener threads equal with the value provided will be created at the startup of the SD Runtime.

Configuring the Listener Threads for arapipcd
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
The allocation mode of listener threads in arapipcd can be controlled using the environment variable ``PIPC_PREALLOCATE_THREADS``:
    - in case ``PIPC_PREALLOCATE_THREADS`` is set to ON, the listener threads will be started at the startup of the daemon.
    - in case ``PIPC_PREALLOCATE_THREADS`` is set to OFF, listener threads will be started at new connection requests.
    - in case ``PIPC_PREALLOCATE_THREADS`` is not set, the default option will be used which is dynamic allocation.
The number of preallocated threads is static and corresponds to the maximum number of processes managed by AraOnPipcd daemon, for more details see :ref:`ARAONPIPCD_BOUNDARIES`.
