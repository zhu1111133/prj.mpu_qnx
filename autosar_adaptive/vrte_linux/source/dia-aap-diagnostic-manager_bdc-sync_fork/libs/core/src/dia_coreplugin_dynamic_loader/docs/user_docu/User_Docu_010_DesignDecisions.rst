..
   (c) 2022 Robert Bosch GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

Design Decisions
================

Here you find an overview with decisions regarding software design.

.. des_dec:: Dynamic Loading Plugin
   :id: DD_dia_coreplugin_dynamic_loader_01
   :status: accepted
   :relates_to: SC_dia_coreplugin_dynamic_loader

   To follow our vision within the µCore, we created a plugin for dynamic loading of Plugins/Adapters
   during runtime.