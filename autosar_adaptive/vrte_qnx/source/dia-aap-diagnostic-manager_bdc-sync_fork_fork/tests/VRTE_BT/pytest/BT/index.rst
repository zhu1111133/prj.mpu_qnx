..
   @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

.. _BTs:

Binary Tests
============

Binary Test Environment and Preparation
---------------------------------------

Introduction / Context
~~~~~~~~~~~~~~~~~~~~~~

For the **Diagnostic Management (DM)** function cluster, the daemon executable :need:`SB_rb_dm` including its plugins,
and the application interface library :need:`SB_rb_diag` is the software under test (SUT).
The DM is tested on different operating systems and architectures, for example:

- QNX Neutrino on x86_64
- QNX Neutrino on ARM
- Linux on x86_64
- Linux on ARM

For testing, the above listed combinations are run in QEMU on a Linux workstation (**virtual target**) or
on a real **hardware target** (e.g. a Raspberry Pi). Such a target is then the so called device under test (DUT).

All binary DM tests are functional tests in the form of UDS service requests.
Via an IP connection to the target using the DoIP protocol UDS service requests are sent to the DM.
The DM processes the requests and sends the responses back over the same connection.

Apart from the DM, further software is running on the target:

- ara:com IPC middleware
- special test applications

The test applications interact with the DM using the API interface library and are controlled via a TCP network connection from outside.
Via this connection the desired reactions upon DM UDS service requests are steered.

The software which executes the tests (**test runner**) is executed on a PC. It obviously contains a DoIP protocol stack implementation
and further components to control the test applications on the target via a TCP connection and the target itself.

In case the target is QEMU based (virtual target), then is is possible to execute the test runner and the test target on the same PC or workstation.

Test Runner Details
~~~~~~~~~~~~~~~~~~~

The test runner software which contains the test suite is completely written in Python. The software plays the role of a garage tester.

The Python unit testing framework which is based on Erich Gamma's JUnit and Kent Beck's
Smalltalk testing framework is used.

For test execution the Python pytest module is used.

The test runner software contains:

- a proprietary DoIP protocol stack to send arbitrary UDS requests to the DM
- components to control the test applications
- components to control the target

Prerequisites
~~~~~~~~~~~~~

Although Python is operating system independent, the test runner is only supported under Linux.


Binary Test Specifications
--------------------------

.. toctree::
   :maxdepth: 1
   :glob:

   ../../capl_tests/doip/BinaryTest/TestScript/index.rst

   **

Binary Test Results
-------------------

.. toctree::
   :maxdepth: 1

   ../../../../docs/test_results/bt_results.rst
