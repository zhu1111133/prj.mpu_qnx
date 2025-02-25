.. include:: common_includes.txt

.. _swcdd-high-level-design:

High Level Design
=================

.. _swcdd-static-software-architecture-and-deployment-to-SW-domains:

Static Software Architecture and Deployment to SW Domains
---------------------------------------------------------

.. TIP::

    The dependencies are also needed for architecture topics like system
    startup or runtime optimization. Generic (reusable) and project
    specific parts shall be separated. Additionally to the diagram(s),
    each named SW module or component shall be described with its clear
    responsibility. Together with the detailed design in later chapters,
    it is the aim, that the reader gets the needed knowledge to
    understand which kind of requirements will be implemented in which
    SW part.

-------------------------------------------------
Rcore and ACore ethernet Components Introduction
-------------------------------------------------
======================================
Rcore and Acore based on linux system
======================================
.. image:: ../img/Rcore_and_Acore_LINUX.png
 
======================================
Rcore and Acore based on qnx system
======================================

.. image:: ../img/Rcore_and_Acore_QNX.png

-----------------------
ESM module in MCU
-----------------------
ESM is responsible for the management of switche and PHYs, mainly including: status monitoring, functional configuration, switch firmware upgrade, etc. Including Ethernet related diagnostic DIDs, DTCs and Routines.

.. image:: ../img/ESM_in_MCU.png

--------------------------
MCU CDD socket
--------------------------
The sockets in this part are configured in CUBAS and mainly meet the Ethernet communication requirements of non AUTOSAR standard modules. Currently, the modules that need this part are mainly EINC and Shell terminal.

.. image:: ../img/MCU_CDD_socket.png

.. _swcdd-dynamic-design-on-high-level:

Dynamic Design on High Level
----------------------------

.. TIP::

    The behavior within the subsystem is described in section
    :ref:`swcdd-dynamic-design-on-detail-level` if needed. The author can
    decide if it is sensible to split the dynamics into a high level and
    detailed design, or if one of both chapters can be removed. Sequence
    charts, state charts and activity diagrams are useful to explain
    these dynamics. The charts of the high level and detailed design
    together shall cover all use cases described in chapter
    :ref:`swcdd-use-cases` including standard, error and critical
    behavior. Explain or reference Design Patterns if used and already
    known in concept phase.

This section describes the dynamic interactions between components or
subsystems.

-----------------------------------------
Ethernet Switch and phy init Process
-----------------------------------------

The smi interfaces of switch and phy are both controlled by Rcore:

.. image:: ../img/switch_and_phy_bringuo.png

-----------------------------------------
Ethernet Switch and phy shutdown Process
-----------------------------------------
The reset pins of switch and phy are both controlled by Rcore:

.. image:: ../img/switch_and_phy_shutdown.png

-----------------------------------------
Diagnostic of Ethernet Switch and phy
-----------------------------------------
Diagnostic module read Ethernet switch status though the interfaces which provided by ESM.

some features are listed here:

  1) Switch ports Link status
  2) Minimum SQI of the Ethernet port

  3) Number of frames dropped by switch

  4) Current port SQI

  5) Master/Slave status

  6) Test mode status

  7) Rate of frames dropped by switch

Refer to Jetour's dignostic requirment table, there has DID/DTC table.  diagnostic module will implement the DID in Acore, DTC in Rcore.
The  statuses of switch and phy are monitored from Rcore side.

.. image:: ../img/esm_diag.png

