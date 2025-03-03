Component Tests
===============

.. toctree::
   :maxdepth: 1

   ConsoleEquivalence_SCT/ConsoleEquivalence_sct_spec.rst
   core_fifo_SCT/core_fifo_SCT.rst
   core_flatcfg_SCT/core_flatcfg_SCT.rst
   DisableLogging_SCT/DisableLogging_sct_spec.rst
   flatcfg_SCT/flatcfg_SCT.rst
   Injection_SCT/Injection_sct_spec.rst
   RemoteSink_SCT/RemoteSink_sct_spec.rst

Test results
************

.. test-file:: ConsoleEquivalence_SCT
   :id: SCT_TC_CONSOLEADAPTOR
   :file: _test_reports/_ct_reports/pytest_execution_report.xml
   :auto_suites:
   :auto_cases:
   :tags: SCT
   :collapse: FALSE
   :links: TS_COMPONENT_CONSOLEADAPTOR

.. test-file:: Fifo Core Integration Test
   :id: SCT_TC_CORE_FIFO
   :file: _test_reports/_ct_reports/pytest_execution_report.xml
   :auto_suites:
   :auto_cases:
   :tags: SCT
   :collapse: FALSE
   :links: TS_COMPONENT_CORE_FIFO

.. test-file:: core_flatcfg_SCT
   :id: SCT_TC_CORE_FLATCFG
   :file: _test_reports/_ct_reports/pytest_execution_report.xml
   :auto_suites:
   :auto_cases:
   :tags: SCT
   :collapse: FALSE
   :links: TS_COMPONENT_CORE_FLATCFG

.. test-case:: DisableLogging_SCT
   :id: SCT_TC_DISABLELOGGING
   :file: _test_reports/_ct_reports/pytest_execution_report.xml
   :suite: CT
   :tags: SCT
   :case: test_disable_logging
   :collapse: FALSE
   :links: TS_COMPONENT_DISABLELOGGING

.. test-file:: flatcfg_SCT
   :id: SCT_TC_FLATCFG
   :file: _test_reports/_ct_reports/pytest_execution_report.xml
   :auto_suites:
   :auto_cases:
   :tags: SCT
   :collapse: FALSE
   :links: TS_COMPONENT_FLATCFG

.. test-file:: Injection_SCT
   :id: SCT_TC_INJECTION
   :file: _test_reports/_ct_reports/pytest_execution_report.xml
   :auto_suites:
   :auto_cases:
   :tags: SCT
   :collapse: FALSE
   :links: TS_COMPONENT_INJECTION
