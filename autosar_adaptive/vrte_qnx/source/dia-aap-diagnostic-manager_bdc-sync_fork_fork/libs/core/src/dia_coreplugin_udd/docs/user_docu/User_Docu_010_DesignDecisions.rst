..
   @copyright (c) 2022 Robert Bosch GmbH. All rights reserved.
   @copyright (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

Design Decisions
================

Here you find an overview with decisions regarding software design.

.. des_dec:: IDriver interface
   :id: DD_dia_coreplugin_udd_01
   :status: accepted
   :relates_to: SC_dia_coreplugin_udd

   To separate transportation layer (e.g. :term:`DoIP`) and communication channel other plugins are talking to,
   we introduced this intermediate layer (:code:`udd_IDriver`).
   A new transportation layer will be derived from this plugin
   interface and thus other plugins can be developed using this :term:`UDD` interface to be generic and
   independent of the used target transportation layer.

   Considered alternatives
   -----------------------

      The decision about potential alternatives was made before the current process design rollout and is therefore not documented.
