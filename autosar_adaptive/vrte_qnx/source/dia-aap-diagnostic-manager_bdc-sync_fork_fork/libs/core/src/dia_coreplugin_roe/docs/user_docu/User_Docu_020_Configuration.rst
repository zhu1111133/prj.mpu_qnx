..
   @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

.. warning::
   This document is still under development and therefore serious changes are to be expected.
   If you have any questions, please contact the diagnostics team.

Plugin Configuration
====================

To adjust this plugin to your needs, you have to use our Configuration Manager.

Therefore, we have to add a :code:`ConfigurationItem` (tree based configuration structure) to
the :code:`ConfigurationManager` provided by :code:`uKernel`.

This Section clarifies which parameters are supported by this plugin during setup step.


High-Level Configuration Tree
-----------------------------

Here you can see a high-level view of the configuration tree for this plugin.

The identifier **name** used in normal tip brackets (`<name>`) **must** be used within the configuration.

The identifier **name** used in special tip brackets (`<!name!>`) can be freely selected.


.. code-block:: none

   <DCM>
      |-- CHILDREN: <ResponseOnEventInstance>[0...N]


Detailed Configuration Tree Nodes
---------------------------------

Node < *DCM* >
~~~~~~~~~~~~~~

.. code-block:: none

   Node < DCM >
    Attributes: None

    Children:
     < ResponseOnEventInstance >[0...N]

*******************************************************************************

Node < *ResponseOnEventInstance* >
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

.. code-block:: none

   Node < ResponseOnEventInstance >
    Attributes: None
     Name: "subFunction"
      Description: Enabled subfunction 
      Type: uint8_t
     Name: "eventWindows"
      Description: Supported event window values
      Type: std::vector<uint8_t>
     Name: "maxNumberOfStoredDtcStatusChangedEvents"
      Description: Maximum number of configured dtcStatusChanged events
      Type: uint8_t
     Name: "maxNumChangeOfDataIdentifierEvents"
      Description: Maximum number of configured changeOfDataIdentifier events
      Type: uint8_t
     Name: "maxNumComparisonOfValueEvents"
      Description: Maximum number of configured comparisonOfValues events
      Type: uint8_t
     Name: "maxSupportedDidLength"
      Description: Maximum size of the data of the monitored DID 
      Type: uint8_t
     Name: "responseOnEventSchedulerRate"
      Description: Rate of sampling data for all configured events
      Type: float
      
    Children: None


