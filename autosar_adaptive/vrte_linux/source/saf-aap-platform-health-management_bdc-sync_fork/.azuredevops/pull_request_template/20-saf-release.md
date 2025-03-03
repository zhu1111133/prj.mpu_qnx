# SAF Team Release Checklist

## Release Checklist

- [ ] Version information of PHM binaries / libraries is up-to-date.

    <!-- Hints:
        - Check content of constant VersionInfo inside the files below and adjust it if necessary.
            The information has to be given by semantic versioning schema.
            - for librb-phm.so: .\source\VersionInfo_LibrbPhm.cpp
            - for librb-phm-recovery-notification.so: .\source\VersionInfo_LibrbPhmRecoveryNotification.cpp
            - for rb-phmd: .\source\bosch\vrte\saf\daemon\VersionInfo_RbPhmd.cpp -->

- [ ] Is Adaptive AUTOSAR release information up-to-date.

    <!-- Hints:
        - Check return value of methode PhmDaemonConfig::getApRelease() in file
        <https://dev.azure.com/bosch-denso-common/VRTE-Safety/_git/saf-aap-platform-health-management?version=GBdevelop-vrte&path=/source/bosch/vrte/saf/daemon/PhmDaemonConfig.hpp>
        and adjust it if necessary. -->

- [ ] Is release branch versioning done

    <!-- Hints:
        - Bug/Hotfix of 1.0.0 => 1.0.1
        - Minor Changes of 1.0.0 => 1.1.0
        - Major Changes of 1.0.0 => 2.0.0 -->

- [ ] Are the dependent packages pinned in conan file <https://dev.azure.com/bosch-denso-common/VRTE-Safety/_git/saf-aap-platform-health-management?path=/conanfile_phm_constants.py>

    <!-- Hints:
        - Pytatoo used in yml files
        - Ensure that the correct Python packages and package versions are specified in the file .\requirements-top-level.txt.
        - This file is used by pip install to install the Python packages. -->

- [ ] Is delivery workitem updated with necessary fields as described here:
Process Work Instructions: <https://docs.platform.ara.bosch-cloudia.com/develop/VRTE-Infrastructure/process-work-instructions/develop-vrte/docs/misc/work-item/work_items.html#delivery>

    <!-- Hints:
        - Description about main changes, links for Artifactory, links for PHM work items,
        - Reports - AUTOSAR Coverage, Test Coverage, SCA warnings -->

- [ ] Is documentation updated as per process work instructions? (Product documentation, Delivery notes and Known limitations) and also the phm specific README.md

    <!-- Hints :
        - Update the target environment of the release mentioned in the user documentation e.g.
        - ​"Released based on: C++11, QNX 7.1, aarch64 and x86_64 architecture, LLVM C++ lib"
        - based on the actual test environment -->

- [ ] Is resource measurement performed

    <!-- Hints:
        - Update line 5 of .\tests\resourcemeas\measure_cpuload.sh
            pidin_args='-p rb-phmd -f aNcdmuvJz'
        - From workspace: .\tests\resourcemeas\measure_cpuload_qemu.cmd
        - Generated log will be available under folder .\measure.
        - Attach this to user story for release activities.
        - Update the test results of PHM tests in folder .\data -->

<!-- - [ ] Is OSS scan performed (for future only, as mentioned in process work instructions) -->

- [ ] Is VRTE safety manual and respective files provided to customers

    <!-- Hints:
        - Check and obtain/generate latest files
        - Safety Manual repository: https://dev.azure.com/bosch-denso-common/VRTE-SystemArchitecture/_git/safety_manual.
            Refer to README.md how to build the Safety Manual. -->

<!-- - [ ] Is license file provided for PHM package as part of the release (for future only, as mentioned in process work instructions) -->

- [ ] Are the package tests performed for the current release.

    <!-- Hints:
        - Please refer documentation at https://docs.platform.ara.bosch-cloudia.com/develop/VRTE-Safety/phm-daemon/develop-vrte/tests/VRTE_PT/phm-recovery-lib/test_spec.html -->

## SW Resource Consumption

SAF Team specific checklist for resource consumption targets.

- [ ] Absolute runtime of a daemon process is less than 1% after initialization (with default configuration).

<!-- Hints:
    - Refer <https://docs.platform.ara.bosch-cloudia.com/develop-vrte/VRTE-SystemArchitecture/vrte-sw-subsystem-joint-platform/docs/sw-subsystem-arc/10_quality/performance/02_cpu_idle.html> -->

- [ ] Each binary size is < 5 MB.
- [ ] For each binary the static size in memory (code, data, stack) < 5 MB.

Note: Dynamic aspects for memory consumption (e.g. heap, shared memories) is out of scope.
Checks will be done centrally since resource consumption is heavily dependent on configuration.
