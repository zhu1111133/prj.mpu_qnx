Log and Trace Architecture Design
==================================

.. toctree::
   :maxdepth: 3

==================================
Function Overview 
==================================

Log trace system need to collect all domains' logs and restore them into flash.
Also online log tool is also supported to collect real-time log and filter expected logs.
The function Overview concept as below:

.. image:: ./drawio/log_trace_overview.drawio.png

==================================
Use Case Diagram
==================================

Generally, there's two use cases: store log file and support online log tool debugging.
Since multiple domains avaiable in our system, so each domain need to consider above two use cases.

.. image:: ./drawio/log_trace_use_case.drawio.png

========================================
Static Architecture Design on High Level
========================================

.. image:: ./drawio/log_trace_architecture.drawio.png

=========================================
Dynamic Architecture Design on High Level
=========================================