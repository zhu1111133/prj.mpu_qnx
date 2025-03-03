**************************
Acronyms and Abbreviations
**************************

The glossary below includes acronyms and abbreviations relevant to the specification or implementation of `Health
Monitoring`_ that are not included in the [`DOC_TR_2d_Glossary`_].


   +-------------------+-------------------------------------------------------+
   | **Abbreviation:** | **Description:**                                      |
   +===================+=======================================================+
   | _`E2E`\           | AUTOSAR End to End communication protection mechanism |
   +-------------------+-------------------------------------------------------+
   | _`PHM`\           | Platform Health Management                            |
   +-------------------+-------------------------------------------------------+
   | _`SE`\            | Supervised Entity                                     |
   +-------------------+-------------------------------------------------------+


.. _tab_3a_Acryms__13839263:

   +--------------------------------+--------------------------------------------------------------------------------------------------------------------------+
   | **Acronym:**                   | **Description:**                                                                                                         |
   +--------------------------------+--------------------------------------------------------------------------------------------------------------------------+
   | _`Alive Supervision`\          | Mechanism to check the timing constraints of cyclic `Supervised Entity`_ to be within the configured min and max limits. |
   +--------------------------------+--------------------------------------------------------------------------------------------------------------------------+
   | _`ara::com`\                   | Communication middleware for the `AUTOSAR Adaptive Platform`_                                                            |
   +--------------------------------+--------------------------------------------------------------------------------------------------------------------------+
   | _`AUTOSAR Adaptive Platform`\  | see [`DOC_TR_2d_Glossary`_] AUTOSAR Glossary                                                                             |
   +--------------------------------+--------------------------------------------------------------------------------------------------------------------------+
   | _`Checkpoint`\                 | A point in the control flow of a `Supervised Entity`_ where the activity is reported.                                    |
   +--------------------------------+--------------------------------------------------------------------------------------------------------------------------+
   | _`Daisy chaining`\             | Chaining multiple instances of `Health Monitoring`_                                                                      |
   +--------------------------------+--------------------------------------------------------------------------------------------------------------------------+
   | _`Deadline Supervision`\       | Mechanism to check that the timing constraints for execution of the transition from a *Deadline Start* `Checkpoint`_ to  |
   |                                | a corresponding *Deadline End* `Checkpoint`_ are within the configured min and max limits.                               |
   +--------------------------------+--------------------------------------------------------------------------------------------------------------------------+
   | _`Function Group`\             | A `Function Group`_ is a set of coherent `Process`_, which need to be controlled consistently. Depending on the state    |
   |                                | of the `Function Group`_, `Process`_ are started or terminated.                                                          |
   +--------------------------------+--------------------------------------------------------------------------------------------------------------------------+
   | _`Global Supervision Status`\  | Status that summarizes the `Local Supervision Status`_ of all `Supervised Entity`_ of a software subsystem.              |
   +--------------------------------+--------------------------------------------------------------------------------------------------------------------------+
   | _`Health Channel`\             | Channel providing information about the `Health Status`_ of a (sub)system. This might be the `Global Supervision         |
   |                                | Status`_ of an application, the result any test routine or the status reported by a (sub)system (e.g. voltage            |
   |                                | monitoring, OS kernel, ECU status, ...).                                                                                 |
   +--------------------------------+--------------------------------------------------------------------------------------------------------------------------+
   | _`Health Channel Supervision`\ | Check if the health indicators registered by the supervised software are within the tolerances/limits.                   |
   +--------------------------------+--------------------------------------------------------------------------------------------------------------------------+
   | _`Health Monitoring`\          | Supervision of the software behaviour for correct timing and sequence.                                                   |
   +--------------------------------+--------------------------------------------------------------------------------------------------------------------------+
   | _`Health Status`\              | A set of states that are relevant to the supervised software (e.g. the `Global Supervision Status`_ of an application,   |
   |                                | a Voltage State, an application state, the result of a RAM monitoring algorithm).                                        |
   +--------------------------------+--------------------------------------------------------------------------------------------------------------------------+
   | _`Logical Supervision`\        | Kind of online supervision of software that checks if the software (\ `Supervised Entity`_ or set of Supervised          |
   |                                | Entities) is executed in the sequence defined by the programmer (by the developed code).                                 |
   +--------------------------------+--------------------------------------------------------------------------------------------------------------------------+
   | _`Local Supervision Status`\   | Status that represents the current result of `Alive Supervision`_, `Deadline Supervision`_ and `Logical Supervision`_    |
   |                                | of a single `Supervised Entity`_.                                                                                        |
   +--------------------------------+--------------------------------------------------------------------------------------------------------------------------+
   | _`Platform Health Management`\ | `Health Monitoring`_ for the Adaptive Platform                                                                           |
   +--------------------------------+--------------------------------------------------------------------------------------------------------------------------+
   | _`Process`\                    | A `Process`_ is a loaded instance of an executable to be executed on a machine.                                          |
   +--------------------------------+--------------------------------------------------------------------------------------------------------------------------+
   | _`Supervised Entity`\          | A whole or part of a :ref:`SwComponentType<ARMetaClass_SwComponentType>` which is included in the supervision. A         |
   |                                | `Supervised Entity`_ denotes a collection of `Checkpoint`_ within the corresponding                                      |
   |                                | :ref:`SwComponentType<ARMetaClass_SwComponentType>`. A :ref:`SwComponentType<ARMetaClass_SwComponentType>` can include   |
   |                                | zero, one or more Supervised Entities. A `Supervised Entity`_ may be instantiated multiple times, in which case each     |
   |                                | instance is independently supervised.                                                                                    |
   +--------------------------------+--------------------------------------------------------------------------------------------------------------------------+
   | _`Supervision Mode`\           | State of a machine or `Function Group`_ in which `Supervised Entity`_ Instances are to be monitored with a specific set  |
   |                                | of configuration parameters. Supervision parameters differ from one mode to other as the behavior (timing or sequence)   |
   |                                | of `Supervised Entity`_ changes from one mode to other. Modes are mutually exclusive. A mode can be "Normal",            |
   |                                | "Degradation".                                                                                                           |
   +--------------------------------+--------------------------------------------------------------------------------------------------------------------------+

