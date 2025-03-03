****************************
System startup and shutdown
****************************

**general startup procedure**

.. uml:: ../architecture/SequenceDiagrams/external/00_systemstartsequence.puml



**Machine view**

*startup*

.. uml:: ../architecture/SequenceDiagrams/external/01_systemstartsequence_external.puml

*shutdown*

.. uml:: ../architecture/SequenceDiagrams/external/15_systemshutdownsequence_external.puml



**StateManagement internal view**

*startup*

.. uml:: ../architecture/SequenceDiagrams/internal/15_Startup_all_components.puml

*shutdown*

At component level (internal behavior of STM) once the SIGTERM arrives:

- plugins and software components are stopped 
- the main thread is stopped

Please note, that when the STM receives the SIGTERM, most of the interactions with other processes were already terminated.
Most probably the only 2 interfaces still running are for PHM and EXM.
