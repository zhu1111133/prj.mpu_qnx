Dummy ExMConfig library
***********************

.. warning::
    - This library was used for modelling at CPP level (and not ARXML) the EXM configuration.
       - Also called "Manual configuration". 
    - This library shall NOT be used anymore for that purpose since 2020, when the EcuCfg modul allowed to work with ARXML files.

.. note::
    Since the ExecutionManagement code is still tighly coupled with this old library, 
    until it gets properly removed from the code, it has to exist.

    The ExecutionManagement daemon has to find it at startup.


Compilation and deployment of ExMConfig
--------------------------------------
- The ExMConfig library has to be compiled and deployed within all other libraries.
- In case this library is not in the /opt/vrte/lib, then the LD_LIBRARY_PATH has to contain the location of this library as well.

.. warning::

    In case a customized ExMConfig library is needed, a temporary replacement of the existing dummy ExMConfig shall be done.
    Once the customized ExMConfig library is no more needed, the dummy ExMConfig library shall be used again.


Dummy content of ExMConfig library
----------------------------------

- Mandatory files and structure:

| |_ exm_config
| |____src
| |______ErrorHook.cpp
| |______ExMConfig.cpp
| |______ExMConfig.hpp
| |____CMakeLists.txt


ErrorHook.cpp
=============

.. literalinclude:: ../../../deliverables/src/legacy_exm_config_empty/src/ErrorHook.cpp
    :language: cpp

ExMConfig.cpp
=============

.. literalinclude:: ../../../deliverables/src/legacy_exm_config_empty/src/ExMConfig.cpp
    :language: cpp

ExMConfig.hpp
=============

.. literalinclude:: ../../../deliverables/src/legacy_exm_config_empty/src/ExMConfig.hpp
    :language: cpp

CMakeLists.txt
==============

.. literalinclude:: ../../../deliverables/src/legacy_exm_config_empty/CMakeLists.txt
    :language: cmake