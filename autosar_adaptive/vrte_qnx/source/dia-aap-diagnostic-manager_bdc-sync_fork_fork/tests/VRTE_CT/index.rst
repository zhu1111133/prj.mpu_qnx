..
   @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

.. _CTs:

Component Tests
===============

Test Environment
----------------

Introduction
~~~~~~~~~~~~

For diagnostic-management the component tests are mainly focused on fault injection tests and testing the interfaces between units within the component.
Because the components are isolated (other component that are not under test are mocked), this is the right level to simulate failure scenarios (the mocked components failing) which are difficult to set up in a working system.
Equivalence Classes and Boundary Values are already tested in the :ref:`UTs`.
Static Code Analysis is also done at the unit level.
Requirements-based tests are performed primarily in the :ref:`BTs`, or in the :ref:`UTs` if they are covering API requirements.
The interfaces between components are tested in the :ref:`BTs`.

Environment Overview
~~~~~~~~~~~~~~~~~~~~

For the **Diagnostic Management (DM)** function cluster, the daemon executable :need:`SB_rb_dm` (including its plugins) and the library is the software under test (SUT).
The Component Tests are designed to be compatible with various operating systems and architectures by utilizing Qemu for simulation. The primary environments simulated are the Yocto-Linux and QNX operating systems.

The Component Tests fall into two categories: Plugin Initialization Tests, which verify the correct startup and shutdown of plugins, and Google Test-based CTs which test the interfaces between the components.
Because of these two methodologies a combination of black box and white box testing is achieved.

Test Preparation
----------------

The test preparation is done by the test framework. The test framework is responsible for setting up the test environment, starting the SUT, and running the test cases.
The test framework is also responsible for the test result evaluation and the test report generation.

Plugin Initialization Tests
~~~~~~~~~~~~~~~~~~~~~~~~~~~

For the plugin test, the rb-dm is packed with plugins and the necessary configuration in the ct_setup. The rb-dm is started on the simulated target and the produced log output is captured.
The tests analyze the log output and check mainly for these scenarios:

- that the rb-dm process log file is overall free of errors on startup and shutdown
- that the plugins are loaded in the proper order at rb-dm startup and unloaded correctly on rb-dm shutdown

Component Interface Tests
~~~~~~~~~~~~~~~~~~~~~~~~~

The Google Test framework is employed to interact with the component under test through its interfaces. All interfaces connected to other components are mocked.
The Interface Component can be categorized in the following groups:

- Library Interface Tests:

   - RbDiagCommon_CT - the interface to the FlatCfg
   - RbDiagEventManagement_CT - the interfaces for Event Conditions, Monitor and Events
   - RbDiagUdsServices_CT - the interface rb_diag_uds_services of the library for the transfer a large amount of data via a UDS service

- rb-dm FlatCfg Interface tests:

   - Configuration_CT - the interface to FlatCfg used by rb-dm process


Component Test Specifications
-----------------------------

.. toctree::
   :maxdepth: 1
   :glob:

   **

Component Test Results
----------------------

.. toctree::
   :maxdepth: 1
   :glob:

   ../../../../docs/test_results/ct_results.rst
