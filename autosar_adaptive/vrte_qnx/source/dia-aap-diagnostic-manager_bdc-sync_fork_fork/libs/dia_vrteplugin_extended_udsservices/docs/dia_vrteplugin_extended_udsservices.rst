..
   @copyright 2023 ETAS GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4


dia_vrteplugin_extended_udsservices
====================================

.. sw_comp:: dia_vrteplugin_extended_udsservices
   :id: SC_dia_vrteplugin_extended_udsservices
   :status: accepted

   The component dia_vrteplugin_extended_udsservices supoorts following functions.

   *  TesterPresentListener

   About TesterPresentListener
   ^^^^^^^^^^^^^^^^^^^^^^^^^^^

   The component dia_vrteplugin_extended_udsservices manages TesterPresentListener activation. TesterPresentListener sends bool value for onTesterPresent
   call by Client.

   .. uml:: interfaces_dia_vrteplugin_extended_udsservices.plantuml

Design Decisions
----------------

.. des_dec:: dia_vrteplugin_extended_udsservices implements wave 3 project related udsservices
   :id: DD_dia_vrteplugin_extended_udsservices_01
   :status: accepted
   :relates_to: SC_dia_vrteplugin_extended_udsservices

   The component :need:`SC_dia_vrteplugin_extended_udsservices` implements wave 3 related services.

.. des_dec:: dia_vrteplugin_extended_udsservices implements TesterPresentListener service
   :id: DD_dia_vrteplugin_extended_udsservices_02
   :status: accepted
   :relates_to: SC_dia_vrteplugin_extended_udsservices

   The component :need:`SC_dia_vrteplugin_extended_udsservices` implements TesterPresentListener.

Detailed Design dia_vrte_flatcfg
-------------------------------------------------

.. toctree::
    :maxdepth: 1

   dia_vrteplugin_extended_udsservices_static
   dia_vrteplugin_extended_udsservices_dynamic
