Steps to configure an Adaptive Application
==========================================

Build an Application
--------------------

In general the application would require to use two libraries: `log-framework-if` and `core-types`.

* `log-framework-if` will provide an API to initialize logging functionality and later on use it to log application-specific messages.
* `core-types` is required as it provides base types while also being responsible for initialization of the Adaptive Runtime.

The following represents the component diagram view -

.. image:: ../images/DummyApp/Component_Diagram.png


Logging with Log&Trace Framework
--------------------------------

Once dependencies are available, the next steps shall be followed in order to be able to log the message -

- Initialize the AUTOSAR Adaptive Runtime by calling ``ara::core::Initialize()``. After that the functionality provided
  by any of the xAAP services via libraries, including LOG, may be used.
- Next it is required to create a ``Logger`` instance **only** via a call to one of the overloads of the public
  ``ara::log::CreateLogger()`` API.
- Now using the ``Logger`` instance, it is possible to generate log messages via the creation of ``LogStream`` objects.
  E.g. via a call to ``Logger.LogInfo("Hello, World!")``

The following represents the sequence diagram view -

.. image:: ../images/DummyApp/Sequence_Diagram.png


.. _dummy_app_cfg:

Configuration
-------------

- Implementing and compiling the application is not sufficient to view the expected logs. The most important step is to
  create the right LOG configuration.
- The following diagram illustrates the minimal set of ``arxml`` elements that need to be configured -

.. image:: ../images/R21-11_schema.png

- The diagram below represents steps that are required to configure the application -

.. image:: ../images/DummyApp/Configuration_Steps.png

.. note::
    Please refer to the :ref:`Configuration & Integration <product_doc_cfg_int>` section of the Product Documentation,
    for more information regarding the configurable LOG parameters for user applications.

- Once a configuration is ready, we may save the project and will get the configuration files in ``.arxml`` format.
- After that, using the tool ``vrte_fs`` and as additional input the LOG ecucfg DSL files, which describe the logic of how
  to transform ``arxml`` log parameters to flatbuffers format, we generate the flat-configuration binary and header files.
- There is also a possibility to generate these files using ISOLAR VRTE. For that, we have to right click on our project
  and select the ``Generate flatbuffers config`` option.
- Once done, these files will be consumed by the LOG libraries in order to read the configuration.


Deployment
----------

- Once we have all the required binaries and configuration files, we can deploy it on the target.
- To receive logs via any DLT Client application like ``DLT-Viewer``, DLT Daemon process (``rb-dltd``) is required as
  it would receive logs from the LOG libraries and forward them over the network.

The following diagram shows how such a deployment looks -

.. image:: ../images/DummyApp/Target_Diagram.png


Runtime
-------

- In order to run the Application, it is required to deploy the compiled binary and used libraries (at least
  ``librb-aralog-if.so``, ``librb-aralog-core.so`` and ``libcore-types.so``)
- However, the list is not complete as deploying of libraries could include additional transitive dependencies
  (``exm-executionclient-lib`` and ``flatcfg-lib``)
- We would also need our configuration in ``.bin`` format, which we get in the previous configuration step.
- To enable flatcfg to read the configuration, the environment variable ``ECUCFG_ENV_VAR_ROOTFOLDER`` needs to be set
  for the Application.
- It should contain the complete path of the directory in which the respective ``log_<AppName>_<SWCL-name>_flatcfg.bin`` file is located.

After having completed all the above steps, logs from the Application must now be visible on the configured output destination.
Happy debugging!
