..
   (c) 2022 Robert Bosch GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

Design Decisions
================

Here you find an overview with decisions regarding software design.

.. des_dec:: Sharing of the same persistency module configuration
   :id: DD_dia_coreplugin_roe_01
   :status: accepted
   :relates_to: SC_dia_coreplugin_roe

   ResponseOnEvent and EventMemory are sharing the same persistency module configuration (filearray).
   Additionally, ResponseOnEvent uses a separate file to store its data.
   This file will be stored at this path: /opt/vrte/dia-aap-diagnostic-manager/var/ResponseOnEvent/master.