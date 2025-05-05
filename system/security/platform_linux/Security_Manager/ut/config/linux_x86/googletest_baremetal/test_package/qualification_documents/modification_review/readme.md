# Modifications of GoogleTest Baremetal

GoogleTest Baremetal is built based on [GoogleTest and GoogleMock](https://github.com/google/googletest) with some modifications for bare-metal platform.

## Reason
* Disable the features that are not available in bare-metal platform e.g report color, report date time, execution time...
* Fix issues that relate to compiler specific e.g. ARMClang, GreenHill, since they are not supported/tested by GoogleTest in GitHub.

## Format
All the modifications will be added with below format

      // Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
      // googletest_baremetal modifications start
      // @reason <Reason for the modifications>
      // @author <Author name>
      <Changing code...>
      // googletest_baremetal modifications end 

## What was the modifications?
To see what was changed, please use following command

      cd googletest_baremetal
      git diff <original release tag/commit> <baremetal release tag/commit> -- gtest > modification_review.diff

Please check [modification_review.diff](modification_review.diff) and [GoogleTest Baremetal repository](https://sourcecode.socialcoding.bosch.com/projects/GTB/repos/googletest_baremetal/compare/diff?targetBranch=refs/tags/release-1.11.0.org&sourceBranch=refs/heads/master) for detail of the modifications.