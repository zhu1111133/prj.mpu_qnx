.. _manifest_front_end:

##########################
Manifest Front End
##########################

.. sw_comp::  Manifest Front End
   :id:  SC_EXM_MFE
   :status: accepted

Holds the cached machine manifests (FGs, RGs, …) into the execution manager’s memory (initialization is done at startup).

For the execution manifest related configuration: mfe maintains a map between the internal :cpp:class:`exm::AppInstId` and the actual.

The MFE provides all information to the other components.

.. uml:: diagrams/sw_comp_mfe.puml

The following class diagram shows an overview of the ManifestFrontEnd class structure:

.. uml:: diagrams/ClassDiagram-mfe_simplified.puml

**Provided Interface:**
    * :cpp:class:`exm::IFuncGroupData`
    * :cpp:class:`exm::IResourceGroupData`
    * :cpp:class:`exm::IConfigGetter` implementation in: :ref:`Config Loader<config_loader>`

**Required Interface:**
    * :cpp:class:`exm::fga::IFuncGroupStaticDataAccessor`
    * :cpp:class:`exm::fga::IFuncGroupUniqueIdTranslator` 
    * :cpp:class:`exm::apl::IAppInstPropertiesAccessor`
    * :cpp:class:`exm::prd::IExecInstanceStaticDataAccessor`
    * :cpp:class:`exm::prd::IResourceGroupStaticDataAccessor`
    * :cpp:class:`exm::ldr::ILoaderRegistrar`
    * :cpp:class:`exm::em::IEarlyAppAccessor`
    * :cpp:class:`exm::fga::IShutdownAccessor`
    * :cpp:class:`exm::log::ILogStaticDataAccessor` 
    * :cpp:class:`exm::cfgldr::IFunctionDependencies`

**Detailed Design:** 
    * :cpp:class:`exm::mfe::ManifestFrontEnd`
    * :cpp:class:`exm::mfe::Database`
    * :cpp:class:`exm::mfe::FuncGroupData`
    * :cpp:class:`exm::mfe::ResourceGroupData`
    * :cpp:class:`exm::mfe::DependencyVerifier`
    * :cpp:class:`exm::utils::IMutex`
    * :cpp:class:`exm::pdbp::ProcessDataBaseProvider`
    * :cpp:class:`exm::cfgldr::FlatCfgUtils`
    * :cpp:class:`exm::cfgldr::ConfigGetter`

The following sequence diagram illustrates how the ManifestFrontEnd class participates in the interactions between UCM, EXM, and PHM
in the context of loading a configuration during system startup or update session.

.. uml:: ../../../../docs/software_analysis/diagrams/EM_Ucm_Interaction_Sequence.puml
    :scale: 50%

***************************
Design Decisions
***************************

.. des_dec:: Logger
    :id: DD_EXM_MFE
    :status: accepted
    :relates_to: SC_EXM_MFE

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

   