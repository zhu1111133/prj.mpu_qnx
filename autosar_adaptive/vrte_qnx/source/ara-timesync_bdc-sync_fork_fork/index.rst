#############################
Adaptive Time Synchronization
#############################

- Time Synchronization between different applications and/or ECUs is of paramount importance when correlation of different
  events across a distributed system is needed, either to track such events in time or to trigger them at an accurate point
  in time.
- The Time-Synchronization (TSync) module is responsible for providing users with the functionality to retrieve time
  information synchronized with other entities / ECUs.

.. image:: docs/visuals/TSYNC_overview.drawio.png
   :align: center


.. toctree::
   :maxdepth: 1
   :caption: Documentation

   docs/delivery_notes/delivery_notes.rst
   docs/delivery_notes/delivery_notes_deprecated.rst
   docs/delivery_notes/known_limitations.rst
   docs/product_doc/product_doc.rst


.. toctree::
   :maxdepth: 1
   :caption: Engineering Artifacts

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

   docs/product_doc/os-security.rst
