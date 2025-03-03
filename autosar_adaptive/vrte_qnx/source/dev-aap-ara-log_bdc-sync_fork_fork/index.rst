#########################
xAAP Adaptive Log & Trace
#########################

- The xAAP AUTOSAR Adaptive Log & Trace module offers the logging APIs for platform services as well as Adaptive Applications.
- The implementation forwards log message information onto the console (standard output stream), into a log file present on the
  file system or a remote client application over the communication interface, using the AUTOSAR DLT protocol.

.. image:: docs/visuals/LOG_overview.drawio.png
   :align: center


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
   docs/product_doc/user_docs/log-faq.rst


.. toctree::
   :maxdepth: 1
   :caption: Engineering artifacts

   docs/requirements/requirements.rst
   docs/architecture/architecture.rst
   docs/detailed_design/detailed_design.rst
   tests/index.rst
   docs/work_items.rst


.. toctree::
   :maxdepth: 1
   :caption: Standard Reports

   _tools/process/reports/report.rst


.. toctree::
   :maxdepth: 1
   :caption: Custom Chapters

   docs/product_doc/safety-uses.rst
   docs/product_doc/os-security.rst
