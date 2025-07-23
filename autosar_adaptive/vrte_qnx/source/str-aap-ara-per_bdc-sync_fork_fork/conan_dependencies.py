import json

from dataclasses import dataclass, field
from typing import List


@dataclass
class ConanDependency:
    name: str
    version: str = field(default="*", compare=False)
    user: str = field(default="vrte-ci", compare=False)
    channel: str = field(default="stable", compare=False)
    cmake_name: str = field(default="__post_init__", compare=False)
    is_runtime: bool = field(default=True, compare=False)
    is_direct: bool = field(default=True, compare=False)
    is_test_runtime: bool = field(default=False, compare=False)

    def __post_init__(self):
        if self.cmake_name == "__post_init__":
            self.cmake_name = self.name

    def reference(self) -> str:
        """Returns a complete conan reference of the format `name/version@user/channel`"""
        return f"{self.name}/{self.version}@{self.user}/{self.channel}"


ARA_PER_CONAN_DEPENDENCIES: List[ConanDependency] = [

    # direct dependencies
    ConanDependency("core-types", version="[4.1.6]", channel="stable" ,user="vrte-ci-prj10"),
    ConanDependency("flatcfg-lib", version="[5.3.1]", channel="stable" , user="vrte-ci-prj10"),
    ConanDependency("log-framework-if", version="[5.2.14]", channel="stable" , user="vrte-ci-prj10"),
    ConanDependency("vrte_crc_lib", version="[3.3.4]", channel="stable" , user="vrte-ci-prj10"),

    # test dependencies
    ConanDependency("ctc", version="[1.0.4]", channel="stable" , cmake_name="coverage", is_runtime=False, is_test_runtime=True, user="vrte-ci-prj10"),
    ConanDependency("googletest-vrte", version="[1.12.8]", channel="stable" , cmake_name="GTest", is_runtime=False, is_test_runtime=True, user="vrte-ci-prj10"),

    # host tool dependencies
    ConanDependency("vrte_fs_processor_cli", version="[10.18.5]", is_runtime=False),

    # transitive runtime dependencies
    ConanDependency("exm-executionclient-lib", is_direct=False, user="vrte-ci-prj10", channel="stable" , version="[8.2.2]"),
    ConanDependency("flatbuffers-lib", is_direct=False, user="vrte-ci-prj10", channel="stable" , version="[4.5.5]"),
    ConanDependency("log-framework-core", is_direct=False, user="vrte-ci-prj10", channel="stable" , version="[5.2.14]"),
    ConanDependency("safe-json-parser-lib", is_direct=False, user="vrte-ci-prj10", channel="stable" , version="[2.4.4]"),

]


if __name__ == "__main__":

    # just in case someone wants this info in a non-python format, print as json
    deps = []
    for dep in ARA_PER_CONAN_DEPENDENCIES:
        deps.append({
            "reference": dep.reference(),
            "cmake_name": dep.cmake_name,
            "is_direct": dep.is_direct,
            "is_runtime": dep.is_runtime,
        })
    print(json.dumps(deps, indent=2))
