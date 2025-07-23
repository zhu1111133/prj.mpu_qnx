<!-- 
# ********************************************************************************************************************
# *                                                                                                                  *
# * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.                                                *
# * The reproduction, distribution and utilization of this document as well as the communication of its contents to  *
# * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.   *
# * All rights reserved in the event of the grant of a patent, utility model or design.                              *
# *                                                                                                                  *
# ******************************************************************************************************************** 
-->

# VRTE SWE AAP build pipeline

Contains the Azure pipeline template for running a SWE build pipeline in the context of a VRTE Adaptive Autosar component cluster Git repository.  The SWE pipeline is building all specified variants of the package in one pipeline run.

[[_TOC_]]

## Pipeline workflow

Find on below screenshot the top level workflow of the pipeline. Every listed job will be described in more detail in the sub chapters.
The BUILD_JOB, TEST_JOB, DOC_JOB, DEPLOY_JOB exist only to fulfil the condition of having an independent job in each stage. However, it could later be used for any other functionality.

![Pipeline Jobs](img/swePipelineStructureStages.jpg)


The jobs are categorised into respective stages based on the functionality, 
for e.g. *VRTE_AAP_SCA*, *VRTE_AAP_COMPONENT_TEST*, *VRTE_AAP_UNIT_TEST*, *VRTE_AAP_BINARY_TEST* are jobs used for testing purpose, and hence contained in the *TEST_STAGE*

The order of job execution can be seen on the below diagram:

<u>Diagram Legend</u>

::: mermaid
graph TB
ctr{Ctrl Flow}
job(Az Pipeline Job)
:::

<u>Workflow</u>

::: mermaid
graph TB
START{START} --> prepare(Prepare)
prepare --> build_var1(Build Var1)
prepare --> build_var2(Build Var2)
prepare --> build_varX(Build Var ...)
build_var1 --> wait1{Wait}
build_var2 --> wait1
build_varX --> wait1
wait1 --> test_var1(Test Var1)
wait1 --> test_var2(Test Var2)
wait1 --> test_varX(Test Var ...)
test_var1 --> wait2{Wait}
test_var2 --> wait2
test_varX --> wait2
wait2 --> doc_var1(Doc Var1)
wait2 --> doc_var2(Doc Var2)
wait2 --> doc_varX(Doc Var ...)
doc_var1 --> wait3{Wait}
doc_var2 --> wait3
doc_varX --> wait3
wait3 --> deploy_var1(Deploy Var1)
wait3 --> deploy_var2(Deploy Var2)
wait3 --> deploy_varX(Deploy Var ...)
deploy_var1 --> END{END}
deploy_var2 --> END
deploy_varX --> END
:::

### Prepare

During the prepare phase the following activities are performed:

- Validate parameters and compute final pipeline configuration settings based on given input

- Validate the following SWE pipeline tool dependency 
  - azure pipeline template reference is pinned to a tag
  - VariantDataPackageVersion provided by FC matches the expected regex pattern

Also the FCs must define the SWE template with "templates" as repository name in resources section.

```yaml
# ========================================================================
#                          Template resource
# ========================================================================
resources:
  repositories:
  - repository: templates # id for reuse in below script code
    type: git
    name: VRTE-Infrastructure/azure-pipeline-templates
    ref: refs/tags/<SWE_TEMPLATE_TAG>
```

This is required as the azure pipeline templates reference is derived as follows:

```yaml
  - name: fc_swe_ref
    value: $[ resources.repositories['templates'].ref ]
```

- Fetch variant configuration data and compute which variants for the current package have to be built, scanned, tested, etc.
This data is then handed over to every subsequent job so that for every variant the related job can be executed.  This is realized using the [Azure pipelines matrix strategy feature](https://docs.microsoft.com/en-us/azure/devops/pipelines/get-started-multiplatform?view=azure-devops). See on below screenshot an example for four variants to be handled at the same time.

![Pipeline with resolved variants](img/swePipelineStructureStagesSuccess.png)

- In case the repository contains a folder with custom variant configurations  (see chapter _Define additional custom package variant_ to get more details) they are also considered by the pipeline during execution. In below screenshot you can see such a custom variant configuration "MyLinuxSystemVariant__Domain1".

![Pipeline with custom variant](img/swePipelineNewCustomVariant.png)

#### Prepare failure

In case the prepare job is failing no subsequent job will be executed and the pipeline will fail immediately.

### Build

In the build job following main activities are executed for every defined variant:

#### Download dependencies from Conan repositories

In this phase following is done:

- Conan configuration is downloaded from the specific Git repo\(s\) and setup
- Login to Conan repositories is performed
- All dependencies are downloaded from the specified Conan repositories and installed on the Azure build agent that is running the Azure pipeline build job. The dependencies are cached so that subsequent build job do not download the same dependency repeatedly.

#### Only allow certain dependencies based on the branch

In order not to allow to use unstable conan package versions as dependency when running a pipeline on certain branches, release version git tags or PRs towards a certain target branch, the dependencies of the currently built SWE package will be analyzed.

Use case:
On a release branch some dependencies are used from an unstable version. This leads to quality problems and therefor must be avoided as soon as possible.

The following verification is performed:

  -  Validation if python_requires = "vrte-conan-base/1.2.0@vrte-ci/tools" will be added in the SWE pipeline. The python_requires variable must be equal to "vrte-conan-base/1.2.0@vrte-ci/tools". If not the pipeline will fail.

  -  This table provides a mapping of channel and version range dependencies which are allowed on each branch.

No. | Branch/PR            | Allowed dependencies                                       | allowed version ranges | expected behavior
----|----------------------|------------------------------------------------------------|------------------------|-------------------------------------------------
  1 | main                 | stable, hotfix, tools(*1)                                  | fixed or [^M.m.b]      |  fail if (dependency or version) range mismatch
  2 | hotfix               | stable, hotfix, tools(*1)                                  | fixed or [^M.m.b]      |  fail if (dependency or version) range mismatch
  3 | support              | stable, hotfix, tools(*1), support                         | fixed                  |  fail if (dependency or version) range mismatch
  4 | release              | stable, hotfix, tools(*1), prerelease                      | fixed or [^M.m.b]      |  warn if (dependency or version) range mismatch
  5 | develop-vrte         | stable, hotfix, tools(*1), prerelease, develop, tools (*2) | all ranges allowed     |  warn if dependency mismatch
  6 | bugfix               | anything                                                   | all ranges allowed     |  always succeed, no warning
  7 | feature              | anything                                                   | all ranges allowed     |  always succeed, no warning
  8 | unmatched            | anything                                                   | all ranges allowed     |  always succeed, no warning
  9 | PR release->main     | stable, hotfix, tools(*1)                                  | fixed or [^M.m.b]      |  warn if (dependency or version) range mismatch
 10 | PR hotfix->main      | stable, hotfix, tools(*1)                                  | fixed or [^M.m.b]      |  warn if (dependency or version) range mismatch
 11 | PR develop->release  | stable, hotfix, tools(*1), prerelease                      | fixed or [^M.m.b]      |  warn if (dependency or version) range mismatch
 12 | PR *->develop        | stable, hotfix, tools(*1), prerelease, develop, tools (*2) | all ranges allowed     |  warn if dependency mismatch
 13 | PR *->*              | anything                                                   | all ranges allowed     |  always succeed, no warning


    (*1) tools with restriction to "stable" semantic versions (M.m.b), not with -snapshot or anything else.

    (*2) tools channel allowed, with no restriction to any semantic version

Developers can overrule the checks above by setting override_conan_dependency_requirements flag to true in azure-pipelines.yml file.

**conan-upload templates**

For the conan-upload templates (common/steps/conan-upload-template.yml, swe-aap/conan-package-exttemplate.yml) the check is only executed when the parameter validate_conan_dependency is set to true (default false) and if the upload is done by GitFlow calculated in this template (using default semver_upload: true, which means that PackageVersion and Channel are not passed as parameters).

Ref: [Documentation](https://dev.azure.com/bosch-denso-common/VRTE-Adaptive/_wiki/wikis/VRTE-Adaptive.wiki/9413/-Azure-Only-allow-certain-dependencies-based-on-the-branch#)

#### Run Build (Cmake)

In this phase following is done:

- QNX licence configuration is set up (only executed for variant based on QNX)
- Wait until QNX licence can be consumed. If 30 minutes are passed without free licence the pipeline will abort.
- Plain cmake build is invoked to create the binaries
  - If codecoverage is enabled the binaries are instrumented for code coverage measurements.
- Collect the doc files from dependencies and put them into the "Binaries" location.
- Binaries (doc files, tests and product software) are collected and uploaded as pipeline artifact so that these can be consumed by subsequent jobs, e.g. deploy job

#### Run static code analysis

Runs the defined tool for static code analysis and creates report files that are uploaded as pipeline artefacts.

_**Attention:**_ Static code analysis is at the moment only working for QNX and X86_64 architecture based variants.

#### Post Build Hook

This hook is placed at the end of build stage. This hook can be used to execute any custom steps provided by FCs.
Can be used for any post processing after build like publishing an artifact that
is required to be used in subsequent Test jobs.

### Run Unit tests

_**Attention:**_ Unit test execution is at the moment only working for QNX and X86_64 architecture based variants.

In this phase following is done:

- Downloads the published binary pipeline artefacts created in the build job
- Sets up unit test environment
- Runs unit tests and collects results in XUnit  format
- Uploads the results directly to the pipeline so that it is directly visible in the pipeline run details

![Test results in Azure pipeline run](img/apPplTestResults.png)

- Publishes the raw test result/report files as pipeline artefact

The above mentioned steps is the generic implementation for executing Unit tests.
Alternatively it is also possible to execute custom steps for Unit tests by using
the 'customUnitTestSteps' hook. When customUnitTestSteps are provided then the
default generic unit test execution will not happen.

### Run Component tests

Currently there is no central implemetation for executing Component tests.
In order to support some FCs who already have their own custom way of executing
Component tests, a hook called 'customComponentTestSteps' is provided.

### Run Binary tests

Currently there is no central implemetation for executing Binary tests.
In order to support some FCs who already have their own custom way of executing
Binary tests, a hook called 'customBinaryTestSteps' is provided.

### Generate documentation

In this phase following is done for every package variant:

- Download the test results and the build results (with the doc files from the dependencies)
- Run following tools to generate the doc files for this package variant:
  - Doxygen - to extract doc from the src files and save it for next sphinx call
  - Sphinx - to generate the sphinx based (static website) documentation
  - Sphinx needs - to generate the needs file for traceability

### Deploy package(s) to artefact repositories

In this phase following is done for every package variant:

- Download the published pipeline artefacts from the build and doc job
- Set up Conan configuration on this agent and log in to Conan repositories
- Create software Conan package out of build job artefacts
- Create documentation Conan package out of doc job artefacts
- Upload the created Conan packages to specified Conan "snapshots" repository
- If this is a release branch also upload the package to the "releases" repository

## Pipeline workflow - Sucess/Failed state

### Pipeline overall state

A pipeline is green = successfull if all specified variants could be successfully processed within the corresponding Azure pipeline jobs. That means all jobs of the pipeline must be green for the overall pipeline state to become green.

![Green pipeline](img/swePipelineNewResolvedVariants.png)

### Prepare job failed

In case the prepare job is failing no subsequent job will be executed and the pipeline will fail immediately.

::: mermaid
graph TB
START{START} --> prepare(Prepare)
prepare --> build(Build <skipped>)
build --> test(Test <skipped>)
test --> doc(Doc <skipped>)
doc --> deploy(Deploy <skipped>)
deploy --> END{END}

style prepare fill:red
style END fill:red
:::

### Variant specific success/failed state

If e.g. a build job for a specific variant has failed then automatically all subsequent test, doc, deploy jobs will fail as well. But the jobs of the other variants will not be affected.

That means that all variants that reach the deploy job will also create and upload Conan packages although the overall pipeline state might still be red.

See below diagram for an example, here variant 3 was successfull whereas variant 1 and 2 were failing.

Hint: If you cannot see coloured nodes switch to the default bright Azure Devops theme in your browser.

::: mermaid
graph TB
START{START} --> prepare(Prepare)
prepare --> build_var1(Build Var1)
prepare --> build_var2(Build Var2)
prepare --> build_var3(Build Var3)
build_var1 --> wait1{Wait}
build_var2 --> wait1
build_var3 --> wait1
wait1 --> test_var1(Test Var1)
wait1 --> test_var2(Test Var2)
wait1 --> test_var3(Test Var3)
test_var1 --> wait2{Wait}
test_var2 --> wait2
test_var3 --> wait2
wait2 --> doc_var1(Doc Var1)
wait2 --> doc_var2(Doc Var2)
wait2 --> doc_var3(Doc Var3)
doc_var1 --> wait3{Wait}
doc_var2 --> wait3
doc_var3 --> wait3
wait3 --> deploy_var1(Deploy Var1)
wait3 --> deploy_var2(Deploy Var2)
wait3 --> deploy_var3(Deploy Var3)
deploy_var1 --> END{END}
deploy_var2 --> END
deploy_var3 --> END

style prepare fill:green
style build_var1 fill:red
style build_var2 fill:green
style build_var3 fill:green
style test_var1 fill:red
style test_var2 fill:red
style test_var3 fill:green
style doc_var1 fill:red
style doc_var2 fill:red
style doc_var3 fill:green
style deploy_var1 fill:red
style deploy_var2 fill:red
style deploy_var3 fill:green
style END fill:red
:::


## How to debug / trace pipeline errors after execution

This chapter gives hints on how to find issues with pipelines. Here are some official docs from Microsoft about getting more out of the log files:

- [Enable verbose logs](https://docs.microsoft.com/en-us/azure/devops/pipelines/troubleshooting/review-logs?view=azure-devops#configure-verbose-logs)
- [Download all logs](https://docs.microsoft.com/en-us/azure/devops/pipelines/troubleshooting/review-logs?view=azure-devops#view-and-download-logs)

Below are some features described that were introducted by VRTE system team to help additionally with finding a root cause for a pipeline issue.

### View analysis (general Azure Pipelines feature)

In case a pipeline has failed because of one or multiple erronous jobs then the errors are listed. Now move the mouse to the right until the "View Analysis" icon is visible.

![Make View Analysis Icon Visible](img/viewAnalysis_1.png)

After you click on the icon following popup dialog will show up.

![Make View Analysis Icon Visible](img/viewAnalysis_2.png)

Now click on "CmdLine task" (or the other task that produced the error). In the final dialog you will see more details about what was actually executed that resulted in an error.

![Make View Analysis Icon Visible](img/viewAnalysis_3.png)

### Show workspace information

Throughout the pipeline execution there are steps visible with following title:  _Show workspace information_

In every such step workspace files are listed on the console to give an impression how the workspace looks like at this point of execution in the pipeline.

This step is only executed if the preceeding steps did not fail, that means this step can only help to understand how the workspace looked like before some subsequent steps failed.

![Show workspace information step](img/showWorkspaceInfo.png)

### Publish workspace information on failure

In case a pipeline is repeatedly having issues and it is not clear what the root cause is then it can be helpful if the workspace or certain information about  it could be saved for post-pipeline run analysis.

For such situations if the build or test job is failing due to an error then automatically a directory listing of the whole workspace is created and stored in a text file that is published as pipeline artifact called :

- WorkspaceAfterBuild_\<variant name\>
- WorkspaceAfterTest_\<variant name\>

![Azure Pipeline Variable](img/publishWorkspacePplArtefacts.png)

__HINT__: It is also possible to configure the pipeline to not only publish the directory listing but the workspace itself.

### How to configure what to publish in case of failures?

When triggering the pipeline in the web UI then create a variable with name _PublishWorkspace_

First click on _Variables_

![Azure Pipeline Variable](img/pplVariables.png)

Then type in the value of the variable, e.g. PublishOnFailure

![Azure Pipeline Variable](img/publishWorkspaceVar_1.png)

and save it so that it look like this:

![Azure Pipeline Variable](img/publishWorkspaceVar_2.png)

Following values are possible:

- PublishAlways ... will always publish the workspace including a directory listing.
- PublishListingAlways ... will always publish a directory listing.
- PublishOnFailure ... will only publish the workspace when the current job failed.
- PublishListingOnFailure ... will only publish a directory listing when the current job failed (default setting if not specified otherwise).
- PublishNever ... will never publish the workspace.

### How to run until specific stages?

When triggering a pipeline we might only want it to run until a specific stage,
for e.g. we would want the pipeline to only run until the BUILD_STAGE.

In that case we could easily do it from the webUI.

While running a new instance of a pipeline, we get the following menu 
![Pipeline Run Menu](img/pipelineRunMenu.png)

After selecting *Stages to run* we get the option to select the stages we would like to run.
![Selecting Stages in Pipeline Run Menu](img/pipelineRunMenuSelectStages.png)

After unticking the stages we do not want to run, the pipeline eventually runs until the specified stage.
![Pipeline Run Until Build](img/pipelineRunUntilBuild.png)

## Custom Conan and variant management repositories

### Customized YAML variant configuration

```yaml
extends:
  template: software/swe-aap/swe-aap-exttemplate.yml@templates # Template reference
  parameters:
    # If not given/commented out the Git repo name is taken as package name
    PackageName: <PACKAGE_NAME>
    MatrixFile: "pipeline_matrix_swe.json"
    VariantDataPackageName: "system_variant_profiles"
    VariantDataPackageVersion: "[^=2.2.0]"
    VariantDataPackageChannel: "stable"
    VariantDataPackageUser: "vrte-ci"
```

More infos: https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_wiki/wikis/VRTE-Infrastructure.wiki/5442/Conan-Variant-Configuration

# TODO: TBD

### Define additional custom package variant(s)

# TODO: TBD
### Configure custom Conan package repositories

# TODO: TBD
### Configure custom variant configuration set Git repository

# TODO: TBD
## Pipeline Template Dependencies

Described here are all non-configurable dependencies / constraints that must be met for the pipeline template to work properly.

### Secret files
# TODO: TBD

## Pipeline template configuration

Below you can find all configurable settings of the pipeline that are affecting its behaviour.

### Parameters

#### conan_install_custom_param
Optional cmd line parameter that is put at the end of the cmd line call: "conan install ..... <conan_install_custom_param>"
Default value is an empty string since all required information is by default in the project centrally defined Conan profiles.
This parameter allows e.g. to use a different cmake toolchain package variant than the default by specifying (overriding) a Conan package option for the cmake toolchain file package: 
`-o:h cmake-toolchain:compiler-flags=safety`

# TODO: TBD
### Pipeline Variables
# TODO: TBD
### Pipeline Variable Groups
# TODO: TBD
## Pipeline Output/Result

Below you can find a description of the resulting artefacts that are created when running the pipeline.

### Pipeline artifacts

### Pipeline variables

### Misc (Azure pipeline unrelated) output
