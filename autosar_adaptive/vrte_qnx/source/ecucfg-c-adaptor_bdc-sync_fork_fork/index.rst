#########################
Log Configuration Adaptor
#########################

- This non-AUTOSAR adaptor module implements C-style wrapper APIs for the C++ methods of flatcfg, specifically for usage
  by DLT Daemon.
- It is a static library that is compiled into DLT Daemon, for the purposes of retrieving the LOG configuration in
  the AUTOSAR Adaptive (ARA) world via arxml/flatbuffers configuration.


.. toctree::
   :maxdepth: 1
   :caption: Documentation

   docs/delivery_notes/delivery_notes.rst
   docs/delivery_notes/known_limitations.rst
   docs/product_doc/product_doc.rst


.. toctree::
   :maxdepth: 1
   :caption: User Guide

   docs/product_doc/user_docs/how_to.rst


.. toctree::
   :maxdepth: 1
   :caption: Engineering artifacts

   docs/requirements/SWS_log_cfg_adaptor.rst
   docs/architecture/architecture.rst
   docs/detailed_design/detailed_design.rst
   tests/index.rst
   docs/work_items.rst


.. toctree::
   :maxdepth: 1
   :caption: Standard Reports

   _tools/process/reports/report.rst
