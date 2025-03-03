.. _deploy-reference-label:

******
Deploy
******

The artifacts (versioned Conan packages) of the STM are automatically created during the **"deploy"** stage of xAAP CI pipeline and they are deployed to a dedicated repository of the JFrog Artifactory.

Please see the following table which shows the links to the JFrog repositories where the STM specific Conan packages are stored.

.. list-table:: STM repositories in JFrog Artifactory
   :widths: auto
   :header-rows: 1

   * - 
     - stm-aap-state-manager-project-shared-platform
     - stm-project-shared-platform-if
     - stm-aap-example-apps-shared-platform
   * - Link to JFrog Artifactory
     - `stm-project-daemon <https://platformara.jfrog.io/ui/repos/tree/General/vrte-rbdn-conan-snapshots-local/vrte-ci/stm-project-daemon>`_
     - `stm-project-if <https://platformara.jfrog.io/ui/repos/tree/General/vrte-rbdn-conan-snapshots-local/vrte-ci/stm-project-if>`_
     - `stm-test-prp-apps <https://platformara.jfrog.io/ui/repos/tree/General/vrte-rbdn-conan-snapshots-local/vrte-ci/stm-test-prp-apps>`_

The CI pipeline composes the name of the automatically deployed Conan package depending on the branch name which is used for the commit of the initiated pull request.

Please see this :ref:`table<repository_branches_and_conan_versioning-reference-label>` to understand the terminology by which the CI pipeline composes the name of the deployed Conan packages.

----

Click :ref:`here<documentation-reference-label>` to continue with the next chapter **Documentation**.
