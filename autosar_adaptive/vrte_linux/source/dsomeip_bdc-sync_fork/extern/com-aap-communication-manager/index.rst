Communication Management
=====================================================
Communication Management is a Functional Cluster within the Adaptive Platform architecture.
As a Functional Cluster, Communication Management presents a C++ API to applications
that implements service-oriented communication. A service is a functional unit offered by
an application that can be dynamically discovered by another application at run-time and
invoked.

The Communication Management C++ API is implemented within the namespace ara::com and provides 
the service-oriented communication (provider Skeleton and client Proxy classes). It also supports 
service discovery to enable clients and services to be connected.


.. toctree::
   :maxdepth: 1
   :caption: Documentation

   docs/user_doc/product-doc.rst
   docs/user_doc/pipc_migration.rst
   docs/user_doc/delivery_notes.rst
   docs/user_doc/known_limitations.rst
   docs/developer_docs/developer_docs.rst
   concepts/concepts.rst


.. toctree::
   :maxdepth: 1
   :caption: Engineering artifacts

   docs/requirements/requirements.rst
   docs/architecture/architecture.rst
   docs/detailed_design/detailed_design.rst
   docs/tests/index.rst
   docs/work-items.rst


.. toctree::
   :maxdepth: 1
   :caption: COM Reports

   docs/reports/reports_sws_com.rst
   docs/reports/reports_prs_e2e.rst
   docs/reports/reports_testing_and_wis.rst
   docs/reports/problems.rst


.. toctree::
   :maxdepth: 1
   :name: Standard Reports
   :caption: Standard Reports

   _tools/process/reports/report.rst  
