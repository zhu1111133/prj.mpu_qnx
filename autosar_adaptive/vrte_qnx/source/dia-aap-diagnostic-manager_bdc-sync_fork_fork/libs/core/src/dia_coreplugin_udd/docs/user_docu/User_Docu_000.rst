..
   (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

This guide gives a detailed overview of the configuration and information about the internal behavior
that is of interest to the end user.

Software Component Description
==============================

.. sw_comp:: dia_coreplugin_udd
   :id: SC_dia_coreplugin_udd
   :status: accepted

   The responsibility of the **Unified Diagnostics Driver** (:term:`UDD`) plugin is to provide an abstract
   interface to communication channels connected to engines. Via a facade engines and communication channels
   are completely decoupled from each other. This means that an engine does not know any details about the
   communication channel it is connected to and on the other hand communication channels do not know the
   concrete engine they are connected to. Engines query for communication channels by passing their instance
   identifier to the query. Connections are configured with help of a factory that registers connection
   information at the facade of the :term:`UDD` plugin

   A communication channel typically encapsulates a concrete transport protocol layer stack to connect
   the diagnostics application to an external tester via ethernet, :term:`CAN` or custom car networks.


Internal Dependencies
---------------------

Dependencies of the dia_coreplugin_udd library.

.. sw_bin:: libdia_coreplugin_udd
   :id: SB_dia_coreplugin_udd
   :status: accepted
   :includes: SC_dia_coreplugin_udd, SB_dia_coreplugin_props, SB_dia_ukernel
   :bin_type: shared_lib
   :safety_level: QM

   Contains the :need:`SC_dia_coreplugin_udd`.

Code Documentation
==================

.. note::
   For source code documentation inclusive detailed class design, we want to refer to
   the Doxygen documentation (:linkdoxygen:`CorePlugin Udd <classdia_1_1udd_1_1CorePluginUdd.html>`).

