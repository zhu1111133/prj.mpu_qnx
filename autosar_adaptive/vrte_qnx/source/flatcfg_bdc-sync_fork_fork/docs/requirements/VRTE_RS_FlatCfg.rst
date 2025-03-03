###############################
System specification of FlatCfg
###############################

This specification is written/maintained internally to have a specification for FlatCfg and to derive the SWS from it.


.. warning::
   This specification is not linked to from anywhere and cannot be navigated to in HTML.
   It should be linked or removed as soon as feasible.
   If you can see this warning in HTML, remove it.


***********************
Functional requirements
***********************

.. sys_req:: Efficient storage
   :id: VRTE_RS_FLATCFG_00001
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: VRTE_SWS_FLATCFG_00202

   :term:`FlatCfg` shall store the configuration data in a memory and runtime efficient way.

   .. verify:: Verify that data is not stored redundantly.
      :id: VC_VRTE_RS_FLATCFG_00001

      Covered by code review:

      - Check that smallest possible data types are used
      - Check that there is no redundant storage
      - Check that there is reuse (of data types and of the configured data, whereever possible)


.. sys_req:: Deployment/Binary type
   :id: VRTE_RS_FLATCFG_00002
   :status: accepted
   :safety_level: QM
   :securityrelevant: False

   :term:`FlatCfg` shall be implemented as header only library.

   **Info:** This is required as otherwise circular dependencies will occur.

   .. verify:: Verify Deployment/Binary type
      :id: VC_VRTE_RS_FLATCFG_00002

      Review of deliverable: Only headers shall be available.


.. sys_req:: AUTOSAR support
   :id: VRTE_RS_FLATCFG_00003
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: VRTE_SWS_FLATCFG_00001

   :term:`FlatCfg` shall support the datatypes/structures defined in Adaptive AUTOSAR TPS Manifest.

   .. verify:: Verify the supported types/structures
      :id: VC_VRTE_RS_FLATCFG_00003

      For each datatype defined in Adaptive AUTOSAR TPS Manifest a example shall be configured and successfully tested.


***************************
Non-functional requirements
***************************

.. sys_req:: Maintainability
   :id: VRTE_RS_FLATCFG_00004
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: VRTE_SWS_FLATCFG_00200

   :term:`FlatCfg` shall be maintainable.

   .. verify:: Verify Maintainability
      :id: VC_VRTE_RS_FLATCFG_00004

      Covered by code review:

      - Code is understandable (documentation)
      - Code is well structured


.. sys_req:: Exchangability
   :id: VRTE_RS_FLATCFG_00005
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: VRTE_SWS_FLATCFG_00201

   :term:`FlatCfg` shall be implemented with exchangability in mind.

   **Info:** While today the one solution is considered the best, tomorrow another might be better.
   FlatCfg shall be designed in a way to easily exchange parts of it to tak this into account.

   .. verify:: Verify Exchangability
      :id: VC_VRTE_RS_FLATCFG_00005

      Covered by code review: 

      - Clear separation of components.
      - No reinvention of the wheel.


.. sys_req:: Safety/Security
   :id: VRTE_RS_FLATCFG_00006
   :status: accepted
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: VRTE_SWS_FLATCFG_00002, VRTE_SWS_FLATCFG_00003

   :term:`FlatCfg` shall only be able read the data that is relevant for the current application.

   **That means:** 
   
      - It shall not be possible to access configuration data of an application from within another application.
      - It shall not be possible to modify any configuration from within an application.

   .. verify:: Verify Safety/Security
      :id: VC_VRTE_RS_FLATCFG_00006

      Pre-Condition: A setup with two applications is needed
      1. Try to access data from the other application via :term:`FlatCfg`.
      2. This access shall return with an error.
