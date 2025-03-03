<!---

	Copyright (c) 2021 Robert Bosch GmbH and its subsidiaries.
	This program and the accompanying materials are made available under
	the terms of the Bosch Internal Open Source License v4
	which accompanies this distribution, and is available at
	http://bios.intranet.bosch.com/bioslv4.txt

-->

# GoogleTest Baremetal Qualification

## About

This repository contains all necessary files which are needed to qualify [GoogleTest Baremetal](https://sourcecode.socialcoding.bosch.com/projects/GTB/repos/googletest_baremetal/browse) for the usage in projects up to ASIL-D.

The Tool Development Plan for [GoogleTest Baremetal](https://sourcecode.socialcoding.bosch.com/projects/GTB/repos/googletest_baremetal/browse) is documented in [TDP_SW_Test_Tool_GoogleTest](qualification_documents/TDP_SW_Test_Tool_GoogleTest.md).
Please read the chapter "Quality assurance" for more details about the qualification process.

Furthermore each subfolder in this repository has a separate readme.md file with additional information. 

## Contributors / Maintainers

[Pro XC DOIT Software Quality Team](CC-ADPJ-DoitSoftwareQualityTeam@bcn.bosch.com)

## License

GoolgeTest Baremetal Qualification (Documentation & Tests)
Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.

Modifications in [GoogleTest Baremetal](https://sourcecode.socialcoding.bosch.com/projects/GTB/repos/googletest_baremetal/browse):
Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.

>	Copyright 2008, Google Inc.
>	All rights reserved.
>	
>	Redistribution and use in source and binary forms, with or without
>	modification, are permitted provided that the following conditions are
>	met:
>	
>	    * Redistributions of source code must retain the above copyright notice, this list of conditions and the following disclaimer.
>	    * Redistributions in binary form must reproduce the above copyright notice, this list of conditions and the following disclaimer in the documentation and/or other materials provided with the distribution.
>	    * Neither the name of Google Inc. nor the names of its contributors may be used to endorse or promote products derived from this software without specific prior written permission.
>	
>	THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
>	"AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
>	LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
>	A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
>	OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
>	SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
>	LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
>	DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
>	THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
>	(INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
>	OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.

## GoogleTest version

The official [GoogleTest](https://github.com/google/googletest) version from GitHub is forked into our [GoogleTest Baremetal](https://sourcecode.socialcoding.bosch.com/projects/GTB/repos/googletest_baremetal/browse) repository and modified for the usage with bare-metal targets.
The modifications content and its meaning is documented in the [Modifications Review](qualification_documents/modification_review).

The original GoogleTest release note could be found in the [release page](https://github.com/google/googletest/releases).
This qualification is released for following GoogleTest version:

| Identifier | version                                                                                         |
| ---------- | ----------------------------------------------------------------------------------------------- |
| GoogleTest | [v1.11.0](https://github.com/google/googletest/releases/tag/release-1.11.0)                     |
| Hash       | [e2239ee](https://github.com/google/googletest/commit/e2239ee6043f73722e7aa812a459f54a28552929) |

## How to execute the qualification test

Refer to [Qualification manual](qualification_documents/qualification_manual.md) chapter 'Test execution'. 

### Execution on CI machine

The results of the qualification test are stored in the CI build logs: https://rb-jmaas.de.bosch.com/DOIT_SWQ/job/googletest_baremetal/

You can view build and qualification results for specific branch, PR or tag in the pipeline-graph:
https://rb-jmaas.de.bosch.com/DOIT_SWQ/job/googletest_baremetal/job/develop/lastBuild/pipeline-graph/

Graph contains building conan package for each target platform and qualification results for platforms, where qualification is implemented (i.e. except CL6X and GHS for cortex m7).

In case your project has different configuration / new compiler and you need to qualify for your project configuration. Please refer to the [Qualification manual](qualification_documents/qualification_manual.md) chapter 'Qualification Steps'. Make sure you follow all the steps and checklist to get your configuration / new compiler qualified.

### Execution qualification locally

Run corresponding `.bat` file for target platform. Note, that `MSVC14.0.bat` MUST be executed in separated environment (i.e. fresh `cmd.exe`, for example).

## Git Flow

This repository uses standart [GitFlow](https://nvie.com/posts/a-successful-git-branching-model/) with few small additions:
- Feature branch name shall be named like `feature/{Jira-ID}_{feature-short-name}` where `{Jira-ID}` is name ID of corresponding ticket in Jira and `{feature-short-name}` is descriptive short feature name(not nessesery to be 1-1 as in Jira). Example: `bugfix/PJDOIT-8452_fix_wrong_conan_cache_folder`.
- Commit message MUST contain Jira ID. [Example](https://sourcecode.socialcoding.bosch.com/projects/GTB/repos/googletest_baremetal/commits/338665e615a350ec799899b0dbe520b15eff6acf).
- If it makes sense, all commits in feature branch shall be squashed into single commit before merge into develop.

## Conan usage

This repository holds [conanfile.txt](conanfile.txt) that defines which version of Conan package it uses for qualification.

It is used with command

```
conan install . --profile "%CONAN_PROFILE%" --install-folder "%BUILD_DIR%"
```

where `%CONAN_PROFILE%` - name of target platform conan profile (see https://sourcecode.socialcoding.bosch.com/projects/UTAC/repos/conan_config/browse/profiles) and `%BUILD_DIR%` - path to the build directory. It creates `.cmake` file in build directory which is used by `CMakeLists.txt`.

## Conan test

conan supports test package option for automatically run tests after package building. By default test package is located in `test_package` directory. It is also a conan package, which has main package as an dependency. We consider qualification as tests for GTB conan package. But now we build it not through `conan test` mechanism, so `test_package` is just a directory, which doesn't contain `conanfile.py`. In the future it will be transformed to complain conan test structure and will be launched after package building.
