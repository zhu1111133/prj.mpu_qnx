################################
Specification of log-cfg-adaptor
################################

   ========================== ================================
   Document Title             Specification of log-cfg-adaptor
   Document Owner
   Document Responsibility
   Document Identification
   Document Classifications
   Document status
   Part of AUTOSAR Standard   NO
   Part of Standard Release
   ========================== ================================


.. sw_req:: log-cfg-adaptor shall provide access to the LOG backend configuration.
   :id: SWS_LOG_CFG_ADAPTOR_0001
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_FLATCFG_ADAPTER_R21-11, PUB_LOG_CFG_IFACE

   The log-cfg-adaptor module shall offer APIs that allow DLT-Daemon access to the LOG backend configuration stored
   within the flatbuffers binary file.

   .. verify:: DLT-Daemon can access its flatbuffers configuration using log-cfg-adaptor
      :id: VC_SWS_LOG_CFG_ADAPTOR_0001

      Verify that DLT-Daemon is able to successfully load its flatbuffers configuration values via usage of :need:`PUB_LOG_CFG_IFACE`
      offered by :need:`SB_LOG-CFG-ADAPTOR`.


.. sw_req:: log-cfg-adaptor shall provide C-style wrapper interfaces around flatcfg APIs needed by the LOG backend process.
   :id: SWS_LOG_CFG_ADAPTOR_0002
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_FLATCFG_ADAPTER_R21-11, PUB_LOG_CFG_IFACE

   The log-cfg-adaptor module shall provide C-style wrapper interfaces around the C++ flatbuffers getter API, so they can
   be used by DLT-Daemon that is implemented in the C-language.

   .. verify:: DLT-Daemon can call the interfaces offered by log-cfg-adaptor
      :id: VC_SWS_LOG_CFG_ADAPTOR_0002

      Verify that DLT-Daemon is able to call the functions modelled as :need:`PUB_LOG_CFG_IFACE` & offered by :need:`SB_LOG-CFG-ADAPTOR`
      during initialization, by successfully reading its flatbuffers configuration values.


.. sw_req:: log-cfg-adaptor shall return same default configuration values if the actual configuration cannot be read.
   :id: SWS_LOG_CFG_ADAPTOR_0003
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_FLATCFG_ADAPTER_R21-11, PUB_LOG_CFG_IFACE

   log-cfg-adaptor shall return default configuration values if the actual configuration cannot be read.

   .. verify:: Verify retrieval of default configuration values
      :id: VC_SWS_LOG_CFG_ADAPTOR_0003

      Verify that DLT-Daemon receives the defined default-configuration values, when :need:`SB_LOG-CFG-ADAPTOR` is unable
      to successfully locate, open and read the LOG flatbuffers binary configuration files.


.. sw_req:: Restrict access to only configuration data associated with the LOG function-cluster
   :id: SWS_LOG_CFG_ADAPTOR_0004
   :status: verified
   :safety_level: QM
   :securityrelevant: False
   :satisfied_by: SC_FLATCFG_ADAPTER_R21-11, PUB_LOG_CFG_IFACE

   log-cfg-adaptor shall only provide access to the configuration data which is associated to the LOG function cluster.

   .. verify:: Verify that non-LOG configuration files are not accessible.
      :id: VC_SWS_LOG_CFG_ADAPTOR_0004

      Deploy a configuration file which is not associated with the LOG function-cluster and verify that :need:`SB_LOG-CFG-ADAPTOR`
      prevents DLT-Daemon from accessing this file during its initialization.
