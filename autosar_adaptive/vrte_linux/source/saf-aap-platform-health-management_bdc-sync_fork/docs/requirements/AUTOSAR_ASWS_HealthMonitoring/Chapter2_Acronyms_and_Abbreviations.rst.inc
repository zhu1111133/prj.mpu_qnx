**************************
Acronyms and abbreviations
**************************

The glossary below includes acronyms and abbreviations relevant to Health Monitoring that are not included in the
AUTOSAR Glossary [`DOC_TR_2d_Glossary`_].


.. _tab_3a_Acryms__5966480a:

   +-----------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | **Abbreviation / Acronym:**                               | **Description:**                                                                                                        |
   +-----------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | _`Alive Indication`\                                      | An indication of a *Supervised Entity* to signal its aliveness by calling a checkpoint used for *Alive Supervision*.    |
   +-----------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | _`Alive Supervision`\                                     | Kind of supervision that checks if a Supervised Entity executed in a correct frequency.                                 |
   +-----------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | _`Checkpoint`\                                            | A point in the control flow of a Supervised Entity where the activity is reported.                                      |
   +-----------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | _`Deadline Supervision`\                                  | Kind of supervision that checks if the execution time between two Checkpoints is within minimum/maximum time limit.     |
   +-----------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | _`Final Checkpoint`\                                      | The ending Checkpoint of a Graph. There can be zero or more Final Checkpoints for each Graph.                           |
   +-----------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | _`Global Supervision Status`\                             | Status that summarizes the Local Supervision Status of all Supervised Entities of a software subsystem.                 |
   +-----------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | _`Graph`\                                                 | A set of Checkpoints connected through Transitions, where at least one of Checkpoints is an Initial Checkpoint. There   |
   |                                                           | is a path (through Transitions) between any two Checkpoints of the Graph.                                               |
   +-----------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | _`Health Channel`\                                        | Channel providing information about the health status of a (sub)system. This might be the Global Supervision Status of  |
   |                                                           | an application, the result any test routine or the status reported by a (sub)system (e.g. voltage monitoring, OS        |
   |                                                           | kernel, ECU status, ...).                                                                                               |
   +-----------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | _`Health Channel Supervision`\                            | Kind of supervision that checks if the health indicators registered by the supervised software are within the           |
   |                                                           | tolerances/limits.                                                                                                      |
   +-----------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | _`Health Monitoring`\                                     | Supervision of the software behaviour for correct timing and sequence.                                                  |
   +-----------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | _`Health Status`\                                         | A set of states that are relevant to the supervised software (e.g. a Voltage State, an application state, the result of |
   |                                                           | a RAM monitoring algorithm).                                                                                            |
   +-----------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | _`Health Status Supervision`\                             | Check if the health indicators registered by the supervised software are within the tolerances/limits.                  |
   +-----------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | _`Initial Checkpoint`\                                    | The starting Checkpoint of a Graph. There can be one or more Initial Checkpoints for each Graph.                        |
   +-----------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | _`Logical Supervision`\                                   | Kind of online supervision of software that checks if the software (Supervised Entity or set of Supervised Entities) is |
   |                                                           | executed in the sequence defined by the programmer (by the developed code).                                             |
   +-----------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | _`Local Supervision Status`\                              | Status that represents the current result of Alive Supervision, Deadline Supervision and Logical Supervision of a       |
   |                                                           | single Supervised Entity.                                                                                               |
   +-----------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | _`Machine`\                                               | see [`DOC_TR_2d_Glossary`_] AUTOSAR Glossary                                                                            |
   +-----------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | _`Platform Health Management`\                            | `Health Monitoring`_ for the Adaptive Platform                                                                          |
   +-----------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | _`Supervised Entity`\                                     | A whole or part of a software component type which is included in the supervision. A Supervised Entity denotes a        |
   |                                                           | collection of Checkpoints within the corresponding software component type. A software component type can include zero, |
   |                                                           | one or more Supervised Entities. A Supervised Entity may be instantiated multiple times, in which case each instance is |
   |                                                           | independently supervised.                                                                                               |
   +-----------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | _`Supervision Mode`\                                      | An overall state of a microcontroller or virtual machine or state of a Function Group (in case of Adaptive Platform).   |
   |                                                           | Modes are mutually exclusive. A mode can be e.g. Startup, Shutdown, Low power.                                          |
   +-----------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | _`Health Indicator` or _`HI`\                             | Health Indicator provides an evaluation metric of current system performance with regard to safety requirements.        |
   +-----------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | _`SystemHealthMonitor`\                                   | System Health Monitor is responsible for monitoring the health of a (Sub)-system. It provides Health Indicators that    |
   |                                                           | can be used for system wide error handling across several Classic, Adaptive and any third party platforms.              |
   +-----------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | _`LocalHealthMonitor`\                                    | Local Health Monitor gathers health information of the platform on which it is deployed.                                |
   +-----------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | _`HealthIndicatorInterface`\                              | Health Indicator Interface is an interface used for communication of Health Indicators using a standardized service     |
   |                                                           | field.                                                                                                                  |
   +-----------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | _`SE`\                                                    | Supervised Entity.                                                                                                      |
   +-----------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | _`SOTIF`\                                                 | Safety Of The Intended Functionality [`DOC_ISO_2d_21448_2d_1`_].                                                        |
   +-----------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | _`Performance`\                                           | The Performance rates the performance with respect to malfunctioning behavior.                                          |
   +-----------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+
   | _`Reliability`\                                           | Reliability evaluates how much to trust the system due to uncertainties.                                                |
   +-----------------------------------------------------------+-------------------------------------------------------------------------------------------------------------------------+

