Fault Tolerance
===============


Introduction
------------

**What is Fault-Tolerance?**

The method of coping with faults within a large-scale software system is termed fault tolerance.

The model adopted for *Execution Management* is outlined in `DOC_IEEEDependability`_.

This section provides context to the application of fault tolerance concepts with respect to *Execution Management* and perspective on how this contributes in overall platform instance's dependability.

Platform-wide Service Oriented Architecture fault tolerance aspects are outside the scope of this document and are not further addressed.


Scope
-----

*Execution Management* has a crucial influence on overall system behavior of the *AUTOSAR Adaptive Platform*.

The effect of erroneous functionality, within *Execution Management* can have very different severity depending on operational mode and fault type. For example, a fault identified by *Execution Management* may have a local effect, influencing an independent process only, or may become a root cause for a *Machine* wide failure.

It is therefore necessary not to specify only correct behavior but also to introduce alternative behavior in case of deviations.

Such mechanisms address a broad spectrum of concerns that emerge during *Machine* and *process* Life Cycle Management.

The *AUTOSAR Adaptive Platform* architecture is composed of two levels; *Application* and *Platform Instance*. The *Application* level constitutes cooperative *Applications* intended to satisfy overall system's needs and objectives and represents a service level in vehicle context. The *Platform Instance* level as a reusable asset providing basic capabilities and platform level services. Fault tolerance within *Execution Management* is therefore required to handle both levels.


Threat Model
------------

The main threats which leading to incorrect behavior of software - whether *Application* or *Platform Instance* - is the presence of systematic defects or faults i.e. those incorporated during design phase and remaining dormant untill deployment. Other sources of faults include physical faults, e.g. random hardware failures, that might influence resource allocation and correct execution, and interraction faults which can be a source for incorrect state transition requests.

.. _`General Fault Tolerance scheme.`:

.. figure:: img/FaultErrorFailure.png
   
   General Fault Tolerance scheme.
   
From the perspective of *Execution Management*, fault activation occures when resulting *Function Group State* or combination of such is requested. Due to the different nature of faults, these can lead to various types of deviations from expected functional behavior and finally result in erroneous system functionality either in terms of correct computational results or timing response.

In general, the implementation of fault tolerance mechanism is based on two consistent steps - *Error Detection* and subsequent *Error Recovery*. The major focus of *Error Detection* during *Design Phase* activities and thus the focus of *Fault Tolerance* in this specification is on the analysis of potential *Failure Modes* and the consequent error detection mechanisms that should later be incorporated into the implementation.

In contrast, *Error Recovery* consists of actions that should be taken in order to restore the system's state where the system can once again perform correct service delivery. Binding of *Error Detection* and *Recovery Actions* should be a subject of platform wide fault tolerance model.

**Remark:**\ The remainder of this section is the subject for elaboration for the next release of this specification. Provision for fault-tolerance mechanisms will consider possible faults, how they can lead to errors within *Execution Management* and the mechanisms that are introduced to ensure error detection.


Execution Management internal Error handling
--------------------------------------------

From System design point of view it is useful to have an `Execution Management`_/OS internal Unrecoverable State, which can be entered by `Execution Management`_ when it has no other course of action. The Unrecoverable State is only triggered by `Execution Management`_.

.. sw_req:: On entry to the Unrecoverable State,
   :id: SWS_EM_02032
   :status: accepted
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by: "todo"
   
   `Execution Management`_ shall invoke a pre-cleanup action.
   
   (`RS_EM_00150`_)
   
   .. verify:: <VC Head> "todo"
      :id: VC_SWS_EM_02032
      
      <Verification criteria text> "todo"
   
.. sw_req:: After execution of the pre-cleanup action,
   :id: SWS_EM_02033
   :status: accepted
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by: "todo"
   
   all `process`_ managed by `Execution Management`_ shall be shutdown.
   
   (`RS_EM_00150`_)
   
   .. verify:: <VC Head> "todo"
      :id: VC_SWS_EM_02033
      
      <Verification criteria text> "todo"
   
.. sw_req:: After all process managed by Execution Management terminated,
   :id: SWS_EM_02034
   :status: accepted
   :safety_level: ASIL-B
   :securityrelevant: False
   :tags: vrte
   :satisfied_by: "todo"
   
   a post-cleanup action shall be called.
   
   (`RS_EM_00150`_)
   
   .. verify:: <VC Head> "todo"
      :id: VC_SWS_EM_02034
      
      <Verification criteria text> "todo"
   
The mechanism for invoking pre- and post-cleanup function is Platform specific. There is no requirement on which actions should be taken at each stage.

