..
   @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

.. _UTs:

Unit Tests
==========

Test Environment
----------------

Introduction
~~~~~~~~~~~~
The purpose of unit testing is to verify that individual units work as intended.
Equivalence Classes and Boundary Values are tested.
Static Code Analysis and Coverage Analysis is done at the unit level.
Requirements-based tests are performed primarily in the :ref:`BTs`, but also in the unit tests if they are covering API requirements.

Environment Overview
~~~~~~~~~~~~~~~~~~~~
In the **Diagnostic Management (DM)** function cluster each class is considered a unit under test.

- **Google Test**, an open-source C++ testing framework developed by Google, is used as the unit testing framework.
- **Google Mock** is used in conjunction with **Google Test** for creating mock objects.
- **CTC++ (Test Coverage Analyzer for C++)** is used for measuring and generating unit test coverage.
- The Unit Tests are designed to be compatible with various operating systems and architectures by utilizing **Qemu** for simulation. The primary environments simulated are the **Yocto-Linux** and **QNX** operating systems.

Test Preparation
----------------
The unit testing is executed as follows:

- Start target system using QEMU.
- Establish an SSH connection from the host to the target system.
- Run the unit tests. Unit tests are executed in parallel batches with one OS process per batch.
- Fetch the test reports from the target.

Unit Test Specifications
------------------------

.. toctree::
   :maxdepth: 1
   :glob:

   **
   ../../libs/core/src/*/utests/*
   ../../libs/core/src/*/doipserver/utests/*

Unit Test Results
-----------------

.. toctree::
   :maxdepth: 1
   :glob:

   ../../../../docs/test_results/ut_results.rst
