.. ####### BINARIES #######

rb-exmd
========

.. sw_bin:: rb-exmd
    :id: SB_EXE_RB-EXMD
    :status: accepted
    :includes:
        PUB_ARA_EXM_UCMTRIGGER,
        PUB_ARA_PHM_REPORT_CHECKPOINT_EXM,
        SC_EXM_SES_REPORTER,
        SC_EXM_APL,
        SC_EXM_APW,
        SC_EXM_EM_FULL,
        SC_EXM_FDS,
        SC_EXM_FGCTRL,
        SC_EXM_FGM,
        SC_EXM_MFE,
        SC_EXM_PRD_QNX,
        SC_EXM_REP,
        SC_EXM_UTILS,
        SC_EXM_LOG,
        SC_EXM_CFGLDR,
        SC_EXM_BASE,
        SC_EXM_PRD_BASE,
        SC_EXM_FGCLT,
        SC_EXM_PRD_LINUX,
        SC_EXM_EXCLT,
        SC_EXM_PSN,
        SC_EXM_LDR
    :bin_type: executable
    :safety_level: QM

    Exexution Manager Daemon.

    - Initialize the platform and starts / shutdown of Applications an their dependencies.
    - It limits the resources (memory, time, privileges) of each application.

    **Provided Interfaces:**

        Daemon therefore no provided interfaces

    **Required Interfaces:**

        :need:`PUB_ARA_EXM_UCMTRIGGER` , `PUB_ARA_PHM_REPORT_CHECKPOINT_EXM`

    **Composition:**

    .. needflow::
        :filter: ('SB_EXE_RB-EXMD' in id) or ('SB_EXE_RB-EXMD' in includes_back) and (type == "sw_bin" or type == "sw_comp")
        :link_types: includes, realized_by
        :show_link_names:
        :scale: 80%
        :config: lefttoright

librb-ara-exec.so
====================

.. sw_bin:: librb-ara-exec.so
    :id: SB_LIB_RB-EXEC
    :status: accepted
    :includes:
        PUB_ARA_EXM_EXECUTIONCLIENT,
        SC_EXM_UTILS,
        SC_ARA_EXEC_EXECUTION_CLIENT,
        SC_EXM_LOG,
        SC_EXM_EXCLT,
        SC_EXM_THCLT
    :bin_type: shared_lib
    :safety_level: QM

    Client library used by the started Processes to report their state.

    **Provided Interfaces:**

    .. needflow::
        :filter: (('SB_LIB_RB-EXEC' in id) or ('SB_LIB_RB-EXEC' in includes_back)) and (type == "sw_bin" or type == "pub_if")
        :link_types: includes
        :show_link_names:
        :scale: 80%
        :config: lefttoright

    **Composition:**

    .. needflow::
        :filter: ('SB_LIB_RB-EXEC' in id) or ('SB_LIB_RB-EXEC' in includes_back) and (type == "sw_bin" or type == "sw_comp")
        :link_types: includes, realized_by
        :show_link_names:
        :scale: 80%
        :config: lefttoright

librb-ara-exec-state-client.so
===============================

.. sw_bin:: librb-ara-exec-state-client.so
    :id: SB_LIB_RB-ARASC
    :status: accepted
    :includes:
        SB_LIB_RB-SC,
        PUB_ARA_EXM_STATECLIENT,
        SC_EXM_UTILS,
        SC_EXM_LOG,
        SC_EXM_STATE_CLIENT,
        SC_ARA_EXEC_STATE_CLIENT
    :bin_type: shared_lib
    :safety_level: QM

    Client library used by the State Manager for handling FunctionGroupState transitions.

    **Provided Interfaces:**

    .. needflow::
        :filter: (('SB_LIB_RB-ARASC' in id) or ('SB_LIB_RB-ARASC' in includes_back)) and (type == "sw_bin" or type == "pub_if")
        :link_types: includes
        :show_link_names:
        :scale: 80%
        :config: lefttoright

    **Composition:**

    .. needflow::
        :filter: ('SB_LIB_RB-ARASC' in id) or ('SB_LIB_RB-ARASC' in includes_back) and (type == "sw_bin" or type == "sw_comp")
        :link_types: includes, realized_by
        :show_link_names:
        :scale: 80%
        :config: lefttoright

librb-state-client.so
======================

.. sw_bin:: librb-state-client.so
    :id: SB_LIB_RB-SC
    :status: accepted
    :includes:
        SC_EXM_FGCTRL,
        SC_EXM_UTILS,
        SC_EXM_LOG,
        SC_EXM_BASE,
        SC_EXM_EM_FULL,
        SC_EXM_FGCTRL,
        SC_EXM_FGM,
        SC_EXM_APW,
        SC_EXM_MFE,
        SC_EXM_REP,
        SC_EXM_PRD_BASE,
        SC_EXM_FDS,
        SC_EXM_APL,
        SC_EXM_FGCLT,
        SC_EXM_PRD_QNX,
        SC_EXM_PRD_LINUX,
        SC_EXM_EXCLT,
        SC_EXM_STATE_CLIENT
    :bin_type: shared_lib
    :safety_level: QM

    Client library used by the State Manager for handling FunctionGroupState transitions.

    **Provided Interfaces:**

    .. needflow::
        :filter: (('SB_LIB_RB-SC' in id) or ('SB_LIB_RB-SC' in includes_back)) and (type == "sw_bin" or type == "pub_if")
        :link_types: includes
        :show_link_names:
        :scale: 80%
        :config: lefttoright

    **Composition:**

    .. needflow::
        :filter: ('SB_LIB_RB-SC' in id) or ('SB_LIB_RB-SC' in includes_back) and (type == "sw_bin" or type == "sw_comp")
        :link_types: includes, realized_by
        :show_link_names:
        :scale: 80%
        :config: lefttoright

libxaap-processstate-client.so
===============================

.. sw_bin:: libxaap-processstate-client.so
    :id: SB_LIB_XAAP-PSC
    :status: accepted
    :includes:
        PUB_ARA_EXM_PROCESSSTATECLIENT,
        SC_EXM_PSC,
        SC_EXM_APL
    :bin_type: shared_lib
    :safety_level: QM

    Client library used by the Platform Health Manager to trace the Process State of posix processes.

    **Provided Interfaces:**

    .. needflow::
        :filter: (('SB_LIB_XAAP-PSC' in id) or ('SB_LIB_XAAP-PSC' in includes_back)) and (type == "sw_bin" or type == "pub_if")
        :link_types: includes
        :show_link_names:
        :scale: 80%
        :config: lefttoright

    **Composition:**

    .. needflow::
        :filter: ('SB_LIB_XAAP-PSC' in id) or ('SB_LIB_XAAP-PSC' in includes_back) and (type == "sw_bin" or type == "sw_comp")
        :link_types: includes, realized_by
        :show_link_names:
        :scale: 80%
        :config: lefttoright