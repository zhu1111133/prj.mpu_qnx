********************
Handling TP messages
********************

Overview
________

Main problem concerning TP messages is related to the UDP protocol,
and by default inherits unreliability. There might be issues receiving the packets;
we faced issues concerning receiving all the TP packets, more
precisely packets were lost at the time of the transfer.

Issues encountered on SOME/IP
_____________________________

**Issue 1**. This occured when we tried to send 10Kb of data (it was an event)
through the socket. Data was not received properly on the peer's side (i.e. not all the packets were received).

**Issue 2**. There was another problem, same issue as above, concerning receiving 1MB of vector data that was not received
properly.

Possible solutions for Issue 1
##############################

* Try to increase the separation time, measured in seconds. This will help to increase the delay between 2 segments that are sent.

You can modify this parameter in the arxml file (*<path_to_your_test>/cfg/ar_21_11/sample_app_deployment/com_app-interface_deployment.arxml*) in the configuration. 

**Hint**. You will find each arxml file containing the configuration in the cfg/ar_21_11/sample_app_deployment folder.

.. code:: shell

     <ELEMENTS>
        <SOMEIP-SERVICE-INTERFACE-DEPLOYMENT>
            <SHORT-NAME>someip_svcif_deployment</SHORT-NAME>
            <EVENT-DEPLOYMENTS>
                <SOMEIP-EVENT-DEPLOYMENT>
                  <SHORT-NAME>brakeEvent</SHORT-NAME>
                  <EVENT-REF DEST="VARIABLE-DATA-PROTOTYPE">/aubist/com_app/radarSwcInterface/brakeEvent</EVENT-REF>
                  ...
                  <SEPARATION-TIME>0.0</SEPARATION-TIME>
                  ...
                </SOMEIP-EVENT-DEPLOYMENT>
                ...
            </EVENT-DEPLOYMENTS>
            ...
        </SOMEIP-SERVICE-INTERFACE-DEPLOYMENT>
     </ELEMENTS>
     
`Snippet 1:  Tuning standard parameters example (deployment)`


For example, with this value for the separation time, procedure works fine for 
10KB of data but fails for 1MB of data. So, further configuration is needed for parameters according to user's needs.


**Performance improvement**. Also, you can tune the `so_rcv_buf` parameter in order to achieve performance, within
the provided service instance:

.. code:: shell

       <AR-PACKAGE>
            <SHORT-NAME>ServiceInstances</SHORT-NAME>
            <ELEMENTS>
                <PROVIDED-SOMEIP-SERVICE-INSTANCE>
                    <SHORT-NAME>radar_ProvidedIpcServiceInstance</SHORT-NAME>
                    <ADMIN-DATA>
                        <SDGS>
                            <SDG GID="DSOMEIP-CONFIG">
                                <SD GID="so_rcv_buf_for_unreliable_port">1238</SD>
                                <SD GID="so_rcv_buf_for_reliable_port">1239</SD>
                            </SDG>
                        </SDGS>
                    </ADMIN-DATA>
                ...
                </PROVIDED-SOMEIP-SERVICE-INSTANCE>

`Snippet 2:  Tuning admin data parameters - ProvidedSomeipServiceInstance`

**Note** Tuning above parameters involves tuning also `SEPARATION-TIME` (idea is, in the cases presented, to have, on the others, small value for `SEPARATION-TIME` and big value for `so_rcv_buf`).

* Settings above work fine on Linux, but as an alternative, if you use QNX operating system, you can try to apply the following QNX settings on the command line prompt:

.. code:: shell
    
    sysctl -w kern.sbmax=6000000
    sysctl -w net.inet.udp.sendspace="5000000"
    sysctl -w net.inet.udp.recvspace="5000000"

Behavior in this case was similar to the previous solutions were tests ran on Linux.

Please keep in mind that the *recvfrom* and *sendto* are a lot slower on QNX operating system
than on Linux, please see `following documentation <https://dev.azure.com/bosch-denso-common/VRTE-Communication/_wiki/wikis/VRTE-Communication.wiki/9342/QNX-slow-socket-issue#>`_.

**Important**. Please note that the QNX settings that were configured above, were applied for
all the sockets used on the system (i.e. both multicast and unicast sockets).


Solution for Issue 2
####################

Setting *udp_maximum_receive_buffer_size* (measured in MB -- megabyte) to an appropriate value
fixes this problem. You have to look on the configuration and set the parameter to an appropiate value.

Basically, one needs to add this configuration:

.. code:: shell

    <MACHINE-DESIGN>
        <SHORT-NAME>MachineDesign_MA2</SHORT-NAME>
        <ADMIN-DATA>
            <SDGS>
                <SDG GID="DSOMEIP CONFIG">
                    <SD GID="udp_maximum_receive_buffer_size">100</SD>
                </SDG>
            </SDGS>
        </ADMIN-DATA>
    </MACHINE-DESIGN>

`Snippet 3:  Tuning admin data parameters - MachineDesign`

One additional remark would be to pay special attention to the payload size and size 
after serialization so it would not exceed the maximum buffer size.

On the other hand, by configuring a big value for buffer, on QNX, this could lead to some feature timing issues. Please check the example with\: :doc:`performance_measurements/linux_qnx_reserve`. So, the recommendation is to configure a reasonable value, that is close to the payload to avoid timing issues on QNX.

For any problem you are facing with TP, you need to take into account multiple parameters that can be configured (both admin data and standard parameters) in the ARXML files.

The next section illustrates all the UDP-related parameters that are useful also for TP messages, that can be configured according to your needs.

SOME/IP TP/UDP CONFIGURATIONS PARAMETERS: Description and usage
_______________________________________________________________


.. csv-table::
    :file: TP-PARAMETERS-DESCRIPTIONS.csv
    :encoding: utf-8
    :header-rows: 1
    :keepspace:
    :widths: auto

*[1] The corresponding name from ARXML configuration*
*[2] Default value in case no value is provided in ARXML configuration (only for optional parameters)*
*[3] The unit of measure after value is loaded into the system from the configuration*

**Important. Please note that the table above is only informative; depending on the problem you are facing, there might be multiple changes involved for multiple UDP parameters listed above!**

The parameters belonging to `SomeIpServiceInstanceToMachineMapping` class (e.g. `UDP-COLLECTION-BUFFER-SIZE-THRESHOLD`) can be tuned as follows, in the com_fusion/radar_app_instance files:

.. code:: shell
    
    <AR-PACKAGE>
        <SHORT-NAME>instance</SHORT-NAME>
            <AR-PACKAGES>
                <AR-PACKAGE>
                    <SHORT-NAME>ServiceInstanceToMachineMappings</SHORT-NAME>
                    <ELEMENTS>
                        <SOMEIP-SERVICE-INSTANCE-TO-MACHINE-MAPPING>
                            <SHORT-NAME>MachineDesign_MA1_SSITMM</SHORT-NAME>
                            <UDP-COLLECTION-BUFFER-SIZE-THRESHOLD>129</UDP-COLLECTION-BUFFER-SIZE-THRESHOLD>
                        </SOMEIP-SERVICE-INSTANCE-TO-MACHINE-MAPPING>
                    </ELEMENTS>
                </AR-PACKAGE>
            </AR-PACKAGES>
    </AR-PACKAGE>

*Snippet 4: Tuning parameters belonging to ServiceInstanceToMachine class*

Besides that, for each method, parameters belonging to `SomeipCollectionProps` class (e.g. `UDP-COLLECTION-TRIGGER` and `UDP-COLLECTION-BUFFER-TIMEOUT`) are also configurable, within the same files:

.. code:: shell

    <SERVICE-INTERFACE-DEPLOYMENT-REF DEST="SOMEIP-SERVICE-INTERFACE-DEPLOYMENT">/aubist/com_app/ServiceInterfaceDeployments/someip_svcif_deployment</SERVICE-INTERFACE-DEPLOYMENT-REF>
    <METHOD-REQUEST-PROPSS>
        <SOMEIP-METHOD-PROPS>
            <COLLECTION-PROPS>
                <UDP-COLLECTION-BUFFER-TIMEOUT>0.0</UDP-COLLECTION-BUFFER-TIMEOUT>
                <UDP-COLLECTION-TRIGGER>ALWAYS</UDP-COLLECTION-TRIGGER>
            </COLLECTION-PROPS>
        </SOMEIP-METHOD-PROPS>
    </METHOD-REQUEST-PROPSS>
    ...

*Snippet 5: Tuning parameters belonging to SomeipCollectionProps class*


Following the parameters presented above, their organisation (by reffering to their configuration mode and their localisation in the ARXML files) can be observed in the table
below.

.. csv-table::
    :file: TP-PARAMETERS-ORGANISATION.csv
    :encoding: utf-8
    :header-rows: 2
    :keepspace:
    :widths: auto

Other remarks
_____________


Comparing two scenarios (one where UDP was used for simple standard messages, and the other one where TP messages were involved), following difference was found:

* udp_maximum_receive_buffer_size : set to 100 for TP messages

But, depending on the nature of the problem that occurs, the above parameters shall be
checked and modified according to the requirements of fixing the problem.

Some benchmarks were created in order to measure the time of the execution,
in different scenarios by messages number and messages size, in the COM
repository.

As for messages types, there were sent both events and methods.
Each benchmark was tailored to send 1, 2, 6 and then 8
consecutive identical messages, for each event and for each size.

For these benchmarks, it is important to note that following parameters
were set appropiately in the configuration:

* event_separation_time was set to 0.001
* udp_maximum_receive_buffer_size was set to between 100 and 1000

**Performance improvement**. By increasing so_rcv_buf_for_unreliable_port admin data parameter value, up to 1000000, significant difference was observed in terms of performance and time execution.

In the benchmarks above, main idea was to minimize as much as possible the separation time
and to maximize as much as possible the buffer size and so_rcv_buf_for_unreliable_port, in order to achieve higher bandwith while transferring the segments.


Conclusions
___________

Following parameters should be tuned according to the user's needs:

* so_rcv_buf_for_unreliable_port
* udp_maximum_receive_buffer_size
* event_separation_time and method_separation_time_request; method_separation_time_response
* burstSize for events and methods

User needs to be aware of the problem that is encountered, and according to it, perform the necessary changes in terms of parameters values
by reffering to the presented tables in the first place.

Experimental tweaks and benchmarks were presented only for the purpose of some concrete examples and were done in order to fix the issues
that appeared all along, and to create some scenarios that simulates some real world use cases.
