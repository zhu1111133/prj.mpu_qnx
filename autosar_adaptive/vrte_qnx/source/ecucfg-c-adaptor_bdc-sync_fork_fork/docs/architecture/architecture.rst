#####################
Software Architecture
#####################

.. needflow:: Architectural Overview
    :filter: is_need and (type == "sw_bin" or type == "pub_if" or type == "sw_comp")
    :link_types: includes
    :show_link_names:
    :scale: 70%
    :config: lefttoright


********
Binaries
********

.. sw_bin:: librb-cfg-adaptor.a
   :id: SB_LOG-CFG-ADAPTOR
   :status: accepted
   :safety_level: QM
   :bin_type: static_lib
   :includes: SC_FLATCFG_ADAPTER_R21-11, PUB_LOG_CFG_IFACE

   Description
   ===========

   The log-cfg-adaptor static library provides C-style wrapper interfaces for the C++ flatcfg APIs.
   It is pulled in as a direct dependency by & compiled into the DLT-Daemon executable.

   Composition
   ===========

   .. needflow::
      :filter: ('SB_LOG-CFG-ADAPTOR' in id) or ('SB_LOG-CFG-ADAPTOR' in includes_back) and (type == "sw_bin" or type == "sw_comp")
      :link_types: includes
      :show_link_names:
      :scale: 80%
      :config: lefttoright

   Provided Interfaces
   ===================

   .. needflow::
      :filter: (('SB_LOG-CFG-ADAPTOR' in id) or ('SB_LOG-CFG-ADAPTOR' in includes_back)) and (type == "sw_bin" or type == "pub_if")
      :link_types: includes
      :show_link_names:
      :scale: 80%
      :config: lefttoright

   Required Interfaces
   ===================

   Please refer to the `Dependencies`_ chapter below.

   Dynamic Behavior
   ================

   .. uml:: ../detailed_design/diagrams/flatcfg_load_sequence.puml

   .. uml:: ../detailed_design/diagrams/flatcfg_unload_sequence.puml


*******************
Software Components
*******************

.. sw_comp:: Flatcfg API Adapter R21-11
   :id: SC_FLATCFG_ADAPTER_R21-11
   :status: accepted

   Description
   ===========

   The log-flatcfg-adaptor is a single SW component that provides C wrapper interfaces around C++ flatbuffers getter APIs.
   The adapter provides the following APIs, as part of the public header ``log_cfg_adaptor.h``:

   - :c:func:`log_cfg_load`
   - :c:func:`log_cfg_load_daemon`
   - :c:func:`log_cfg_unload_daemon`

   Detailed Design
   ===============
   
   - *Implementation structures:*

      - :c:struct:`LogCfgLogSink`
      - :c:struct:`LogCfgLogAndTraceInstantiation`

   - *Enumeration structures:*

      - :c:enum:`LogCfgLogLevel`
      - :c:enum:`LogCfgResult`

   Static View
   ===========

   .. uml:: overview.puml

   Dynamic Behavior
   ================

   .. uml:: ../detailed_design/diagrams/flatcfg_open_sequence.puml


*****************
Public Interfaces
*****************

.. pub_if:: log-cfg-adaptor APIs
    :id: PUB_LOG_CFG_IFACE
    :status: accepted
    :safety_level: QM
    :realized_by: SC_FLATCFG_ADAPTER_R21-11

    Overview
    ========

    This constitutes a logical modelling of all public interfaces offered by :need:`SC_FLATCFG_ADAPTER_R21-11` as part of
    :need:`SB_LOG-CFG-ADAPTOR`. These APIs act as an interaction point with the DLT-Daemon process during its initialization
    phase, when reading and loading its LOG configuration from the flatbuffers binary files.

    Realization
    ===========

    .. needflow:: Realization of Logger Interfaces
        :filter: ('PUB_LOG_CFG_IFACE' == id) or ('PUB_LOG_CFG_IFACE' in realized_by_back)
        :link_types: realized_by
        :show_link_names:
        :scale: 70%

    API
    ===

    All the following public functions are offered by the header ``log_cfg_adaptor.h``:

    - :c:func:`log_cfg_load`
    - :c:func:`log_cfg_load_daemon`
    - :c:func:`log_cfg_unload_daemon`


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

.. des_dec:: Implementation of C-wrapper functions
   :id: DD_C_WRAPPER
   :status: accepted
   :relates_to: SC_FLATCFG_ADAPTER_R21-11, PUB_LOG_CFG_IFACE

   C-wrapper design allows the DLT-Daemon, implemented using the C-language, to use the C++ types/APIs of the flatbuffers
   & flatcfg-lib modules. Hence the exported public APIs from :need:`SB_LOG-CFG-ADAPTOR` are provided within the extern-C
   pragma enabled, to prevent name-mangling when compiled with C++ dependencies so they can be used by C-based modules.


.. des_dec:: Implementation of ARA-version specific Adapter design-pattern
   :id: DD_ADAPTER
   :status: accepted
   :relates_to: SC_FLATCFG_ADAPTER_R21-11

   This allows for a smooth transition of the platform from different AUTOSAR Adaptive versions (E.g: R20-11 to R21-11) and
   encapsulates version specific configuration parameters & their respective public getter APIs in one adapter module.
