[[_TOC_]]

# Changelog

## [2.0.0] - 2022-11-24

### Backwards Incompatible Change(s)

- prepare-doc-job-template.yml & doc-build-template.yml: Renamed job Download_Doc_Prerequisites to Prepare_Doc_Generation to better fit its purpose. ([WI #34758](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/34758))
  - Adoption hint: Check if you are using the old job name anywhere in your yml file (e.g. in param "depends_on_jobs" of doc-build-template.yml) that uses any of the two above templates. If so change the name.
- publish-docs-template.yml: Upload path for semver/gitflow based documentation for "develop" and "develop-vrte" branch
  changed to no more have "develop" or "develop-vrte" at the end but instead "latest". ([WI #35154](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/35154))
  - Adoption hint: Replace the "develop" or "develop-vrte" at the end of the URL by "latest" when opening the docs in
    the browser.

### Added

- Possibility to resolve and log commit ID and tag(s) of resource azure-pipeline-templates repository, by default enabled: `false` ([WI #32107](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/32107))

- doc-build-template.yml ([WI #34758](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/34758))
  - Added new parameters to further steer the behaviour of the job template doc-build-template.yml:
    - shall_use_vrte_process_bundle:
      To disable the usage of the vrte specific sphinx configuration files and extensions
    - sphinx_docker_run_opts:
      Allows to add cli options (e.g. volume mounts) for the docker run call towards the sphinx docker image
    - service_connection_publish_target:
      Allows to specify a custom service connection that is used to upload the static website to the docs as code web server
- prepare-doc-job-template.yml ([WI #34758](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/34758))
  - Added new parameters to further steer the behaviour of the job template prepare-doc-job-template.yml:
    - compute_branch_type: Allows to disable the computation of the branch type based on the checked out Git repo branch
    - compute_sem_ver: Allows to disable the computation of the semantic version based on the checked out Git repo

- publish-docs-template.yml: For "stable" and "support" branches additionally upload the docs to the "latest" folder on
  the web server. ([WI #35154](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/35154)). Examples:
  - Branch: main (with 1.2.0 tag) -> stable/\<AZDO Project Name\>/\<documentation name\>/1.2.0 AND stable/\<AZDO Project Name\>/\<documentation name\>/latest
  - Branch: support/1.x (with 1.5.2 tag) -> support/\<AZDO Project Name\>/\<documentation name\>/1.5.2 AND support/\<AZDO Project Name\>/\<documentation name\>/1.x/latest

### Changed

- prepare-doc-job-template.yml ([WI #34758](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/34758))
  - Empty value for parameter vrte_process_bundle_package is supported and has the effect that the vrte process specific
    Conan package is not downloaded and installed.

- doc-build-template.yml can now be used standalone and without the prepare-doc-job-template.yml as a dependency in case
  the vrte-process-bundle Conan package is not required nor the automatic detection of the sem ver and branch type (and
  instead a sem ver and branch type is explicitly given). ([WI #35154](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/35154))

- doc-build-template.yml: The Azure variable docs_available from dependendent job is no more used to know whether there
  is a conf.py available in the root folder. Instead the check is now directly implemented in the template before running
  the sphinx generation. In case there is no conf.py available the pipeline aborts with an error. The check is automatically
  disabled if there is custom sphinx build command specified.
  ([WI #35154](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/35154))

## [1.2.0] - 2022-11-02

### Changed

- update vrte-process-bundle from 1.0.0 to `vrte-process-bundle/2.0.0@vrte-ci/stable` ([WI #33965](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/33965))


## [1.1.3] - 2022-10-04

### Changed

- Extracted code for `tag-stable-release-template.yml`, added to `common/steps/tag-repo-template.yml` and reused from there ([WI #31970](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/31970/))

## [1.1.2] - 2022-09-15

### Added

n.a.

### Removed

n.a.

### Changed

- Fixed execution of GitVersion tool in some rare cases where Azure clones only with depth=1 by unshallow the git repo. ([PWI #31083](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/31083/))

### Internal

- Change bash script error handling option to detect undefined variable use and display cause of error on pipeline log ([WI 29338#](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/29338#13699875))
- Removed get-conan-install-remote-name-template call from prepare-doc-job-template but will be called the template from setup-conan-template internally ([WI 29338#](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/29338#13699875))

## [1.1.1] - 2022-09-08

### Added

- Add doc_build_pool as parameter for doc-build ([WI #18956](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/18956))

### Removed

n.a.

### Changed

- Fix wrong pipeline ID for work-item exporter and make it configurable ([WI #27227](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/27227/))
- Renamed get-branch-type-from-branch-name.yml to get-branch-type-from-branch-name-template.yml to follow naming convention ([WI #30211](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/30211)).

## [1.1.0] - 2022-08-24

### Added

- Job Template for Prepare-doc-job and build-doc-job ([WI 18956#](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/18956))
  Exemplary usage:
  ```
  jobs:
    - template: /common/jobs/prepare-doc-job-template.yml@templates

    - template: /common/jobs/doc-build-template.yml@templates
      parameters:
        condition: succeeded()
        parallel_docs_build: true
        sphinx_build_commands: "./build_doc.sh"
        publish_artifact_name: "build"
        publish_target_path: "build"
  ```

### Removed

n.a.

### Changed

n.a.

## [1.0.0] - 2022-08-15

### Added

- Job Template for Git Tagging Job ([WI #28592](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_workitems/edit/28592))

### Removed

n.a.

### Changed

n.a.