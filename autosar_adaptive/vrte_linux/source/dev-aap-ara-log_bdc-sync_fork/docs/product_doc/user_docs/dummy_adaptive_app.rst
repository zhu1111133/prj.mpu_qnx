Steps to configure a Dummy Adaptive Application
===============================================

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

* Initialize Adaptive Autosar Runtime by calling `ara::core::Initialize()`. After that the functionality provided by any other VRTE libraries can be used.
* Next it is required to create an instance of Logger object. This should be done via a call to `ara::log::CreateLogger()` API.
* Now using the `Logger` instance it is possible to log messages, e.g. `Logger.LogInfo("Message");`

The following represents the sequence diagram view -

.. image:: ../images/DummyApp/Sequence_Diagram.png


Configuration
-------------
Implementing and compiling the application is not sufficient to view the expected logs.
The most important step is to create the right LOG configuration.

The following diagram illustrates the minimal set of arxml elements that need to be configured -

.. image:: ../images/R21-11_schema.png

The diagram below represents steps that are required to configure the application -

.. image:: ../images/DummyApp/Configuration_Steps.png

.. note::

    Please refer to the Configuration & Integration Section in the Product Documentation,
    for more information regarding the configurable LOG parameters for user applications.

Once a configuration is ready, we may save the project and we will get configuration files in `.arxml` format.
After that, using the tool `vrte_fs` and as additional input `LOG.ecucfgdsl`, which describes the logic of how to convert ARXML log parameters, we generate `JSON` and `logflatcfg.fbs` files.
There is also a possibility to generate these files using Adaptive Studio itself. For that we have to click on `Generate flatbuffer config` for our project.

When we have configuration in `JSON` and `fbs` format, we should generate `.bin` and `.h` header files using `flatc` compiler from Google Flatbuffers.
Once done, these files will be consumed by `log-framework-if` in order to read the configuration.


Deployment
----------
Once we have all the required binaries and configuration files, we can deploy it on the target.
To consume logs via `dlt-viewer`, DLT Daemon process (`rb-dltd`) is required as it would receive logs from `log-framework-if` and forward them over the network.

The following diagram shows how such a deployment looks -

.. image:: ../images/DummyApp/Target_Diagram.png


Runtime
-------
In order to run DummyApp, it is required to deploy the compiled binary and used libraries (at least librb-aralog-if.so, librb-aralog-core.so and librb-coretypes.so).
However, the list is not complete as deploying of libraries could include additional transitive dependencies (flatcfg-lib ...)

We would also need our configuration in `.bin` format, which we get in the previous configuration step.
To enable flatcfg to read the configuration, the environment variable `ECUCFG_ENV_VAR_ROOTFOLDER` needs to be set for the DummyApp.
It should contain the complete path of the directory in which the respective `log_DummyApp_<SWCL-name>_flatcfg.bin` file is located.


After having completed all the above steps, the logs from DummyApp must now be visible on the configured output destination.
Happy debugging!
