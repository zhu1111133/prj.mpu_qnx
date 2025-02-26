Configuration
=============

.. config:: phm__<SWCL>_flatcfg.bin
    :id: CFG_PHM_DAEMON_SWS
    :status: accepted
    :cfg_type: file
    :realized_by: SC_BOSCH_VRTE_SAF_FACTORY

    | **Description:**

    PHM daemon configuration specifying processes and supervisions for a single software cluster, based on the definitions of 
    AUTOSAR TPS_ManifestSpecification. Such configuration file is generated via vrte tooling for every SoftwareCluster that has 
    at least one supervision configured. No configuration file is required for a SoftwareCluster that has no supervision configured.

    | **Integration:**

    :need:`CFG_PHM_DAEMON_SWS` must be deployed to the path defined by environment variable "ECUCFG_ENV_VAR_ROOTFOLDER".
    for more configuration hints please refer to :ref:`sect:configuration_and_integration` and for a detailed overview please 
    refer to :ref:`ManifestSpecification<TPS_ManifestSpecification>`.


.. config:: phmcore__<SWCL>_flatcfg.bin
    :id: CFG_PHM_MACHINE_SWS
    :status: accepted
    :cfg_type: file
    :realized_by: SC_BOSCH_VRTE_SAF_FACTORY

    | **Description:**

    PHM daemon configuration specifying PHM daemon properties such as:

    * buffer sizes
    * periodicity
    * watchdog configuration

    This configuration may optionally exist at most once per Machine.
    If this configuration file is not provided, phm daemon will work with reasonable default values.

    | **Integration:**

    :need:`CFG_PHM_MACHINE_SWS` must be deployed to the path defined by environment variable "ECUCFG_ENV_VAR_ROOTFOLDER".
    for more configuration hints please refer to :ref:`daemon_config_detail` and for a detailed overview please 
    refer to :ref:`additional_config_parameters`

.. config:: phm_<Process>_<SWCL>_flatcfg.bin
    :id: CFG_PHM_PROCESS_SWS
    :status: accepted
    :cfg_type: file
    :realized_by: SC_BOSCH_VRTE_SAF_FACTORY

    | **Description:**

    Process-specific phm configuration specifying the SupervisedEntity instances used in an application process.
    This configuration is required by an application process using :need:`PUB_ARA_PHM_SUPERVISEDENTITY`.

    | **Integration:**

    :need:`CFG_PHM_PROCESS_SWS` must be deployed to the path defined by environment variable "ECUCFG_ENV_VAR_ROOTFOLDER".
    for more configuration hints please refer to :ref:`daemon_config_detail` and for a detailed overview please 
    refer to :ref:`ManifestSpecification<TPS_ManifestSpecification>`.