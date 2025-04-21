.. include:: common_includes.txt

.. _|docID|-section-testing:

Testing & debugging
===================

Test Suite
----------
Documentation of architectural test features (e.g. environment for simulation or prototyping, support for automated tests, unit tests) and special test equipment needed for testing and debugging.

The scope of the Test Suite team is to create test frameworks that could be used to test every SW, which is developed by Bosch and its 3rd party suppliers for project. Test Suite component strives towards Continuous enrichment and improvement throughout project development cycle. All the necessary Test Suite is integrated into Bosch Continuous Integration tool chain for automation and execution of the Test Cases belonging to all domains.
To test features spread across multiple domains, several combinations of Test Suite needs to be picked up and made to work together to satisfy the test case. This would require an external System Level Test framework running on PC side.
Below Block diagram shows the different test suite components

.. image:: https://inside-docupedia.bosch.com/confluence2/download/attachments/402560980/Test_Suite1.png
   :alt: Camera Overview
   :align: center
   :width: 7.0in
            

VIP Test Suite
~~~~~~~~~~~~~~
UTF is used for validating the AUTOSAR software. This is implemented as a Complex Device Driver. It provides the framework for performing Black-box, White-box and the Grey-box testing. It helps in testing of corner cases in the code by simulating the conditions that are difficult to be created in the test labs. The triggering of the test cases can happen through DLT.

Reference: https://inside-docupedia.bosch.com/confluence/display/ChinaConvergence/%5BUTF%5D+1.UTF+OVERVIEW

RBS Test Suite 
~~~~~~~~~~~~~~

RBS [Rest Bus Simulation] Test Suite is primarily used to simulate the various buses on which interacts with. 
Based on the architecture, the following RBS Test Suites are envisioned

* CAN/LIN - CANoe based RBS to simulate other ECUs on CAN/LIN

.. image:: https://inside-docupedia.bosch.com/confluence2/download/attachments/402560980/Test_Suite2.png
   :alt: Camera Overview
   :align: center
   :width: 7.0in

Bosch Logging 
-------------

Exe_LogService is the core module of log function. We use DLT Demon to collect the logs of AutoSar, AOS and VRTE and store the data to disk. R core and A core log can be used DLT View to view log.

.. image:: https://inside-docupedia.bosch.com/confluence2/download/attachments/220470416/Log.png
   :alt: Camera Overview
   :align: center
   :width: 7.0in

For more detail design information,please refer to SWCDD_MidTrim_Log_.

   
* R core sends logs through ETH and directly connects to rb_dltd.  
* R core uses non-verbose to output logs.  
* AOS App uses librb-alt.so to transmit logs, which can be sent to rb_dltd.  
* horizon and Linux/QNX logs are converted to DLT logs through dlt-linux-system/dlt-qnx-system and transmitted to rb_dltd.  