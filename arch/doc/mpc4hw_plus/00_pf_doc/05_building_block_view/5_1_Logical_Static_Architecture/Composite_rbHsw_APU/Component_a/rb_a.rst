.. _rb_a:

rb<component name>
==================

Short Description
-----------------
- Give a short description of the component and how this contribution contribute to ECU at high level.

Overview Diagram
----------------

Static View
'''''''''''

.. image:: drawio_designs/component_a_static.drawio.svg
   :scale: 100%

Dynamic View
''''''''''''

.. note:: 
   Show the timing diagram of execution with clearly showing how the component is getting started and interface
   interaction with various component and what kind of result expected from the component and conditions at
   high level. 

Interfaces
----------

.. toctree::
   :maxdepth: 2
   :caption: Contents

.. code-block:: C

   specify the interface names interacting with other components as shown in below example.
   rba_ten rba_TriggerShutdown(void);

Traceability
------------

SWRS Requirements
'''''''''''''''''

.. table:: SWRS requirements (n.a.)
    :widths: auto

    ================================= ===============================================================================================================================================
    Name                              Links
    ================================= ===============================================================================================================================================
    component name                    Requirement Link
    ================================= ===============================================================================================================================================



**Integration Test Verification Criteria**
------------------------------------------

.. note:: Provide the Swe2 requirement and verification criteria in standard requirement format.
