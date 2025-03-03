.. _aralog_detailed_design:

###############
Detailed Design
###############

***************************
Low Level (Detailed) Design
***************************

.. toctree::
   :maxdepth: 1

   dd_logging_core.rst
   dd_internal_init.rst   
   dd_console_logging.rst
   dd_safe_ipc.rst
   dd_dlt_offlinestorage.rst
   dd_log_multiple_sinks_behavior.rst

****************************
Detailed Design from Sources
****************************

Namespace ara::log
==================

.. doxygenfile:: logger.h
   :project: dev-aap-ara-log

.. doxygenfile:: log_stream.h
   :project: dev-aap-ara-log

.. doxygenfile:: sync.h
   :project: dev-aap-ara-log

.. doxygenfile:: common.h
   :project: dev-aap-ara-log

Namespace bosch::vrte::log
==========================

.. doxygennamespace:: bosch::vrte::log
   :project: dev-aap-ara-log
