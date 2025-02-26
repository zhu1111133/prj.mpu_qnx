# Introduction
TODO: Give a short introduction of your project. Let this section explain the objectives or the motivation behind this project.

# Getting Started
TODO: Guide users through getting your code up and running on their own system. In this section you can talk about:
1.	Installation process
2.	Software dependencies
3.	Latest releases
4.	API references

# Build and Test
TODO: Describe and show how to build your code and run the tests.

Local build examples:

1.  Install the system variant profiles:

        conan install -u system_variant_profiles/[^2.2]@vrte-ci/stable

2.  Install conan dependencies:

        conan install -u conanfile-flatcfg-configuration.py -pr:b default -pr:h _sys_variants/prp_class1_linux_qemu_x86_VRTEonLinux -g=virtualenv

3.  Build conan package:

        conan build conanfile-flatcfg-configuration.py


# release workflow for this repository

## Howto create a new "stable" release

If branch "develop-vrte" shall be released, then follow the following steps:

1. create a release branch:

    "release/\<semver\>" on the commit which shall be going into the release

    e.g. create "release/2.2.5" on top of "develop-vrte".

    Note 1: the correct semver shall be determined by checking the changes on develop-vrte since the last release.

    Note 2: the release branch name will be used to determine the new package version. New builds on develop-vrte will get semver where the minor gets incremented by one based on the latest release branch version.

    Hint: use "helper/check_repo_version.sh" to run the semver tooling that determines the semantic version out of the git history. Run that on any branch you like to see the version which will be determined on the pipeline. (build information which cannot be determined locally will be incorrect on local usage).

2. Pin your dependencies (version pinning, if somewhere version ranges are being used)

3. push that branch.

    Now the pipeline will create a "release candidate" package(s) in "prerelease" channel.

    e.g. ecucfg-configuration/2.2.5@vrte/prerelease

4. Do your tests with this package. (Meanwhile, normal development can be continued on develop-vrte).

5. If issues occur, fix them on the release branch (bugfixes only, no feature development!)

    If you push the fixes, new release candidates will be created:
    e.g. ecucfg-configuration/2.2.5-rc.2@vrte/prerelease
    e.g. ecucfg-configuration/2.2.5-rc.3@vrte/prerelease


6. If everything is working fine, release:

    Create a PR towards "main" branch. When merging, delete source branch (=release branch).

    New stable package is being created:
    e.g. ecucfg-configuration/2.2.5@vrte/stable


# Contribute
TODO: Explain how other users and developers can contribute to make your code better.

If you want to learn more about creating good readme files then refer the following [guidelines](https://docs.microsoft.com/en-us/azure/devops/repos/git/create-a-readme?view=azure-devops). You can also seek inspiration from the below readme files:
- [ASP.NET Core](https://github.com/aspnet/Home)
- [Visual Studio Code](https://github.com/Microsoft/vscode)
- [Chakra Core](https://github.com/Microsoft/ChakraCore)