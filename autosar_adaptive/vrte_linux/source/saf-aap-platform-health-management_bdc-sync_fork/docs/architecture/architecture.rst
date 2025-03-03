#####################
Software Architecture
#####################

.. needflow:: Package overview
    :filter: is_need and (type == "package" or type == "sw_bin" or type == "pub_if")
    :link_types: includes
    :show_link_names:
    :scale: 80%
    :config: lefttoright

**************
Build Packages
**************

phm-lib
=======

.. package:: phm-lib
    :id: BP_PHM-LIB
    :status: accepted
    :includes: SB_PHM-LIB

    Platform Health Management Library package.

    Provided Binaries / Interfaces:

    .. needflow::
        :filter: (('BP_PHM-LIB' in id) or ('BP_PHM-LIB' in includes_back) or ('SB_PHM-LIB' in includes_back)) and (type == "package" or type == "sw_bin" or type == "pub_if")
        :link_types: includes
        :show_link_names:
        :scale: 80%
        :config: lefttoright

phm-daemon
==========

.. package:: phm-daemon
    :id: BP_PHM-DAEMON
    :status: accepted
    :includes: SB_EXE_RB-PHMD

    Platform Health Management Daemon package.

    Provided Binaries / Interfaces:

    .. needflow::
        :filter: (('BP_PHM-DAEMON' in id) or ('BP_PHM-DAEMON' in includes_back) or ('SB_EXE_RB-PHMD' in includes_back)) and  (type == "package" or type == "sw_bin" or type == "pub_if")
        :link_types: includes
        :show_link_names:
        :scale: 80%
        :config: lefttoright

phm-recovery-lib
================

.. package:: phm-recovery-lib
    :id: BP_PHM-RECOVERY-LIB
    :status: accepted
    :includes: SB_PHM-RECOVERY-NOTIFICATION-LIB

    Platform Health Management Recovery Library package.

    Provided Binaries / Interfaces:

    .. needflow::
        :filter: (('BP_PHM-RECOVERY-LIB' in id) or ('BP_PHM-RECOVERY-LIB' in includes_back) or ('SB_PHM-RECOVERY-NOTIFICATION-LIB' in includes_back)) and  (type == "package" or type == "sw_bin" or type == "pub_if")
        :link_types: includes
        :show_link_names:
        :scale: 80%
        :config: lefttoright

*********************
Binaries
*********************

librb-phm.so
============

.. sw_bin:: librb-phm.so
    :id: SB_PHM-LIB
    :status: accepted
    :includes:
        SC_ARA_PHM_LIB,
        PUB_ARA_PHM_SUPERVISEDENTITY,
        SC_BOSCH_VRTE_SAF_IFAPPL,
        SC_BOSCH_VRTE_SAF_IPC,
        SC_BOSCH_VRTE_SAF_COMMON,
        SC_BOSCH_VRTE_SAF_LOGGING,
        SC_BOSCH_VRTE_SAF_TIMERS
    :bin_type: shared_lib
    :safety_level: QM

    Platform Health Management Library which exposes SupervisedEntity-Interfaces to the
    adaptive Application and VRTE middleware.

    |
    | **Overview:**

    .. uml:: components/overview-sw-components-phmlib.puml
        :scale: 80%

    |
    | **Provided Interfaces:**

    .. needflow::
        :filter: (('SB_PHM-LIB' in id) or ('SB_PHM-LIB' in includes_back)) and (type == "sw_bin" or type == "pub_if")
        :link_types: includes
        :show_link_names:
        :scale: 80%
        :config: lefttoright

    |
    | **Composition:**

    .. needflow::
        :filter: (('SB_PHM-LIB' in id) or ('SB_PHM-LIB' in includes_back)) and (type == "sw_bin" or type == "sw_comp")
        :link_types: includes
        :show_link_names:
        :scale: 80%
        :config: lefttoright

    |
    | **Binary Dependencies:**

    .. uml:: dependencies/binary-dependencies-phmlib.puml
        :align: center
        :scale: 80%

    |
    | **Interface Dependencies:**

    .. uml:: dependencies/interface-dependencies-phmlib.puml
        :align: center
        :scale: 80%

librb-phm-recovery-notification.so
==================================

.. sw_bin:: librb-phm-recovery-notification.so
    :id: SB_PHM-RECOVERY-NOTIFICATION-LIB
    :status: accepted
    :includes:
        SC_ARA_PHM_RECOVERY-NOTIFICATION,
        PUB_ARA_PHM_RECOVERYACTION
    :bin_type: shared_lib
    :safety_level: QM

    Platform Health Management Recovery Notification Library, which exposes RecoveryAction interfaces to the State Management
    for notifications in case of supervision failures.

    |
    | **Overview:**

    .. uml:: components/overview-sw-components-recoverynotification.puml
        :scale: 80%

    |
    | **Provided Interfaces:**

    .. needflow::
        :filter: (('SB_PHM-RECOVERY-NOTIFICATION-LIB' in id) or ('SB_PHM-RECOVERY-NOTIFICATION-LIB' in includes_back)) and (type == "sw_bin" or type == "pub_if")
        :link_types: includes
        :show_link_names:
        :scale: 80%
        :config: lefttoright

    |
    | **Composition:**

    .. needflow::
        :filter: ('SB_PHM-RECOVERY-NOTIFICATION-LIB' in id) or ('SB_PHM-RECOVERY-NOTIFICATION-LIB' in includes_back) and (type == "sw_bin" or type == "sw_comp")
        :link_types: includes
        :show_link_names:
        :scale: 80%
        :config: lefttoright

    |
    | **Binary Dependencies:**

    .. uml:: dependencies/binary-dependencies-recoverynotification.puml
        :align: center
        :scale: 80%

    |
    | **Interface Dependencies:**

    .. uml:: dependencies/interface-dependencies-recoverynotification.puml
        :align: center
        :scale: 80%

rb-phmd
=======

.. sw_bin:: rb-phmd
    :id: SB_EXE_RB-PHMD
    :status: accepted
    :includes:
        SC_BOSCH_VRTE_SAF_DAEMON,
        SC_BOSCH_VRTE_SAF_SUPERVISION,
        SC_BOSCH_VRTE_SAF_RECOVERY,
        SC_BOSCH_VRTE_SAF_IFEXM,
        SC_BOSCH_VRTE_SAF_IFAPPL,
        SC_BOSCH_VRTE_SAF_IPC,
        SC_BOSCH_VRTE_SAF_FACTORY,
        SC_BOSCH_VRTE_SAF_COMMON,
        SC_BOSCH_VRTE_SAF_LOGGING,
        SC_BOSCH_VRTE_SAF_TIMERS,
        SC_BOSCH_VRTE_SAF_WATCHDOG
    :bin_type: executable
    :safety_level: QM

    Platform Health Management Daemon. Collects reported checkpoints and reacts on them.

    |
    | **Overview:**

    .. uml:: components/overview-sw-components-phmd.puml
        :scale: 80%

    |
    | **Provided Interfaces:**

        Daemon therefore no interfaces

    |
    | **Composition:**

    .. needflow::
        :filter: ('SB_EXE_RB-PHMD' in id) or ('SB_EXE_RB-PHMD' in includes_back) and (type == "sw_bin" or type == "sw_comp")
        :link_types: includes
        :show_link_names:
        :scale: 80%
        :config: lefttoright

    |
    | **Binary Dependencies:**

    .. uml:: dependencies/binary-dependencies-phmd.puml
        :align: center
        :scale: 80%

    |
    | **Interface Dependencies:**

    .. uml:: dependencies/interface-dependencies-phmd.puml
        :align: center
        :scale: 80%

*********************
Public Interfaces
*********************

.. toctree::
    :maxdepth: 1

    ../../include/ara/phm/docs/interface.rst

****************
Design Decisions
****************

.. toctree::
    :maxdepth: 1

    arch-des-dec.rst

*******************
Software Components
*******************

.. toctree::
    :maxdepth: 1

    ../../source/bosch/vrte/saf/common/docs/common-arch.rst
    ../../source/bosch/vrte/saf/daemon/docs/daemon-arch.rst
    ../../source/bosch/vrte/saf/factory/docs/factory-arch.rst
    ../../source/bosch/vrte/saf/ifappl/docs/ifappl-arch.rst
    ../../source/bosch/vrte/saf/ifexm/docs/ifexm-arch.rst
    ../../source/bosch/vrte/saf/ipc/docs/ipc-arch.rst
    ../../source/bosch/vrte/saf/logging/docs/logging-arch.rst
    ../../source/bosch/vrte/saf/recovery/docs/recovery-arch.rst
    ../../source/bosch/vrte/saf/supervision/docs/supervision-arch.rst
    ../../source/bosch/vrte/saf/timers/docs/timers-arch.rst
    ../../source/bosch/vrte/saf/watchdog/docs/watchdog-arch.rst
    ../../source/ara/phm/phmlib/docs/phm-lib-arch.rst
    ../../source/ara/phm/recoverynotification/docs/recovery-notification-arch.rst

*********************
Sequence Diagrams
*********************

.. toctree::
    :maxdepth: 1

    sequence-diagrams/sequence-diagrams.rst