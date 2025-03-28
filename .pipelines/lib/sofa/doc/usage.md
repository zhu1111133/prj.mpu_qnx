# SoFa Pipeline template usage

## General

The SOFA team provides templates for the common use cases of the MPC4 project. These templates can be used to conveniently automate the tasks needed for individual sw variants of all SBBs. The pipeline templates are stored in `.pipelines/lib/sofa/doc/usage.md`.
We strongly advice against adapting the SOFA templates manually, as this will cause conflicts when we roll out new updates.
Usually there will be 2 scenarios where you still might want to do adaptions manually:

1. There is a bug in one of our templates and you need an urgent fix: If that is the case, please immediately contact the SOFA team so that we can fix the issue together.
2. You want to extend or change the implementation of one of our templates: Usually, custom implementations should be placed in the .pipelines/lib/custom folder. Still, feel free to consult us if you think that this change would be beneficial for other SBB repos as well.

## Template Usage

The current good practice is to use the template with iterating over a list of variant configurations configured in the `parameters` section. The individual variant configurations are then passed as parameter to the template
Templates can be used with the [template keyword](https://learn.microsoft.com/en-us/azure/devops/pipelines/process/templates?view=azure-devops&pivots=templates-includes).

Find below the recommended templates to use in the `stages` section for automating the pipelines for SW variants. The details of the variant configuration in the parameters please [check the chapter on variant configuration](#variant-configuration)

    ```yaml
    parameters:
        SINGLE_UC_VARIANTS:
            - [...]  # List of variant configurations
        DUAL_UC_VARIANTS:
            - [...]  # List of variant configurations

    stages:
    # Recommended template usage for single uC Variants
    - ${{ each variant in parameters.SINGLE_UC_VARIANTS }}:
        - template: ../lib/sofa/stages/build_and_test/build_and_test_single_uc_variant.yml
          parameters:
            VARIANT: ${{ variant }}
        - template: ../lib/sofa/stages/sca/sca_single_uc_variant.yml
          parameters:
            VARIANT: ${{ variant }}
        - template: ../lib/sofa/stages/conan_build/conan_single_uc_variant.yml
          parameters:
            VARIANT: ${{ variant }}

    # Recommended template usage for dual uC Variants
    - ${{ each variant in parameters.DUAL_UC_VARIANTS }}:
        - template: ../lib/sofa/stages/build_and_test/build_and_test_dual_uc_variant.yml
          parameters:
            DUAL_UC_VARIANT: ${{ variant }}
        - template: ../lib/sofa/stages/sca/sca_dual_uc_variant.yml
          parameters:
            DUAL_UC_VARIANT: ${{ variant }}
        - template: ../lib/sofa/stages/conan_build/conan_dual_uc_variant.yml
          parameters:
            DUAL_UC_VARIANT: ${{ variant }}
    ```

You can also extend the list of stages that are executed for the variants by adding your own 'custom' templates in the for loop.

### Special use-cases

#### Branch pipelines

When building important branches (e.g develop) you should also consider to enable the automated package promotion. An example configuration might look like this:

    ```yaml
    stages:
      - [...] # all other changes for ensuring the needed quality of the branch
      - template: ../lib/sofa/stages/build_and_test/conan_packages_promotion.yml
        parameters:
          VARIANTS:
            - ${{ parameters.EXAMPLE_DUAL_UC_VARIANTS }}
            - ${{ parameters.EXAMPLE_SINGLE_UC_VARIANTS }}
    ```

#### Nightly pipeline

One use case which must only be executed once nightly is the splunk upload. For this a separated logic exists which is using the artifact paths and configuration of the normal variant configuration.

To use the splunk template include the splunk stage in your nightly.yml.

__Important:__
Ensure not to include the splunk stage in your other pipeline configurations. then you also do not need to configure in the variants list to disable the splunk stage. Simply do not include it in the first place.

    ```yaml
    parameters:
        SINGLE_UC_SYSTEM_VARIANTS:
            - [...]  # List of variant configurations
              splunk_upload:
                # should only be enabled in nightly pipeline
                splunk_oem: <string> # defined_by_sw_int
                controller: <string> # defined_by_sw_int
        DUAL_UC_SYSTEM_VARIANTS:
            - [...]  # List of variant configurations
              arm:
                splunk_upload:
                  # should only be enabled in nightly pipeline
                  splunk_oem: <string> # defined_by_sw_int
                  controller: <string> # defined_by_sw_int
              dsp:
                splunk_upload:
                  # should only be enabled in nightly pipeline
                  splunk_oem: <string> # defined_by_sw_int
                  controller: <string> # defined_by_sw_int

    stages:
    - ${{ each variant in parameters.SINGLE_UC_SYSTEM_VARIANTS }}:
      - [...] # stages for running the quality tools (see above)
    - ${{ each variant in parameters.DUAL_UC_SYSTEM_VARIANTS }}:
      - [...] # stages for running the quality tools (see above)

    - ${{ each variant in parameters.SINGLE_UC_SYSTEM_VARIANTS }}:
      # must only be included in nightly pipeline!!!
      - template: ../lib/sofa/stages/metrics/prepare_and_trigger_splunk_upload_single_uc_variant.yml
        parameters:
            VARIANT: ${{ variant }}
    - ${{ each variant in parameters.DUAL_UC_SYSTEM_VARIANTS }}:
      # must only be included in nightly pipeline!!!
      - template: ../lib/sofa/stages/metrics/prepare_and_trigger_splunk_upload_dual_uc_variant.yml
        parameters:
            DUAL_UC_VARIANT: ${{ variant }}
    ```

## Variant configuration

If an 'enabled' parameter is not set, it will default to "true". This means in order to activate a stage, you can simply remove the "enabled: false" section. The Exception is CSMASH where "true" has to be explicitly set

Data-types and defaults are described as follows:

    <datatype> (default_value) or [choice_1|choice_2] (default_value)

Parameters that have a documented default can be omitted in cases where the default matches already. If not configured the default value will be used automatically. It is recommended to only ste values for parameters with defaults if they differ ant the configuration is really needed. This ensures that you will face the minimal need for manual changes when updating the template.

### Default configuration

This documents the default configuration for variants that are applicable for delivery. With this configuration examples only the required configurations are done. With this by default all available checks are active

    ```yaml
    parameters:
        SINGLE_UC_VARIANTS:
            - name: EXAMPLE_VARIANT
              conan_build:
                enabled: true
              conan2_build:
                enabled: true

        DUAL_UC_VARIANTS:
            - name: EXAMPLE_VARIANT
              arm:
                  name: EXAMPLE_VARIANT_ARM
                  conan_build:
                    enabled: true
                  conan2_build:
                    enabled: true
              dsp:
                  name: EXAMPLE_VARIANT_DSP
                  conan_build:
                    enabled: true
                  conan2_build:
                    enabled: true

              flashimage:
                sample_layouts: defined_by_sw_int
    ```

### Advanced configuration

For use-cases where more specific configurations are needed the pipeline templates offer the possibility to change the default behavior. This can be archived by overwriting the default values to match the current setup.

Find below the full list of parameters available. In case of doubts feel free to reach out to the SoFa-CX team to get support for your advanced usecase.

    ```yaml
    parameters:
        SINGLE_UC_VARIANTS:
          - name: EXAMPLE_VARIANT_1
            build_directory: <string> (".")
            conanfile_path:  <string> (".")
            build_preset:    <string> (<variant.name>)
            conan_profile:   <string> (<variant.name>)
            config_preset:   <string> (<variant.name>)
            conan_build:
                enabled: <bool> (false)
                conanfile_path: <string> (".")
            conan2_build:
                enabled: <bool> (false)
                conanfile_path: <string> (".")
            helix_c:
                enabled: <bool> (true)
            helix_cpp:
                enabled: <bool> (true)
            coverity:
                enabled: <bool> (true)
            compiler_warnings:
                enabled: <bool> (true)
            unittests:
                enabled: <bool> (true)
            sw_int_tests:
                hard_gate:
                    enabled: <bool> (true)
                soft_gate:
                    enabled: <bool> (true)
            doxygen:
                enabled: <bool> (true)
            splunk_upload:
                enabled: <bool> (true) # should only be enabled in nightly pipeline
                splunk_oem: <string> # defined_by_sw_int
                controller: <string> # defined_by_sw_int
                splunk_variant: <string> (<variant.name>) # defined_by_sw_int

        DUAL_UC_VARIANTS:
        - name: EXAMPLE_VARIANT_1
          arm:
              name: EXAMPLE_VARIANT_1_ARM
              build_directory: <string> (".")
              conanfile_path:  <string> (".")
              build_preset:    <string> (<variant.arm.name>)
              conan_profile:   <string> (<variant.arm.name>)
              config_preset:   <string> (<variant.arm.name>)
              conan_build:
                  enabled: <bool> (false)
                  conanfile_path: <string> (".")
              conan2_build:
                  enabled: <bool> (false)
                  conanfile_path: <string> (".")
              helix_c:
                  enabled: <bool> (true)
              helix_cpp:
                  enabled: <bool> (true)
              coverity:
                  enabled: <bool> (true)
              compiler_warnings:
                  enabled: <bool> (true)
              unittests:
                  enabled: <bool> (true)
              sw_int_tests:
                  hard_gate:
                      enabled: <bool> (true)
                  soft_gate:
                      enabled: <bool> (true)
              doxygen:
                  enabled: <bool> (true)
              splunk_upload:
                  enabled: <bool> (true) # should only be enabled in nightly pipeline
                  splunk_oem: <string> # defined_by_sw_int
                  controller: <string> # defined_by_sw_int
                  splunk_variant: <string> (<variant.dsp.name>) # defined_by_sw_int

          dsp:
              name: EXAMPLE_VARIANT_1_DSP
              build_directory: <string> (".")
              conanfile_path:  <string> (".")
              build_preset:    <string> (<variant.dsp.name>)
              conan_profile:   <string> (<variant.dsp.name>)
              config_preset:   <string> (<variant.dsp.name>)
              conan_build:
                  enabled: <bool> (false)
                  conanfile_path: <string> (".")
              conan2_build:
                  enabled: <bool> (false)
                  conanfile_path: <string> (".")
              helix_c:
                  enabled: <bool> (true)
              helix_cpp:
                  enabled: <bool> (true)
              coverity:
                  enabled: <bool> (true)
              compiler_warnings:
                  enabled: <bool> (true)
              unittests:
                  enabled: <bool> (true)
              sw_int_tests:
                  hard_gate:
                      enabled: <bool> (true)
                  soft_gate:
                      enabled: <bool> (true)
              doxygen:
                  enabled: <bool> (true)
              splunk_upload:
                  enabled: <bool> (true) # should only be enabled in nightly pipeline
                  splunk_oem: <string> # defined_by_sw_int
                  controller: <string> # defined_by_sw_int
                  splunk_variant: <string> (variant.dsp.name) # defined_by_sw_int
              resviz:
                  enabled: <bool> (true)
          flashimage:
            enabled: <bool> (true)
            sample_layouts: defined_by_sw_int
    ```

#### Nightly variants

For the nightly pipelines we want to enable the metric upload to splunk. When using the pre-defined stages in your [nightly.yml](#nightly-pipeline) this requires you to specify additional information for the metric upload. Check below example for configuring the nightly splunk upload.

    ```yaml
    parameters:
        SINGLE_UC_VARIANTS:
            - name: EXAMPLE_VARIANT
              # [ other variant configurations ]
              splunk_upload:
                  enabled: true # should only be enabled in nightly pipeline
                  splunk_oem: <string> # defined_by_sw_int
                  splunk_variant: <string> (<variant.name>) # defined_by_sw_int
                  controller: <string> # defined_by_sw_int

        DUAL_UC_VARIANTS:
            - name: EXAMPLE_VARIANT
              arm:
                  name: EXAMPLE_VARIANT_ARM
                  # [ other variant configurations ]
                  splunk_upload:
                      enabled: true # should only be enabled in nightly pipeline
                      splunk_oem: <string> # defined_by_sw_int
                      splunk_variant: <string> (<variant.arm.name>) # defined_by_sw_int
                      controller: <string> # defined_by_sw_int
              dsp:
                  name: EXAMPLE_VARIANT_DSP
                  # [ other variant configurations ]
                  splunk_upload:
                      enabled: true # should only be enabled in nightly pipeline
                      splunk_oem: <string> # defined_by_sw_int
                      splunk_variant: <string> (<variant.dsp.name>) # defined_by_sw_int
                      controller: <string> # defined_by_sw_int
    ```
