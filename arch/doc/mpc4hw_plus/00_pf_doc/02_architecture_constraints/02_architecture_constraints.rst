.. _sec_Architecture_Constrains:

2.Architecture Constraints
==========================



*********************
Technical Constraints
*********************

The System Architecture is defined by Bosch MPC4 HW+.

HSW Design: `MPC4 Standard Schematics <https://sites.inside-share5.bosch.com/sites/187820/Documents/Forms/All%20Documents%20without%20Revision%20Sets.aspx?RootFolder=%2Fsites%2F187820%2FDocuments%2F04%5FHW%2FC03a%5FIMP%5FElectronics&>`_

Chip Documentation: `J6B <https://sites.inside-share5.bosch.com/sites/187820/Documents/04_HW%2FC03a_IMP_Electronics%2F02_Component%2FSoC%2FJ6B%2FTRM%2FMU-5001-8-J6B-Technical-Reference-Manual-V0.5.pdf>`_

********************
Software Constraints
********************

.. list-table:: Software Architecture Constraints
   :widths: 10 50 50 50
   :header-rows: 1

   * - ID
     - Constraint
     - Details
     - Remarks
   * - 1
     - Autosar Adaptive
     - `<https://www.autosar.org/standards/adaptive-platform/>`_
     - All Adaptive Autosar features are not supported, Minimal Features are used(DoIP, SOMEIP)
   * - 4
     - Posix
     - `<https://rb-normen.bosch.com/NormMaster/DirectLink.do?ACTION=VIEW_STANDARD&key=DITR88615673>`_
     - NA

.. Any requirement that constrains software architects in their freedom of design and implementation decisions
.. or decision about the development process. These constraints sometimes go beyond individual systems and are
.. valid for whole organizations and companies.
