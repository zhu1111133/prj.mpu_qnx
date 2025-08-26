##########################
Manifest Front End
##########################

.. sw_comp::  Manifest Front End
   :id:  SC_EXM_MFE
   :status: accepted

   .. uml:: diagrams/sw_comp_mfe.puml

.. uml:: diagrams/ClassDiagram-manifest_front_end.puml 

**Detailed Design**: :cpp:class:`exm::mfe::ManifestFrontEnd`

***************************
Design Decisions
***************************

.. des_dec:: Logger
    :id: DD_EXM_MFE
    :status: accepted
    :relates_to: SC_EXM_MFE

    Holds the cached machine manifests (FGs, RGs, …) into the execution manager’s memory (initialization is done at startup).

    For the execution manifest related configuration: mfe maintains a map between the internal :cpp:class:`exm::AppInstId` and the actual.

    The MFE provides all information to the other components.

.. des_dec:: Resource groups
    :id: DD_RESOURCE_GROUPS
    :status: accepted
    :relates_to: SC_EXM_MFE, SC_EXM_PRD_QNX, SC_EXM_PRD_LINUX

    The ExM always contains at least one resource group (name: “MachineResourceGroup”, auto created by MFE). 
    This is the initial resource group. Each Process that is not explicitly assigned to a resource group belongs to the 
    MachineResourceGroup. The ExM Daemon Process belongs to the MachineResourceGroup.

***************************
Satisfies Requirements
***************************

.. needtable::
    :filter: type == "sw_req" and "SC_EXM_MFE" in satisfied_by
    :style: table
    :columns: id;content

***************************
Tested by
***************************
.. needtable::
    :filter: type == "test_spec" and "SC_EXM_MFE" in tests
    :style: table
    :columns: id;status

   