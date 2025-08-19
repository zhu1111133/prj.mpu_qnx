##############################
Identity and Access Management
##############################

Identity and Access Management ensures that only the right authorized identities can access the right resources. 
In the context of AUTOSAR AP, identities would refer to Adaptive Applications, or their hosts, 
and resources to any functionality supported and exposed by Functional Clusters APIs within AP.

.. image:: docs/images/IAM_Overview.png

The objective of IAM in AUTOSAR AP is essentially to prevent a malfunctioning or
compromised Adaptive Application from accessing services or resources that were not
intended to be accessed by the application’s designer and the integrator.

.. toctree::
   :maxdepth: 1
   :caption: Engineering Artifacts
   
   docs/IAM_FC_Documentation.rst
   docs/IAM_Product_Documentation.rst
   docs/requirements/requirements.rst
   docs/architecture/architecture.rst
   docs/detailed-design/detailed-design.rst
   tests/index.rst

.. toctree::
   :maxdepth: 1
   :caption: Reports
   
   docs/reports/coverage.rst
   docs/work_items.rst

.. toctree::
   :maxdepth: 1
   :name: Standard Reports
   :caption: Standard Reports

   _tools/process/reports/report.rst
