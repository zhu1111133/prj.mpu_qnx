.. _repositories-reference-label:

************
Repositories
************

The STM is partitioned into these repositories.

.. list-table:: STM repositories and their purpose
   :widths: auto
   :header-rows: 1

   * - Repository
     - Conan package
     - Description
   * - `stm-aap-state-manager-project-shared-platform <https://dev.azure.com/bosch-denso-common/VRTE-StateManagement/_git/stm-aap-state-manager-project-shared-platform>`_
     - stm-project-daemon
     - Project specific implementation of the STM
   * - `stm-project-shared-platform-if <https://dev.azure.com/bosch-denso-common/VRTE-StateManagement/_git/stm-project-shared-platform-if>`_
     - stm-project-if
     - Public interface of the STM
   * - `stm-aap-example-apps-shared-platform <https://dev.azure.com/bosch-denso-common/VRTE-StateManagement/_git/stm-aap-example-apps-shared-platform>`_
     - stm-test-prp-apps
     - Test applications used to mock the behavior of other function clusters

-----------------------------------
CI pipeline and repository branches
-----------------------------------

In terms of the CI pipeline and the Conan based package management the xAAP comes with the following naming conventions for the **branches** of a repository.

.. note::
   As per the xAAP naming conventions no other branch names as shown in following table are allowed.

Whenever a commit is pushed to one of the branches the CI pipeline automatically creates and deploys a Conan package as per this scheme : **<package>/<version>@<user>/<channel>**

.. _repository_branches_and_conan_versioning-reference-label:

.. list-table:: Naming conventions for Conan packages based on repository branches
   :widths: auto
   :header-rows: 1

   * - Branch
     - Version
     - User
     - Channel
     - Deployed
     - Remark
     - Example
   * - develop-vrte
     - M.m.b-develop.<continuous-number>
     - vrte-ci
     - develop
     - yes
     - `-`
     - stm-project-daemon/1.2.0-develop.2@vrte-ci/develop
   * - release/M.m.b
     - M.m.b-rc.<continuous-number>
     - vrte-ci
     - prerelease
     - yes
     - `-`
     - stm-project-daemon/2.0.1@vrte-ci/prerelease
   * - release/ryy-mm
     - ryy-mm
     - vrte-ci
     - baselines
     - yes
     - `-`
     - stm-project-daemon/r22-08@vrte-ci/baselines
   * - main
     - M.m.b
     - vrte-ci
     - stable
     - yes
     - `-`
     - stm-project-daemon/2.0.1@vrte-ci/stable
   * - feature/<name>
     - `-`
     - `-`
     - `-`
     - no
     - development feature branch
     - `-`
   * - feature/F_<name>
     - M.m.b-F-<name>.<continuous-number>
     - vrte-ci
     - feature
     - yes
     - cross cutting feature branch
     - stm-project-daemon/8.1.0-F-StateMachineConcept.1@vrte-ci/feature
   * - hotfix
     - M.m.b-beta.<continuous-number>
     - vrte-ci
     - hotfix
     - yes
     - `-`
     - stm-project-daemon/7.0.1-beta.1@vrte-ci/hotfix

The abbreviation "M.m.b" stands for Major, Minor and Bugfix

-----------------------------------
Commands to setup an STM repository
-----------------------------------

Clone repository to local development environment.

e.g. repository stm-aap-state-manager-project-shared-platform

.. code::

   > git clone https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-StateManagement/_git/stm-aap-state-manager-project-shared-platform

Checkout branch "develop-vrte".

.. code::

   > git checkout origin develop-vrte

----

Click :ref:`here<configuration-reference-label>` to continue with the next chapter **Configuration**.

