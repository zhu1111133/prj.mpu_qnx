ExMConfig library for the schedule policy Other
************************************************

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
- Defining schedule policy Other with priority value for each platform.
    - For Linux, defining priority value to 0.
    - For QNX, defining priority value to 1.
- No usage of error hooks.
- No usage of the QNX security library.

- Files and structure:

.. line-block::

    other_sched/
    ├── CMakeLists.txt
    └── src
        ├── ErrorHook.cpp
        ├── ExMConfig.cpp
        └── ExMConfig.hpp


ErrorHook.cpp
=============

.. literalinclude:: ../src/ErrorHook.cpp
    :language: cpp

ExMConfig.cpp
=============
- Implementing the ExMConfig::get_em_sched() method.
    - This method sets the scheduling policy value to Other(SCHED_OTHER) and the scheduling priority value for each platform.
        - For Linux, set the scheduling priority value to 0.
        - For QNX, set the scheduling priority value to 1.
    - The return value of the method returns StdReturnType::OK.

.. literalinclude:: ../src/ExMConfig.cpp
    :language: cpp


ExMConfig.hpp
=============

.. literalinclude:: ../src/ExMConfig.hpp
    :language: cpp

CMakeLists.txt
==============

.. literalinclude:: ../CMakeLists.txt
    :language: cmake
