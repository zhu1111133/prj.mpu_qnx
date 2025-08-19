SOME/IP & SOME/IP Service Discovery
=====================================================
SOME/IP is an automotive/embedded communication protocol which supports remote procedure calls, event notifications and the underlying serialization/wire format.

The main tasks of the Service Discovery Protocol are communicating the availability of functional entities called services in the in-vehicle communication as well as controlling the send behavior of event messages. This allows sending only event messages to receivers requiring them (Publish/Subscribe). The solution described here is also known as SOME/IP-SD (Scalable service-Oriented MiddlewarE over IP - Service Discovery).

.. toctree::
   :maxdepth: 1
   :caption: Developer Documentation
   
   docs/developer_doc/index.rst

.. toctree::
   :maxdepth: 1
   :caption: Documentation
   
   docs/user_doc/product-doc.rst
   docs/user_doc/delivery_notes.rst
   docs/user_doc/known_limitations.rst
   docs/user_doc/performance.rst

.. toctree::
   :maxdepth: 1
   :caption: Engineering artifacts

   docs/requirements/requirements.rst
   docs/external_requirements/external_requirements.rst
   docs/architecture/architecture.rst
   docs/detailed_design/detailed_design.rst
   tests/index.rst

.. toctree::
   :maxdepth: 1
   :caption: SOMEIP Reports

   docs/reports/reports_someip.rst

.. toctree::
   :maxdepth: 1
   :name: Standard Reports
   :caption: Standard Reports

   _tools/process/reports/report.rst  
