.. _CrossCuttingConcepts_MemoryLayout:

=============
Memory Layout
=============

Introduction
------------

Current RAM Memory Layout
~~~~~~~~~~~~~~~~~~~~~~~~~

.. note:: To be updated

Planned Final Memory Layout
~~~~~~~~~~~~~~~~~~~~~~~~~~~

The planned final memory layout is shown a little more highlevel in the following diagram:

.. note:: To be updated

Performance Related Apsects
---------------------------
.. note:: To be updated

Address Translations / Virtual addresses
----------------------------------------
.. note:: To be updated

.. note:: Soc design supports only litemmu with address translation and not protection


Overlapping Memory Regions
--------------------------

Some regions in the memory layout overlap each other intentionally. Examples are:

* The address ranges used by A52SPL will later be reused by QNY_SYSRAM

Special Use-Case: Retention RAM Area(Optional)
----------------------------------------------

.. note:: To be updated

Readsensitive Memory Regions
----------------------------

Modern CPU architectures like ARM have HW features like speculation. Speculation means the CPU speculatively reads memory location it might even not
need. Those accesses can have negative side affects. The following table shows two examples of it:

* ECC protected memory regions which are not yet fully initialized

  * during startup the ECC logic will be enabled, but afterwards the memory needs to be initialized/cleared either at once or in multiple clearly defined stages
  * the time period between ECC logic enabled and whole ECC protected memory regions are fully initialized/cleared is critical: **every CPU** must ensure that it will not speculate into such regions by design
  * a speculative read into a non-initialized ECC protected memory region will lead to an ECC error and is not trivial to debug and understand

* Regions which are protected via the SoC internal firewall (bus MPU)

  * some memory regions might be read protected for some CPUs based on the firewall configuration
  * **every CPU** must actively ensure that it will not speculate into such regions by design
  * a speculative read into a firewall read protected region will lead to a firewall violation which can cause some failure reaction depending on the firewall failure handling concept

How to avoid speculative access by design:

* configure the affected memory regions as **non-accessible via MPU/MMU** (read must be forbidden)
* or configure the affected memory regions as **explicit device memory** via MPU/MMU
