import argparse
import dataclasses
import json
import os
import pathlib
import re
import subprocess
import sys

from typing import List, Optional

sys.path.append(str(pathlib.Path(__file__).parent.parent))
from conan_dependencies import ARA_PER_CONAN_DEPENDENCIES


@dataclasses.dataclass
class ConanPackage:
    name: str
    version: str
    user: str
    channel: str
    id: str

    def path(self) -> pathlib.Path:
        """Absolute path to package location in conan cache (may not exist)"""
        p = pathlib.Path(os.environ.get("HOME")) / ".conan" / "data"
        return p / self.name / self.version / self.user / self.channel / "package" / self.id


def translate_version_to_glob(version: str) -> str:
    """Convert a version with ^ or ~ to a globbed version"""

    if version.startswith("[") and version.endswith("]"):
        if match := re.search(r"\[\^(\d+)(\..*)?]", version):
            version = f"{match.group(1)}.*"
        elif match := re.search(r"\[~(\d+)\.(\d+)(\..*)?]", version):
            version = f"{match.group(1)}.{match.group(2)}.*"
        elif not any(s in version for s in ["<", ">", "=", "!"]):
            version = version[1:-1]
        else:
            version = "*"
    return version


def get_cached_conan_packages(name: str, *, version: str = "*", user: str = "vrte-ci", channel: str = "stable",
                              query: Optional[str] = None) -> List[ConanPackage]:
    """Get a list of all cached conan packages that match input parameters"""

    # get absolute version if globbed version is passed
    version = translate_version_to_glob(version)
    reference = f"{name}/{version}@{user}/{channel}"

    if '*' in version:

        # get list of cached packages matching pattern
        cmd = ["conan", "search", f"{name}/{version}@{user}/{channel}", "--raw"]
        out = subprocess.run(cmd, capture_output=True, text=True).stdout
        references = [line.strip() for line in out.split('\n') if line]
        if not references:
            msg = f"There are no packages matching the '{reference}' pattern installed in the local conan cache."
            raise RuntimeError(msg)

        # parse latest version in case version wasn't exact (i.e. was '*')
        reference = references[-1]
        version_pattern = re.compile(r"/(.*)@")
        version = version_pattern.search(reference).group(1)

    # get package id
    cmd = ["conan", "search", reference, "--raw"]
    if query:
        cmd += ["-q", query]
    out = subprocess.run(cmd, capture_output=True, text=True).stdout.strip()
    if not out:
        msg = f"There are no packages matching the query '{query}' for package '{reference}'."
        raise RuntimeError(msg)

    # parse package id
    id_pattern = re.compile(r"Package_ID:\s*([a-f0-9]+)")
    pkg_ids = id_pattern.findall(out)

    # return
    return [ConanPackage(name=name, version=version, user=user, channel=channel, id=pkg_id) for pkg_id in pkg_ids]


def update_user_presets(presets_path: pathlib.Path, new_preset) -> None:
    """Update configure preset in file provided"""
    # get file contents (use r+ as early check to see if file is also writable)
    with open(presets_path, "r+") as f:
        up_json = json.load(f)

    # update presets
    if "configurePresets" not in up_json.keys():
        up_json["configurePresets"] = [new_preset]
    else:
        config_presets = up_json["configurePresets"]
        existing_preset_index = None
        for i, p in enumerate(config_presets):
            if p["name"] == new_preset["name"]:
                existing_preset_index = i
                break
        if existing_preset_index is not None:
            config_presets[existing_preset_index] = new_preset
        else:
            config_presets.insert(0, new_preset)

    # write changes back
    with open(presets_path, "w") as f:
        json.dump(up_json, f, indent=2)


if __name__ == "__main__":

    # get options
    parser = argparse.ArgumentParser(
        description="Outputs a JSON object in the format of a CMake configuration preset that contains all of the "
                    "dependency information normally provided by a Conan-generated CMake toolchain file."
    )
    parser.add_argument("--arch", default="x86_64", help="Architecture to query for target packages")
    parser.add_argument("--os", default="Linux", help="OS to query for target packages")
    parser.add_argument("--preset-name", default=None, help="Name of generated CMake preset")
    parser.add_argument("--update-user-presets", default=False, action='store_true',
                        help="Adds or updates the preset in the CMakeUserPresets.json file in the current directory.")
    args = parser.parse_args()
    if args.preset_name is None:
        args.preset_name = f"conan-deps-{args.arch.lower()}-{args.os.lower()}"

    # check user presets file exists
    user_presets_path = pathlib.Path(".").resolve() / "CMakeUserPresets.json"
    if not user_presets_path.exists():
        msg = f"Option --update-user-presets set but no file found at path: {user_presets_path}"
        raise RuntimeError(msg)

    # go through all library packages and write cache variables
    cache_variables = {}
    env_variables = {}
    lib_paths = []
    for dep in ARA_PER_CONAN_DEPENDENCIES:

        # special case for vrte_fs
        if dep.name == "vrte_fs_processor_cli":
            vrte_fs_home = str(get_cached_conan_packages(dep.name, version=dep.version, query=None)[0].path())
            env_variables["VRTEB_FS_PROCESSOR_CLI_HOME"] = vrte_fs_home
        else:
            # setup query
            # skip flatbuffers-lib because it's header only, as well as host tools
            query = f"arch={args.arch} AND os={args.os}"
            if dep.name == "flatbuffers-lib" or not dep.is_runtime:
                query = None

            # save info
            conan_pkg = get_cached_conan_packages(dep.name, version=dep.version, query=query)[0]
            cache_variables[f"{dep.cmake_name}_ROOT"] = str(conan_pkg.path())
            if dep.is_runtime:
                lib_paths.append(str(conan_pkg.path() / "lib"))

    # linker help
    # need to force linker to use RPATH instead of RUNPATH, so that it applies to dependencies of dependencies
    cache_variables["CMAKE_BUILD_RPATH"] = ";".join(lib_paths)
    use_rpath_not_runpath = "-Wl,--disable-new-dtags"
    cache_variables["CMAKE_EXE_LINKER_FLAGS_INIT"] = use_rpath_not_runpath
    cache_variables["CMAKE_SHARED_LINKER_FLAGS_INIT"] = use_rpath_not_runpath

    # set toolchain file if on qnx (a.k.a. OS is Neutrino)
    # if OS is Linux, we assume that we want to compile natively
    toolchain_file = "$env{CONAN_CMAKE_TOOLCHAIN_FILE}" if args.os.lower() == "neutrino" else None
    # if args.os.lower() == "neutrino":
    #     # do this manually because conan search is bugged (query should work with options but doesn't)
    #     potential_pkg_paths = [pkg.path() for pkg in get_cached_conan_packages(name="cmake-toolchain", query=None)]
    #     pkg_path = None
    #     for p in potential_pkg_paths:
    #         with open(p / "conaninfo.txt", "r") as f:
    #             info = f.read()
    #             if f"arch={args.arch}" in info and f"os={args.os}" in info:
    #                 pkg_path = p
    #                 break
    #     potential_file_paths = [p for p in pkg_path.iterdir() if "toolchain_file" in p.name and not p.suffix]
    #     if not potential_file_paths:
    #         msg = f"No toolchain file found in directory: {pkg_path}"
    #         RuntimeError(msg)
    #     toolchain_file = str(potential_file_paths[0])

    # write preset
    preset = {
        "name": args.preset_name,
        "hidden": True,
        "toolchainFile": toolchain_file,
        "cacheVariables": cache_variables,
        "environment": env_variables
    }
    if preset["toolchainFile"] is None:
        del preset["toolchainFile"]
    if args.update_user_presets:
        update_user_presets(user_presets_path, preset)
    else:
        print(json.dumps(preset, indent=2))
