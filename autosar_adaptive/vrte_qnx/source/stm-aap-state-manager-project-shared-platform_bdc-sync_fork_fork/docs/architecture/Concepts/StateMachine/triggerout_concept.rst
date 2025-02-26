.. _triggerout_state_machine_notification_concept:

TriggerOut StateMachine Notification concept
---------------------------------------------

As for AUTOSAR 23-11, the way how an *Adaptive* (*Platform*) *Applications* can retrieve information about the current states from 
*StateMachines* and *FunctionGroups* is done via the *TriggerOut_XXXX* service interface.

.. info::
    Since the xAAP solution is based on the AUTOSAR 21-11 model, the ARXML configuration for the notifications needs to be done 
    by defining the Service Interface as per AUTOSAR 21-11, and referencing it to the StateMachine via Admin-Data.
    Here some references to the AUTOSAR 23-11 model for StateMachine notifications :need:`TPS_MANI_01392`, :need:`constr_10388`, 
    :need:`constr_10391`, and FunctionGroupState notifications :need:`constr_10389`.

.. warning::
    **IMPORTANT deviation from the TriggerOut_xxx service interface defined by AUTOSAR**

    The xAAP solution defines one service interface with the name *TriggerOut_StateMachine* and one with the name *TriggerOut_FunctionGroup*.

-------------------------------------
TriggerOut concept for StateMachines 
-------------------------------------

AUTOSAR allows to configure as many *TriggerOut_XXX* service interfaces as *StateMachines*, since **each service interface has a different name**.
See :need:`SWS_SM_91008`, this approach brings several disadvantages to the user and the implementation:

Disadvantages:

- higher effort for the user during the ARXML configuration phase
- at the stm-daemon compilation time, it is impossible to know the names of the *StateMachines* used in each future project, 
    - 1) the user has to create as many *Plugins* as *StateMachines*; 
    - 2) compile them in order to get shared libraries (*plugins*) and 
    - 3) deploy them into the target, in order that the stm-daemon can load them at runtime.

Therefore the xAAP STM solution offers a more straight forward configuration of StateMachine notifications.
For each configured *StateMachine* the following actions are needed:

1. The User needs to prepare the *proxy*/*proxies* for the service interface *TriggerOut_StateMachine* (see :need:`SWS_SM_91008`)
1. The User needs to define the *InstanceID* for each service interface (following AUTOSAR 21-11 configuration).
2. The User needs to add a mapping between the service interface instance and the *StateMachine* which shall provide the state change notifications (Admin-Data solution. Please see below example).

Internally the StateManagement will ensure:

- to automatically generate one *Skeleton* with the name *TriggerOut_StateMachine* per found *StateMachine* in the ARXML configuration. 
- to automatically generate glue code between the *Skeleton* and the internal logic from the *StateManagement*.
- to offer the service interface instance when the *StateMachine* is started (see :need:`SWS_SM_00618`).
- to notify to the service interface *Proxies* whenever the *StateMachine* changes from state (see :need:`SWS_SM_00020`, :need:`SWS_SM_00616`, :need:`SWS_SM_00617`).

The following simplified diagram shows the above relationships.

.. uml:: diagrams/component/statemachine_triggerout.puml


**ServiceInstance to StateMachine mapping**

The creation of the ServiceInterface *TriggerOut_StateMachine* as well as the needed deploy elements for the 
*ProvidedSomeipServiceInstance* follows the AUTOSAR 21-11 ARXML modelling.

The relevant parts are shown as example for a TriggerOut interface for the StateMachine *Controller*.

The *InstanceID* can be found inside the **ProvidedSomeipServiceInstance**.

.. code-block:: xml

    <AR-PACKAGE>
        <SHORT-NAME>ServiceInstances</SHORT-NAME>
        <ELEMENTS>
            <PROVIDED-SOMEIP-SERVICE-INSTANCE>
                <SHORT-NAME>TriggerOut_StateMachine_Controller</SHORT-NAME>
                <SERVICE-INTERFACE-DEPLOYMENT-REF DEST="SOMEIP-SERVICE-INTERFACE-DEPLOYMENT">.....</SERVICE-INTERFACE-DEPLOYMENT-REF>
                <SD-SERVER-CONFIG-REF DEST="SOMEIP-SD-SERVER-SERVICE-INSTANCE-CONFIG">.......</SD-SERVER-CONFIG-REF>
                <SERVICE-INSTANCE-ID>123456</SERVICE-INSTANCE-ID>
            </PROVIDED-SOMEIP-SERVICE-INSTANCE>

..

**Notification to StateMachine mapping**

The mapping between the *StateMachine* *Controller* and a service instance of the *TriggerOut_StateMachine* service interface is done as *AdminData*.

.. note:: Each mapping StateMachine<->TriggerOut_StateMachine[Instance] needs its own *StateManagementStateNotification* Admin-Data block.

.. code-block:: xml

    <GENERIC-MODULE-INSTANTIATION>
        <SHORT-NAME>StmModuleInstantiation_PrpClass1</SHORT-NAME>    <--- mandatory name
        <ADMIN-DATA>
            <SDGS>
                <SDG GID="xAAP">
                    <SDG-CAPTION>
                        <SHORT-NAME>xAAP</SHORT-NAME>
                    </SDG-CAPTION>
                    <SDG GID="STM">
                        <SDG-CAPTION>
                            <SHORT-NAME>STM</SHORT-NAME>
                        </SDG-CAPTION>
                        <SDG GID="StateManagementStateNotifications">
                            <SDG-CAPTION>
                                <SHORT-NAME>StateManagementStateNotifications</SHORT-NAME>
                            </SDG-CAPTION>
                            <SDG GID="StateManagementStateNotification">
                                <SDG-CAPTION>
                                    <SHORT-NAME>StateManagementStateNotification_Controller</SHORT-NAME>
                                </SDG-CAPTION>
                                <SDG GID="NotificationServiceReference">
                                    <SDG-CAPTION>
                                        <SHORT-NAME>NotificationServiceReference_Controller</SHORT-NAME>
                                    </SDG-CAPTION>
                                    <SDX-REF DEST="PROVIDED-SOMEIP-SERVICE-INSTANCE">/ServiceInstances/TriggerOut_StateMachine_Controller</SDX-REF>
                                </SDG>
                                <SD GID="StateMachineReference">Controller</SD>
                            </SDG>
                        </SDG>

..

**Notifications based on AUTOSAR**

The specific moment when the notifications are sent, as well as its content follows the AUTOSAR 23-11 specifications.

.. uml:: diagrams/sequence/statemachine_notifications.puml


.. _triggerout_functiongroup_notification_concept:

-------------------------------------
TriggerOut concept for FunctionGroups
-------------------------------------

.. warning:: IMPLEMENTATION PLANNED AFTER RELEASE R24-03.

Analog to the notification mechanisms for *StateMachine*, the *FunctionGroups* can also be monitored by Adaptive Applications via the 
*TriggerOut_FunctionGroup* service interface.

The configuration to be given by the user as well as the actions performed by the *StateManagement* are the same as depicted in the 
previous chapter, but in this case the *FunctionGroups* are the main focus.

The following simplified diagram shows the mentioned relationships.

.. uml:: diagrams/component/funcgroup_triggerout.puml

**ServiceInstance to FunctionGroup mapping**

The creation of the ServiceInterface *TriggerOut_FunctionGroup* as well as the needed deploy elements for the 
*ProvidedSomeipServiceInstance* follows the AUTOSAR 21-11 ARXML modelling.

The relevant parts are shown as example for a *TriggerOut_FunctionGroup* interface for the *FunctionGroup* *MachineFG*.

The *InstanceID* can be found inside the **ProvidedSomeipServiceInstance**.

.. code-block:: xml

    <AR-PACKAGE>
        <SHORT-NAME>ServiceInstances</SHORT-NAME>
        <ELEMENTS>
            <PROVIDED-SOMEIP-SERVICE-INSTANCE>
                <SHORT-NAME>TriggerOut_FunctionGroup_MachineFG</SHORT-NAME>
                <SERVICE-INTERFACE-DEPLOYMENT-REF DEST="SOMEIP-SERVICE-INTERFACE-DEPLOYMENT">.....</SERVICE-INTERFACE-DEPLOYMENT-REF>
                <SD-SERVER-CONFIG-REF DEST="SOMEIP-SD-SERVER-SERVICE-INSTANCE-CONFIG">.......</SD-SERVER-CONFIG-REF>
                <SERVICE-INSTANCE-ID>987654</SERVICE-INSTANCE-ID>
            </PROVIDED-SOMEIP-SERVICE-INSTANCE>

..

**Notification to FunctionGroup mapping**

The mapping between the *FunctionGroup* *MachineFG* and the instance of the *TriggerOut_FunctionGroup* service interface is done as *AdminData*.

.. note:: Each mapping FunctionGroup-TriggerOut_FunctionGroup[Instance] needs its own *FunctionGroupStateNotification* Admin-Data block.

.. code-block:: xml

    <GENERIC-MODULE-INSTANTIATION>
        <SHORT-NAME>StmModuleInstantiation_PrpClass1</SHORT-NAME>       <--- mandatory name
        <ADMIN-DATA>
            <SDGS>
                <SDG GID="xAAP">
                    <SDG-CAPTION>
                        <SHORT-NAME>xAAP</SHORT-NAME>
                    </SDG-CAPTION>
                    <SDG GID="STM">
                        <SDG-CAPTION>
                            <SHORT-NAME>STM</SHORT-NAME>
                        </SDG-CAPTION>
                        <SDG GID="FunctionGroupStateNotifications">
                            <SDG-CAPTION>
                                <SHORT-NAME>FunctionGroupStateNotifications</SHORT-NAME>
                            </SDG-CAPTION>
                            <SDG GID="FunctionGroupStateNotification">
                                <SDG-CAPTION>
                                    <SHORT-NAME>FunctionGroupStateNotification_MachineFG</SHORT-NAME>
                                </SDG-CAPTION>
                                <SDG GID="NotificationServiceReference">
                                    <SDX-REF DEST="PROVIDED-SOMEIP-SERVICE-INSTANCE">/ServiceInstances/TriggerOut_FunctionGroup_MachineFG</SDX-REF>
                                </SDG>
                                <SDG GID="FunctionGroupReference">
                                    <SDX-REF DEST="MODE-DECLARATION-GROUP-PROTOTYPE">/FunctionGroupSets/FunctionGroupSet/MachineFG</SDX-REF>
                                </SDG>
                            </SDG>
                        </SDG>

..

**Notifications for FunctionGroups in runtime**

The specific moment when the notifications are sent, as well as its content is not yet specified by AUTOSAR 23-11. This is an xAAP solution.

.. uml:: diagrams/sequence/functiongroup_notifications.puml