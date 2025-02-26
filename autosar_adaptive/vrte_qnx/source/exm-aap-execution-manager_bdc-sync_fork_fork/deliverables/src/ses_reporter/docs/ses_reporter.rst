#############################
Supervised Entities Reporter
#############################

.. sw_comp:: Supervised Entities Reporter
    :id: SC_EXM_SES_REPORTER
    :status: accepted

    .. uml:: diagrams/ClassDiagram-ses_reporter.puml
    .. uml:: diagrams/ses_reporter_components.puml
    .. uml:: diagrams/ses_reporter_sequence.puml

**Detailed Design**: :cpp:class:`exm::ses::SesReporter`

***************************
Design  Decisions
***************************

.. des_dec:: Supervised Entities Reporter
    :id: DD_EXM_SES_REPORTER
    :status: accepted
    :relates_to: SC_EXM_SES_REPORTER

    The *Execution Management* has to be supervised by the *PHM* in the same way as any other safety relevant process within the
    *Adaptive Platform*. Therefore the *Execution Management* has to instantiate the :need:`PUB_ARA_PHM_REPORT_CHECKPOINT_EXM` in order
    to report the *Checkpoints* in the scope of any of the three supervisions (*AliveSupervision*, *DeadlineSupervision*, *LogicalSupervision*).

    Currently , only *AliveSupervision* is supported.
    
    This *Software Component* shall provide the needed implementation in order to collect any internal *CheckPoints* coming from the different
    *Execution Management* SoftwareComponents and to send those *CheckPoints* towards the *PHM* process via one *SupervisedEntity*.
    This is possible because the uniqueness of the different supervisions is guaranteed via their unique *InstanceSpecifiers*.

.. des_dec:: Report Checkpoint enable and disable status 
    :id: DD_EXM_SES_REPORT_CHECKPOINT_STATUS
    :status: accepted
    :relates_to: SC_EXM_SES_REPORTER

    *SesReporter* has status of reporting *Checkpoints* enable/disable.

    Considering unexpected termination of PHM daemon, application instance state of PHM process and status of reporting *Checkpoints* should be consistent.
    
    Therefore, when AppLancher receives the following events, be sure to call *SesReporter*.
    
    This ensures that there is no mismatch between the application instance state and the *Checkpoints* notification state.
 
    +---------------------------+-----------------------------------+
    | ApplicationLancher Event  | SesReporter method call           |
    +===========================+===================================+
    | running                   | enableNotification()              |
    +---------------------------+-----------------------------------+
    | terminating               | disableNotification()             |
    +---------------------------+-----------------------------------+
    | terminated                | disableNotification()             |
    +---------------------------+-----------------------------------+

    The *SesReporter* method should be had a structure that does not cause any problem even if it is called continuously.

.. des_dec:: Report checkpoints with periodic
    :id: DD_EXM_SES_REPORT_PERIODIC
    :status: accepted
    :relates_to: SC_EXM_SES_REPORTER

    When performing monitoring using *AliveSupervision*, it is necessary to periodically send *Checkpoints* notifications from the *SupervisedEntity* to the *PHM* daemon.
    
    In *Execution Management*, periodic *Checkpoints* notification is realized by calling SesReporter from *TimeoutServer*.

      Reason for decision
        - By sending a notification from *TimeoutServer*, it is possible to confirm the existence of the *Execution Management* daemon itself.
        - TimeoutServer is started after starting the *Execution Management* daemon and before starting the *PHM* daemon, so Report *Checkpoints* can be started reliably after *kRunning* is notified from *PHM*.

      Policy of implementation 
        - Whenever *TimeoutServer* periodic processing is performed, SesReporter's notifyCheckpoint() is called regardless of whether the *PHM* daemon is started.
        - *SesReporter* determines whether to perform *Checkpoints* notification based on the status of reporting *Checkpoints* enable/disable, and then performs *Checkpoints* notification if necessary.

      Starting and ending *Checkpoints* notifications
        - The initial value of status of reporting *Checkpoints* enable/disable is disabled at *Execution Management* starts, and then process status kRunning is received from PHM, Checkpoint will be notified at the next cycle after it is changed to valid.
        - *Checkpoints* will be notified for the first time in the next cycle after *kRunning* is received from *PHM*, so *Checkpoints* will be notified within MAX_POLING_TIME at most.
        - Obtain a *SupervisedEntity* instance at the time of the first *Checkpoints* notification, and then use the same instance to perform *Checkpoints* notifications until stop *Checkpoints* notification.


.. des_dec:: Configuration information that requires hardcoding
    :id: DD_EXM_SES_REPORTER_CONFIG
    :status: accepted
    :relates_to: SC_EXM_SES_REPORTER

    *SesReporter* uses *SupervisedEntity* to do *Checkpoints* notifications.
    
    In order to realize that function, you need to refer to Arxml configuration information during build.
    
    Arxml configuration information is referenced by generating, generate code using the *vrte_generate_phm* tool and including it.
    
    Therefore, the following information in the arxml configuration information is referenced in the form of hard-coded in *SesReporter*.
    
    Therefore, there is a restriction that it cannot be changed.

    These are the three elements that need to be hard-coded as *Execution Management*.
    
      - Header file name to include
      - Instance specifier for *SupervisedEntity*
      - name of *Checkpoints* for *AliveSupervision*
 
    The above content needs to reflect the following settings.

    - Executable
    .. code:: xml

       <EXECUTABLE>
         <SHORT-NAME>exm</SHORT-NAME>
         <ROOT-SW-COMPONENT-PROTOTYPE>
           <SHORT-NAME>RootSwComponentPrototype_exm</SHORT-NAME>
           <APPLICATION-TYPE-TREF DEST="ADAPTIVE-APPLICATION-SW-COMPONENT-TYPE">/exm_se0Interface/aap_se_RPorts</APPLICATION-TYPE-TREF>
         </ROOT-SW-COMPONENT-PROTOTYPE>
       </EXECUTABLE>

    ..

    - PhmsupervisedEntityInterface and AdaptiveApplicationSwComponentType
    .. code:: xml

       <SHORT-NAME>exm_se0Interface</SHORT-NAME>
       <ELEMENTS>
         <PHM-SUPERVISED-ENTITY-INTERFACE>
           <SHORT-NAME>se_alive_supervision_exm</SHORT-NAME>
           <CHECKPOINTS>
             <PHM-CHECKPOINT>
               <SHORT-NAME>TimeoutServerAliveCheck_0</SHORT-NAME>
               <CHECKPOINT-ID>0</CHECKPOINT-ID>
             </PHM-CHECKPOINT>
           </CHECKPOINTS>
         </PHM-SUPERVISED-ENTITY-INTERFACE>
         <ADAPTIVE-APPLICATION-SW-COMPONENT-TYPE>
           <SHORT-NAME>aap_se_RPorts</SHORT-NAME>
           <PORTS>
             <R-PORT-PROTOTYPE>
               <SHORT-NAME>se_alive_sup_exm_RPort</SHORT-NAME>
               <REQUIRED-INTERFACE-TREF DEST="PHM-SUPERVISED-ENTITY-INTERFACE">/exm_se0Interface/se_alive_supervision_exm</REQUIRED-INTERFACE-TREF>
             </R-PORT-PROTOTYPE>
           </PORTS>
         </ADAPTIVE-APPLICATION-SW-COMPONENT-TYPE>
       </ELEMENTS>

    ..

***************************
Satisfies Requirements
***************************

.. needtable::
    :filter: type == "sw_req" and "SC_EXM_SES_REPORTER" in satisfied_by
    :style: table
    :columns: id;content

***************************
Tested by
***************************
.. needtable::
    :filter: type == "test_spec" and "SC_EXM_SES_REPORTER" in tests
    :style: table
    :columns: id;status
