.. 
   (c) 2021 Robert Bosch GmbH. All rights reserved.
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


Configuration Management
========================

A high-level overview of the parser handling for configuration Management is visualized in the image below.

.. uml:: ../model/ConfigurationManager/static_structure_configuration_management.plantuml
   :caption: Static View of the Configuration Management.


High-Level Configuration Tree
-----------------------------

Here you can see a high-level view of the configuration tree for this plugin. 

The identifier **name** used in normal tip brackets (`<name>`) **must** be used within the configuration.

The identifier **name** used in special tip brackets (`<!name!>`) can be freely selected.


.. code-block:: none

   TODO


Detailed Configuration Tree Nodes
---------------------------------

TODO