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

EvM consists of fault-management-related modules distributed in mcu and soc domain. 

In soc domain, EvM service receives event reporting from other module, debounce, then report matured event to mcu.  EvM service will also transfer fid list from mcu to FCT.

In mcu domain, EvM modules receive event reporting, update and store DTC and ITC information, generate fid list and send it to soc and asw in mcu. 

The following diagram is the high-level design of EvM

.. uml:: ../uml/evmhighleveldesign.puml

----------------------------------------
Main Domain EvM Components Introduction
----------------------------------------

.. image:: ../img/maindomaincompents.drawio.png

EvM Service has 3 components:

==================
evmDispacther
==================

evmDispacther is responsible for sending Events which come from SOC to MCU, and receive reaction list from MCU to  SOC.

======
rbEvM
======

rbEvM is responsible for receiving events reporting from each components and notify the reaction list to ASW FCT module.

============
evmDebounce
============

evmDebounce is responsible for events debounce which come from SOC. If the event reported as mature event, it will not do the debounce.

-----------------------------------------
MCU Domain EvM Components Introduction
-----------------------------------------

.. image:: ../img/mcudomaincompents.drawio.png

MCU EvM has 8 components:

==============
evmDispatcher
==============

Wrapper of Rx and Tx interface of INC; Distribute einc rx msg according to msg id. 

=================
EvM_EventHandler
=================

receive and process event list from main domain;

provide ram buffer for last reported status and source node of soc and fusa events;

refresh buffred event status when needed, like enable condition fulfilled, 0x85/0x14 processed;

set pass for current-fail soc events when soc-reset happen;

send ITC list when requested by soc, or when event status change.

=====================================
EvM_EnableCondition
=====================================

cyclically polling enable condition status and set to DEM;

bypass control of all enable condition polling

==============================
EvM_EventInjection
==============================

switch control of DEM test mode;

inject event according to a array variable in ram;

inject a event by writing did

======================================
EvM_EventMask
======================================

processing of read/write mask of configured events;

======================================
evmFidHandler
======================================

update fid list;

provide interface for gethering fid list;

cyclically send fid list to soc

======================================
evmHandler
======================================

individual enable condition monitoring;

reaction-fid mapping;

oem specific features

======================================
asw interaction
======================================

receive and process event list from mcu asw

.. _swcdd-dynamic-design-high-level-design:

Dynamic Design on High Level
------------------------------

This section describes the dynamic interactions between components or
subsystems.

-------------------------------
Main Domain EvM Dynamic Design
-------------------------------

Brief sequence of event report processing

.. uml:: /uml/eventReportDynamicDesign.puml

Brief sequence of fid list sending

.. uml:: /uml/fidSendDynamicDesign.puml
