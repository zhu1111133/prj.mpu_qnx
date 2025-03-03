######################
ara::per Documentation
######################

The Persistency Functional Cluster provides access to Adaptive Applications to the underlying file system – this is necessary for two reasons.
Firstly, the Persistency Functional Cluster enables the Platform to enforce access control and resource management for storage and, secondly,
the PSE51 sub-set of POSIX supported by AUTOSAR for Adaptive Applications does not allow direct access to the file system and therefore a platform abstraction is required.
Adaptive Applications can use the Persistency Functional Cluster to store state across multiple driving cycles, access configuration data, etc.

.. toctree::
   :maxdepth: 2
   :caption: Documentation

   docs/delivery_notes/delivery_notes.rst
   docs/product_doc/known_limitations.rst
   docs/product_doc/product_doc.rst


.. toctree::
   :maxdepth: 1
   :caption: Engineering artifacts

   docs/requirements/AUTOSAR_TPS_ManifestSpecification/AUTOSAR_TPS_ManifestSpecification.rst

   docs/requirements/AUTOSAR_SWS_Persistency/AUTOSAR_SWS_Persistency.rst
   docs/requirements/AUTOSAR_SWS_Persistency_Ext/AUTOSAR_SWS_Persistency_Ext.rst

   docs/requirements/AUTOSAR_SWS_Persistency/AUTOSAR_SWS_Persistency_analysis.rst

   docs/requirements/AUTOSAR_SWS_Persistency/deleted_requirements.rst

   docs/architecture/architecture.rst

   docs/detailed_design/detailed_design.rst

   docs/testing/testing.rst

   docs/work_items.rst

   docs/test_results/test_results.rst


.. toctree::
   :maxdepth: 1
   :name: Standard Reports
   :caption: Standard Reports

   _tools/process/reports/report.rst

.. toctree::
   :maxdepth: 1
   :caption: Custom Reports

   docs/reports/internal_reports.rst
