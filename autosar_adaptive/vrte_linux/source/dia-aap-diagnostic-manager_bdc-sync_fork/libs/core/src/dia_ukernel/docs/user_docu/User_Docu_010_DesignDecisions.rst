..
   (c) 2022 Robert Bosch GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

Design Decisions
================

Here you find an overview with decisions regarding software design.

.. des_dec:: Plugin/Adapter based Approach
   :id: DD_dia_ukernel_01
   :status: accepted
   :relates_to: SC_dia_ukernel

   The extension of the µCore can be made via Plugins/Adapters. Thus the software needs to support loading of
   these extensions.

.. des_dec:: Context Management
   :id: DD_dia_ukernel_02
   :status: accepted
   :relates_to: SC_dia_ukernel

   We decided to use *Factory Design Pattern* to ensure that the :code:`ContextManager` and the **Context Management** 
   in general does not need to get aware of any Plugin specific type.