-------------------------------
StartupManager -SM- user manual
-------------------------------

**Introduction**

The StartupManager handles the activation of the not automatically started Function Groups in a configurable manner.
The StartupManager only handles the activation of Function Groups during the startup phase. The job of the StartupManager is done after the activation of the last startup related Function Group 
and any further control of Function Groups beyond the startup is out of the scope of the StartupManager.

**Available functionality**

* Checks if a startup related Function Group shall be activated at all.
* Activate the startup related Function Groups in a "configurable" order.
* Finish the StartupManager activities by handing over the Function Group control to the FunctionGroupManager.
* The decision if a Function Group shall be activated is taken on the basis of a central configuration database. 

.. warning::
  
  Current implementation only uses hardcoded startup configuration.
  The configuration is done during the software integration (Development Phase). The purpose of the configuration database is to be able to use one and the same software delivery for many different devices. 
 
* The activation order of the Function Groups is controlled via so-called synchronization points. There are two different types of synchronization points which StartupManager can handle:
    * Function Group and Component state synchronization points
    * Free definable synchronization points

* If none of the Function Groups depend on any of the synchronization points, then all Function Groups are activated immediately after another without further verification.
* After the StartupManager has activated the last of the configured Function Groups, it sends a “Startup Finished” notification to all clients which have registered to this property (see Register for “Startup Finished” updates). 
  Usually the FunctionGroupManager registers for a “Startup Finished” notification after which it takes over the control for all Function Groups.
* The activation order of Function Groups is controllable due to the following needs:
    * Certain functionalities of the system must be available earlier than others due to safety reasons (Rear View Camera, Distance Sensor Chimes) or due to reasons of reactivity and immediate feedback (Welcome Screen, Early Audio, Last User Context).
    * As the CPU resources are limited, it would be counterproductive to activate all Function Groups immediately after another with the intention to start the system in a smooth and continuous manner and the goal to perform the startup of the system as fast as possible. The fastest possible startup can only be achieved under consideration of the CPU power and the I/O bandwidth. Both of these resources should be used at their maximum but not beyond. This means only such a number of Function Groups should be activated in parallel which the CPU(s) is/are able to handle without:
        * temporarily suspending any of the related processes/threads
        * causing such a high I/O bandwidth that the related processes/threads are mainly busy with communication and have less time for computation
    * Usually it should be avoided that different Function Groups depend on each other in such a way that they only work as expected when they are activated in a defined order. 
      Nevertheless, the StartupManager is prepared for such a use case and can activate Function Group B after Function Group A if Function Group B would only working properly when Function Group A was activated before.

**improvement ideas**
 
By use of the configuration database, the same software can be adapted to different devices while having different project specific behaviors and/or support different hardware environments.
To further extend the flexibility of the configuration database, the StartupManager can apply a logical expression on the database items. 
Depending on the result of such a logical expression, the StartupManager determines if a Function Group shall be activated or not.

**Function Group synchronization points**

* The StartupManager only considers the state of other Function Groups (activated or not) to determine the activation order. 

.. figure::
    ../../../../../../docs/images/FG_Organization.png

The synchronization points are configurable for each Function Group. The below figure shows a Function Group *A* which is synchronized against the dependent Function Groups *B* and *C*.

.. figure:: 
    ../../../../../../docs/images/SyncPoint.png

* The Function Group synchronization points distinguish between different stages a Function Group can traverse during its startup.
* Function group state synchronization points :
    * 'FUNCTION_GROUP_ACTIVATED'
        * This stage is reached as soon as the dependent Function Groups (one or more) are successfully activated via the FunctionGroupManager.
        * *The activation of a Function Group is done via the Activate Function Group interface of the FGM.*
        * The StartupManager gets informed by the FunctionGroupManager each time a Function Group is activated. When the StartupManager detects that all dependent Function Groups are activated, it subsequently requests the activation of the synchronized Function Group.

**Free definable synchronization points**

* Are used to allow the StartupManager to control the activation of a Function Group on the basis of information from the outside of the StateManagement. 
  The StartupManager offers an interface for the free definable synchronization points via which components can indicate that they have executed an action which shall release a synchronization point 
  and thereby might lead to the activation of a synchronized Function Group.
* Are represented by a number of unique identifiers which shall have meaningful names to get an idea about their purpose. 
* Are defined by the individual components and they are incorporated into the StartupManager interface under the consideration that they must be unique.
* To be able to configure the activation order of the Function Groups without an unintentional configuration of a deadlock, it must be known which component of a Function Group is able to trigger which free definable synchronization point. 
  Without this knowledge it could happen that Function Group B is configured to be activated after a free definable synchronization point of Function Group A was reached, but Function Group A wasn't activated before Function Group B. 

.. note::
    * *It is in the responsibility of the person who configures the StartupManager to know which FG is able to trigger which free definable synchronization point.*
    * *There is no internal consistency check within the StartupManager to avoid waiting for a never triggered free definable synchronization point and thereby end up in a deadlock of the start-up.*
    * The verification if a free definable synchronization point is reached only happens once during the execution of the same startup sequence. 
      After a free definable synchronization point was reported as reached for the first time then any further reporting of the same free definable synchronization point will have no effect.

**How to configure** 

* Function Group declaration:
    All FGs need to have an instance of ``FGStartupConfiguration``:

    ``FGStartupConfiguration DefaultFG{"DefaultFG", EV_EH_SET_FG_STATE, "InitState"};`` 
    
* Define sync point in FG:  
    ``FGSyncPoint``: FG is successfully activated from Execution Manager (EXM). Example:
    
    ``DefaultFG.fgDependencies.emplace_back(FGSyncPoint{"SyncFG", FGSyncPoint::SyncPointType::kFGActivated});``

* Add to configuration    

    ``addToFGDatabase(DefaultFG);``

* Resolve a syncpoint
    Example:

    ``resolveFGSyncPoint(FGSyncPoint{"SyncFG", FGSyncPoint::SyncPointType::kFGActivated});``

**Function group activation order configuration variants**

* The StartupManager is able to apply different Function Group activation orders for different uses cases by the use of multiple activation order configurations. 
  Which of the activation order configuration variants shall be used is determined by so-called configuration variant selection parameters. 
  With each additional configuration variant selection parameter, the number of activation order configurations is multiplicative increasing.
  
**Order of Function Group activation**

* For SOTA functionality purpose, there's a new Function Group was introduced: ``PlatformFG``. This Function Group will contain UCM and Diag process.
* StartupManager now will handle 2 use cases:
    * With normal startup: ``MachineState`` will be started first, after that ``PlatformFG`` will be started and last ``DefaultFG`` will be started
    * With SOTA restart: Only ``PlatformFG`` will be started
* StartupManager also has to read the persistency in order to know whether the system is restarted due to SOTA
