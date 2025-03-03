***************
getConfigPath()
***************

Implements
========== 

   - :need:`DD_FLATCFG_ENV_VAR_CONFIG_PATH`


Implemented by
==============

   :cpp:func:`flatcfg::FlatCfg::getConfigPath`


Task
====

   - Get the path to the configuration files.


Design Decisions
================

   .. des_dec:: Encapsulate obtaining of configuration-files path in own function
      :id: DD_FLATCFG_GET_CONFIG_PATH
      :status: accepted
      :relates_to: SC_FLATCFG

      To be able to change the way how and from where the path to the configuration files is obtained,
      the logic shall be encapsulated in an own function.


   .. des_dec:: Internally the path to the config files always ends with a "/"
      :id: DD_FLATCFG_CONFIG_PATH_SLASH
      :status: accepted
      :relates_to: SC_FLATCFG

      To be able to consistently and easily handle the config-path, it has to be ensured
      that the last character is a "/".

      Benefit: no handling of the "/" in multiple places is necessary as one can rely on having
      it already in the variable.


   .. des_dec:: Name of the environment variable
      :id: DD_FLATCFG_ENV_VAR_NAME
      :status: accepted
      :relates_to: SC_FLATCFG

      The name of the environment variable shall be ``ECUCFG_ENV_VAR_ROOTFOLDER``


   .. des_dec:: Content of the environment variable
      :id: DD_FLATCFG_ENV_VAR_CONTENT
      :status: accepted
      :relates_to: SC_FLATCFG

      ``ECUCFG_ENV_VAR_ROOTFOLDER`` contains the full path to the configuration files.

      That means, there will not be any modifications to this path (like appending the AR-version or stuff like this)

      Reasoning: 
         
         Any internal modification of the path leads to confusion. 

         It is easier to understand and less error prone if the full path is given.
         
         Also automatically adding eg. the AR-version does not have any benefit as the developer has to still prepare the environment.


Diagrams
========

   .. uml:: 

      @startuml
         title getConfigPath()

         start
         if (getenv(ECUCFG_ENV_VAR_ROOTFOLDER)) then (successful)
            if (configPath exists) then (successful)
               :append "/" if there is none;
               :return configPath;
               stop
            else (failed)
               :return Error:kInvalidConfigPath;
               end
            endif
         else (failed)
            :return Error:kInvalidConfigPath;
            end
         endif
      @enduml
