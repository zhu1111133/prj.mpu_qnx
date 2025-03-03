# Description

This folder contains Azure pipeline templates that are used in Azure pipelines in the VRTE project.

The folder structure follows following conventions:

```
<Git repo root>
├── <topic/pipeline specific folder structure - may span multiple folder levels if required> see example structure below
├── software
|   ├── swe-aap
|   |   ├── swe-aap-exttemplate.yml
|   |   ├── swe-aap-specific-shell-script.sh
|   |   ├── swe-aap-specific-template.yml
|   |   ├── <all files only used by this topic specific template>
|   ├── python
|   |   ├── python-tool-dev-exttemplate.yml
|   |   ├── python-tool-dev-specific-script1.sh
|   |   ├── python-tool-dev-specific-script2.sh
|   |   ├── <all files only used by this topic specific template>
|   ├── java-example
|   |   ├── java-example-specific-script1.sh
|   |   ├── java-example-specific-script2.sh
|   ├── java-example-exttemplate.yml
├── system
|   ├── subsys-aap-prp-class1-exttemplate.yml
|   ├── subsys-aap-prp-class2-exttemplate.yml
├── documentation
|   ├── arch-doc/process-working-instructions-exttemplate.yml
|   ├── infrastructure-top-level-arch-doc-exttemplate.yml
├── infrastructure
|   ├── docker
|   |   ├── create-base-image-exttemplate.yml
|   |   ├── create-build-image-exttemplate.yml
|   ├── artifactory
|   |   ├── artifactory-*-exttemplate.yml
├── common   <contains scripts and templates that are reused in at least two templates>
    ├── cli-scripts
    |   ├── do-something-in-bash.sh
    |   ├── do-something-in-powershell.ps1
    |   ├── do-something-in-batch.bat
    |   ├── do-something-in-python.py
    ├── stages
    |   ├── common-stage1-template.yml
    |   ├── common-stage2an3-template.yml
    |   ├── <tmpl name>-template.yml
    ├── jobs
    |   ├── example-job-template-to-be-extended-from-exttemplate.yml
    ├── steps
    |   ├── publish-workspace-template.yml
    |   ├── set-proxy-vars-template.yml
    |   ├── <tmpl name>-template.yml
    ├── variables
```