*******************************
Delivery Notes State Management
*******************************

=============
Release 23-06
=============
--------------
New feature(s)
--------------

**FMEA findings - fixed**

- FGM is now able to process multiple FG's state change requests in parallel (one eventloops per function group)
- RecoveryAction result is now considered at STM response to PHM 
- STM-daemon does not reach "kRunning" when configuration is not read completely
- FunctionGroup state change request caused by NetworkManagement or external Triggers are rejected when the MachineFG is in unrecoverable state
- Update procedure will not be interrupted by NM caused FG state changes anymore
- PrepareUpdate session will be rejected when PlatformFG is in the "Update list"
- Update session is prevented when Persistency can not be initialized
- Alive Supervision adaptation regarding expectedAliveIndications per ReferenceCycle

--------------
Defect fix(es)
--------------
- n.a.

-------------
Minor changes
-------------

- alternative logging/tracing into files in parallel to DLT to overcome DLT instabilities
- changed ara::com interface threading attribute from "concurrenting" to "single thread" in order to reduce number of created threads by STM
- Make file improvements

=============
Release 23-04
=============
--------------
New feature(s)
--------------

- STM Alive Supervision checkpoint reporting including supervision of STM subcomponents
- stm-project-if package is now created from an extra repository "stm-project-shared-platform-if"

--------------
Defect fix(es)
--------------
- n.a.

-------------
Minor changes
-------------

- some SCA warnings fixed, but still many warnings left
- OSM plugin refactored 
- transfer hardcoded timeout values into configuration


=============
Release 23-01
=============
--------------
New feature(s)
--------------

- Error-reactions based on ExM ErrorResult when changing Function Group state (error reactions at any point in time is not possible due to missing parts in ExM)
- PHM RecoveryActionHandling finalized
- Interaction with Network Management -> NetworkState Interface + changing FG states with respect to Networkstates and vice versa

--------------
Defect fix(es)
--------------
- n.a.

-------------
Minor changes
-------------

- introduction of a new pytatoo test base class
- first implementation of specific test configuration (timeout value)
- component tests for configuration subcomponent, StartupManager and ComponentManager added
- several QT's updated
- support for dynamic consideration of FG's in Diagnostic Monitor added
  
=============
Release 22-11
=============
--------------
New feature(s)
--------------

- Business Implementation of ECUResetRequest functionality

--------------
Defect fix(es)
--------------
- n.a.

-------------
Minor changes
-------------

- Semantic Versioning introduced
- improvement of testframework usability for qualification Tests
- component tests for FGM and persistency added
- AR20-11 specific code removed

=============
Release 22-08
=============
--------------
New feature(s)
--------------

- Business Implementation of PHM Recovery Handling
- Migration to new testframework

--------------
Defect fix(es)
--------------
- n.a.

-------------
Minor changes
-------------

- Refactoring of FGM- CM- and OSM plugins
- Consistency of used thread model (std:thread vs. exm:thread) established
- Adaptation to COM:PIPC framework
- Concept elaboration for STM Alive Supervision

