..
   (c) 2022 Robert Bosch GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

Design Decisions
================

Here you find an overview with decisions regarding software design.

.. des_dec:: Remove own Thread implementation
   :id: DD_dia_coreplugin_doip_01
   :status: accepted
   :relates_to: SC_dia_coreplugin_doip

   Due to the decision this plugin no longer needs to be able to build as a standalone library, 
   we will use the Thread implementation of µCore itself.