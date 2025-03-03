..
   @copyright (c) 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4


dia_vrteadapter_app_state_management
====================================

.. sw_comp:: dia_vrteadapter_app_state_management
   :id: SC_dia_vrteadapter_app_state_management
   :status: draft

   The component dia_vrteadapter_app_state_management manages the application state of the rb-dm running on the VRTE platform.
   It handles the startup, shutdown, restart in coordination with the execution management and update management.

   .. uml:: interfaces_dia_vrteadapter_app_state_management.plantuml


Design Decisions
----------------

.. des_dec:: dia_vrteadapter_app_state_management is responsible for configuration update trigger handling
   :id: DD_dia_vrteadapter_app_state_management_01
   :status: accepted
   :relates_to: SC_dia_vrteadapter_app_state_management

   The component :need:`SC_dia_vrteadapter_app_state_management` does the general application state management in the VRTE.
   The notification from UPD about configuration changes may contain updated but also added or removed software clusters.
   As this could also mean that diagnostic instances can be started or stopped, this functionality is placed inside the :need:`SC_dia_vrteadapter_app_state_management`.

   Considered alternatives
   -----------------------

      The decision about potential alternatives was made before the current process design rollout and is therefore not documented.

..
   Detailed Design dia_vrteadapter_app_state_management
   ----------------------------------------------------

   .. toctree::
      :maxdepth: 1

      dia_vrteadapter_app_state_management_static
      dia_vrteadapter_app_state_management_dynamic
