..
   Copyright (c) 2021 Robert Bosch GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4


dia_vrte_dmconfig
====================================

.. sw_comp:: dia_vrte_dmconfig
   :id: SC_dia_vrte_dmconfig
   :status: accepted

   The component dia_vrte_dmconfig manages the reading of transport layer (DOIP) and microcore configuration and stores them in a tree fomat for rb-dm (microcore) running on the VRTE platform.

Design Decisions
----------------

.. des_dec:: DOIP and microcore configuration is available as flatbuffers
   :id: DD_dia_vrte_dmconfig_01
   :status: accepted
   :relates_to: SC_dia_vrte_dmconfig

   The DOIP and microcore configuration is loaded as flatbuffers. 
   This configuration is then read from the flatbuffers and stored in a tree format via the ConfigurationParser.