# SAF Team Release Checklist

## Release Checklist

- [ ] Version information of PHM binaries / libraries is up-to-date.

    <!-- Hints:
        - Check content of constant VersionInfo inside the files below and adjust it if necessary.
            The information has to be given by semantic versioning schema.
            - for librb-phm.so: .\source\VersionInfo_LibrbPhm.cpp
            - for librb-phm-recovery-notification.so: .\source\VersionInfo_LibrbPhmRecoveryNotification.cpp
            - for rb-phmd: .\source\bosch\vrte\saf\daemon\VersionInfo_RbPhmd.cpp -->

- [ ] Is Adaptive AUTOSAR release information up-to-date?

    <!-- Hints:
        - Check return value of method PhmDaemonConfig::getApRelease() in file
        <https://dev.azure.com/bosch-denso-common/VRTE-Safety/_git/saf-aap-platform-health-management?version=GBdevelop-vrte&path=/source/bosch/vrte/saf/daemon/PhmDaemonConfig.hpp>
        and adjust it if necessary. -->

- [ ] Is release branch versioning done?

    <!-- Hints:
        - Refer process: <https://docs.platform.ara.bosch-cloudia.com/develop/VRTE-Infrastructure/process-work-instructions/develop-vrte/docs/config_man/branching-merging-baselining.html>
        - Bug/Hotfix of 1.0.0 => 1.0.1
        - Minor Changes of 1.0.0 => 1.1.0
        - Major Changes of 1.0.0 => 2.0.0 -->

- [ ] Are the pipeline/tool packages pinned in yml files (e.g., <https://dev.azure.com/bosch-denso-common/VRTE-Safety/_git/saf-aap-platform-health-management?path=/azure-pipelines-daemon.yml>) and python requirement file (<https://dev.azure.com/bosch-denso-common/VRTE-Safety/_git/saf-aap-platform-health-management?path=/requirements-top-level.txt>)? 

    <!-- Hints:
        - Refer version overview: <https://dev.azure.com/bosch-denso-common/VRTE-Adaptive/_wiki/wikis/VRTE-Adaptive.wiki/9000/VRTE-version-overview#>
        - Update swe-aap, VariantDataPackageVersion in yml files.
        - Refer SYS-TEAM channel in MS-Teams to obtain latest python requirements (e.g., pytatoo, ara-dev)
        - Ensure that the correct Python packages (e.g., ara-dev, pytatoo) and package versions are specified in the file .\requirements-top-level.txt.
        - This file is used by pip install to install the Python packages. -->

- [ ] Is doxygen failure for warning disabled for main?

    <!-- Hints: 
        - fail_on_docu_build_warnings shall be set to true in file azure-pipelines-daemon.yml only for develop/feature/bugfix branch only. 
        - fail_on_docu_build_warnings shall be set to false in lib.yml and recovery-lib.yml for all branches. -->

- [ ] Is delivery workitem/task updated with necessary fields as described here: Process Work Instructions: <https://docs.platform.ara.bosch-cloudia.com/develop/VRTE-Infrastructure/process-work-instructions/develop-vrte/docs/config_man/config_man.html?highlight=workitems#delivery>?

    <!-- Hints:
        - Delivery workitem is used for major release. Delivery task is used for minor/bugfix releases.
        - Update description about main changes, links for PHM work items and so on. 
        - Reports - AUTOSAR Coverage, Test Coverage, SCA warnings -->

- [ ] Is documentation updated as per process work instructions (Product documentation, Delivery notes and Known limitations) and also the phm specific README.md?

    <!-- Hints :
        - Update the target environment of the release mentioned in the user documentation e.g.
        - ​"Released based on: C++14, QNX 7.1, Yocto Linux, x86_64 architecture, aarch64 architecture, LLVM C++ lib"
        - based on the actual test environment -->

- [ ] Is resource measurement performed?

    <!-- Hints:
        - Run stress tests from binary test (for QNX and Linux)
        - Short-term: Run those tests in local PC and update the results in internal wiki page
        - Execute for every XAAP release -->

<!-- - [ ] Is OSS scan performed (for future only, as mentioned in process work instructions) -->

<!-- - [ ] Is license file provided for PHM package as part of the release (for future only, as mentioned in process work instructions) -->

- [ ] Are the package tests performed for the current release?

    <!-- Hints:
        - Please refer documentation at <https://dev.azure.com/bosch-denso-common/VRTE-Safety/_git/saf-aap-platform-health-management?path=/tests/VRTE_PT/phm-recovery-lib/test_spec.rst> -->

