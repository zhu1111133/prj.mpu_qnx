# QAC Create

Click [here](readme.md) to go back to the manual.

- [QAC Create](#qac-create)
  - [Creating Helix QAC Project](#creating-helix-qac-project)

<a name="creating-helix-qac-project"></a>

## Creating Helix QAC Project

QAC Project creation performed by `qac create` command and controlled by configuration provided via command line parameters, environment variables, and JSON formatted configuration file.

QAC Project creation in SCA Tools is a combination of [`qac setup`](qac_setup.md) and [`qac sync`](qac_sync.md) commands. All the configuration parameters used in these commands can be used in `qac create` step.

The `qac create` step was split into `qac setup` and `qac sync` steps to have a capability of using already created Helix QAC Project (one that has `prqaproject.xml` created) to allow synchronization without recreation of project.
