ExMConfig library for the QNX Security policy
**********************************************

.. warning::
    - This library was mainly used for modelling at CPP level (and not ARXML) the EXM configuration.
       - Also called "Manual configuration".
    - This library shall NOT be used anymore for that purpose since 2020, when the EcuCfg module allowed to work with ARXML files.

.. note::
    Since the ExecutionManagement code is still tightly coupled with this old library,
    until it gets properly removed from the code, it has to exist.

    The ExecutionManagement daemon has to find it at startup.


Compilation and deployment of ExMConfig
--------------------------------------

See :ref:`Linking an ExMConfig configuration to a specific QT<link_exmconfig_with_qt>`.

Content of the ExMConfig library
---------------------------------

- No project EXM configuration at FunctionGroup level and lower.
- No specific schedule policy and priority.
- No usage of error hooks.
- Usage of the QNX security library.

- Files and structure:

.. line-block::

    qnx_security_policy_dummy/
    ├── CMakeLists.txt
    ├── secpol
    │   ├── CMakeLists.txt
    │   ├── secpol.bin
    │   └── secpol.txt
    └── src
        ├── ErrorHook.cpp
        ├── ExMConfig.cpp
        ├── ExMConfig.hpp
        ├── SecurityPolicy.cpp
        └── SecurityPolicy.hpp


ErrorHook.cpp
=============

.. literalinclude:: ../src/ErrorHook.cpp
    :language: cpp

ExMConfig.cpp
=============
- Implementing the ExMConfig::getISecurityPolicy() method.
    - This method gets an instance of the utils::clSecurityPolicy_qt_dummy class.

.. literalinclude:: ../src/ExMConfig.cpp
    :language: cpp

ExMConfig.hpp
=============

.. literalinclude:: ../src/ExMConfig.hpp
    :language: cpp

SecurityPolicy.cpp
==================
- Implementation of clSecurityPolicy_qt_dummy::getQNXSecpol() method.
    - It is dummied to get security policy type id of SecPolB_t so that this method always returns StdReturnType::OK.

.. literalinclude:: ../src/SecurityPolicy.cpp
    :language: cpp

SecurityPolicy.hpp
==================
- Added utils::clSecurityPolicy_qt_dummy class which is inherited class of utils::ISecurityPolicy class.

.. literalinclude:: ../src/SecurityPolicy.hpp
    :language: cpp

CMakeLists.txt
==============

.. literalinclude:: ../CMakeLists.txt
    :language: cmake

secpol.txt
===========

QNX security policy abilities

.. literalinclude:: ../secpol/secpol.txt

secpol.bin
===========

Compiled version of the secpol.txt QNX security policy abilities

secpol/CMakeLists.txt
======================

Ensure deployment of the secpol.bin into the target

.. literalinclude:: ../secpol/CMakeLists.txt
    :language: cmake