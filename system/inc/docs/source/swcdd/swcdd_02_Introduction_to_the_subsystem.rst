.. _swcdd-introduction-to-the-subsystem:

Introduction to the Subsystem / Component
=========================================

.. Tip::

    A short description of the subsystem is provided in this chapter.
    Also a context diagram will be helpful to show how the subsystem is
    embedded to the remaining system. As the static architecture will be
    documented in chapter
    :ref:`swcdd-static-software-architecture-and-deployment-to-SW-domains`,
    in this introduction only a rough overview shall be given to help
    the reader understanding the context.

Context
-------

*Data exchange is a basic communication requirement between SOC and MCU in system. Reliable communication channels shall be set up to make the exchange work with accepted transfer performance.
EINC is designed for carrying the communication channels. EINC function shall be distributed on both SOC and MCU sides.
From the perspective of system architecture, EINC is called EincServer on SOC, while it is called EincWrapper on MCU.This document will only describe EincServer on SOC.
According to the system requirements about communication, EincServer is only responsible for transmission of BSW data.
According to the safety requirements about communication, INC_SO is defined an ASIL-B module.*

The overall introduction of camera module could refer to the `SWAD_Mid_Trim_INC_Overview <http://rb-xccp-documentation.apac.bosch.com/middletrim_xccn/architecture/swad/swad_05_architectural_design.html?highlight=010#inc>`_

.. Note::
    In J6e project, SOC means Acore, MCU means Rcore.

Problem Space
-------------

*Communication between SOC and MCU in J6E system*
    .. image:: /img/INC_Problem_Space.drawio.png


Solution Ideas and Strategy
---------------------------

INC use Ethernet Communication between SOC and MCU

Motivation: Ethernet communication is sufficiently generic, which facilitates reuse in different projects in the future.

Constraints
-----------

This section lists the technical and organizational constraints of the
subsystem. Further constraints for the overall project are listed in the
SWAD.

Technical Constraints
~~~~~~~~~~~~~~~~~~~~~

All technical constraints are listed in this section. This category
covers hard- and software infrastructure, applied technologies
(operating systems, middleware, databases, programming languages …).

================= =====================================================================================
**Hardware Constraints**
-------------------------------------------------------------------------------------------------------
ETH                There must be an Ethernet link between the SOC and the MCU.
================= =====================================================================================

================= =====================================================================================
**Software Constraints**
-------------------------------------------------------------------------------------------------------
Vrte               Vrte version == 2408
================= =====================================================================================

================= =====================================================================================
**Operating System Constraints**
-------------------------------------------------------------------------------------------------------
LINUX              It must be a LINUX environment delivered by Horizon (or Horizon Company).
QNX                (8.0 == QNX Version)
================= =====================================================================================

================= =====================================================================================
**Programming Constraints**
-------------------------------------------------------------------------------------------------------
C++                The C++ compiler should adhere to the C++17 standard.
================= =====================================================================================


Organizational Constraints
~~~~~~~~~~~~~~~~~~~~~~~~~~

All organizational, structural, and resource-related constraints are
listed in this section. This category also covers standards and legal
constraints that you must comply with.

================= =====================================================================================
**Organization and Structure**
-------------------------------------------------------------------------------------------------------
<NONE>                <NONE>
================= =====================================================================================

================= =====================================================================================
**Resources (Budget, Time, Personnel)**
-------------------------------------------------------------------------------------------------------
<NONE>                <NONE>
================= =====================================================================================

================= =====================================================================================
**Organizational Standards**
-------------------------------------------------------------------------------------------------------
<NONE>                <NONE>
================= =====================================================================================

================= =====================================================================================
**Legal Factors**
-------------------------------------------------------------------------------------------------------
<NONE>                <NONE>
================= =====================================================================================

