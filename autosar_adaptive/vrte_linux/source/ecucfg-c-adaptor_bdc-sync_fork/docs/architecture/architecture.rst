#####################
Software Architecture
#####################

.. needflow:: Package overview
    :filter: is_need and (type == "package" or type == "sw_bin")
    :link_types: includes
    :show_link_names:
    :scale: 70%

**************
Build Packages
**************

.. package:: log-cfg-adaptor
   :id: BP_LOG-CFG-ADAPTOR
   :status: accepted
   :includes: SB_LOG-CFG-ADAPTOR

      ``log-cfg-adaptor`` Conan Package.

      Here are the provided binaries:

      .. needflow::
               :filter: ('BP_LOG-CFG-ADAPTOR' in id) or ('BP_LOG-CFG-ADAPTOR' in includes_back)
               :link_types: includes
               :show_link_names:
               :scale: 70%

   Log Cfg Adaptor package R21-11.

********
Binaries
********

.. sw_bin:: librb-cfg-adaptor.a
   :id: SB_LOG-CFG-ADAPTOR
   :status: accepted
   :includes: SC_FLATCFG_ADAPTER_R21-11
   :bin_type: archive_lib
   :safety_level: QM

   The Log Cfg Adaptor library provides the C-style wrapper interfaces around flatcfg. It is linked in R21-11 of log-dlt-daemon.

*******************
Software Components
*******************

**Overview**

.. uml:: overview.puml

.. sw_comp:: Flatcfg API Adapter R21-11
   :id: SC_FLATCFG_ADAPTER_R21-11
   :status: accepted

   | Flatcfg Adapter that provides the C wrapper interfaces around pure C++ Flatcfg implementations.
   The adapter provides the interface structs

   - LogCfgLogSink (log_cfg_adaptor.h)
   - LogCfgLogAndTraceInstantiation (log_cfg_adaptor.h)

   | and functions

   - log_cfg_load (log_cfg_adaptor.h)
   - log_cfg_load_daemon (log_cfg_adaptor.h)
   - log_cfg_unload_daemon (log_cfg_adaptor.h)

   **Detailed Design**:
                           :c:struct:`LogCfgLogSink`
                           :c:struct:`LogCfgLogAndTraceInstantiation`
       *enumeration struct*
                           :c:enum:`LogCfgLogLevel`
                           :c:enum:`LogCfgResult`

************
Dependencies
************

.. uml::

   component "rb-cfg-adaptor" as RB_CFGL
   interface "core-types" as CT
   interface "flatcfg-lib" as CFGL
   RB_CFGL ..>  CT : uses
   RB_CFGL ..>  CFGL : uses

****************
Design Decisions
****************

.. des_dec:: Implementation of a C-wrapper
   :id: DD_C_WRAPPER
   :status: accepted
   :relates_to: SC_FLATCFG_ADAPTER_R21-11

   C-wrapper design allows pure C-language components to make use of C++ configuration loading functions.

.. des_dec:: Implementation of AR version specific adapters.
   :id: DD_ADAPTER
   :status: accepted
   :relates_to: SC_FLATCFG_ADAPTER_R21-11

   This allows a smooth transition of the platform form R20-11 to R21-11 and sums up the version specific public API in one adapter.

.. des_dec:: Implementation of Flat Buffer.
   :id: DD_FLAT_BUFFER
   :status: accepted
   :relates_to: SC_FLATCFG_ADAPTER_R21-11

   This allows a reading configuration from binary buffer instead of ecucfg file, which will be more efficient to read configurations.
