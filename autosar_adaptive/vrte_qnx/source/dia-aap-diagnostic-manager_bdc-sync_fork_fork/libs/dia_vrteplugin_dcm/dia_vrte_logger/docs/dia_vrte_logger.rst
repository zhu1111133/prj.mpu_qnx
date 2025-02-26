..
   @copyright (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4


dia_vrte_logger
================

.. sw_comp:: dia_vrte_logger
   :id: SC_dia_vrte_logger
   :status: accepted

   The software component dia_vrte_logger provides the log and trace functionality for diag-daemon.


Design Decisions
----------------

.. des_dec:: dia_vrte_logger implements an AdapterLogger that logs messages via ara::log
   :id: DD_dia_vrte_logger_01
   :status: accepted
   :relates_to: SC_dia_vrte_logger

   The component :need:`SC_dia_vrte_logger` has the log and trace functionality provided for the diag-daemon.
   This is achieved by implementing the AdapterLogger, that in turn logs messages via ara::log.

   Considered alternatives
   -----------------------

      The decision about potential alternatives was made before the current process design rollout and is therefore not documented.
