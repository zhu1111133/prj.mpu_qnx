Azure Devops Pipelines
======================

Please take a look at our `Pipeline Architecture <../docs/sofa_docs/ci_architecture.rst>`__

Folders
-------

Production
~~~~~~~~~~

Contains the entry-point level descriptions for checks used in production, e.g. Pull-Request Quality Gates or Integration Checks on develop.

Ops
~~~

Contains entry-point level descriptions for all non-production pipelines, e.g.pipelines for Housekeeping of Agents or to create new Checker - Baselines

lib
~~~~

Contains stage- and job- level templates (C++ analogy: Header files) used by the Ops and Production entry-point files.

This folder is further divided into *sofa* and *custom*, where *sofa* represents a collection of standard jobs and stages.
Although .pipeline folder is under full control of the repository owners, please avoid changes in *sofa*. This folder is maintained by the SOFA-Team. Updates will be rolled out
on a regular basis.

*custom*, on the other hand, contains project specific extensions/pre-steps for the SOFA-maintained jobs (e.g. Conan installation).
*custom* is meant to be the place where you can put your own job/stage descriptions.

vars
~~~~~

Contains common variable definitions.
