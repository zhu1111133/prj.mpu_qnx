"""Module for file modifications

This module offers a FileModifier class which can be used to modify file contents and rename folders. 
Especially for the standalone version of pipc, this is required prior to package publishing .
"""

import glob
import shutil
import os
import re
from pathlib import Path


class FileModifier:
    """File modifier class"""

    def __init__(self, cxx_src_path, cxx_test_path):
        self.cxx_src_path = cxx_src_path
        self.cxx_test_path = cxx_test_path

        self.src_files = glob.glob(cxx_src_path + "/**/*.[ch]pp", recursive=True)
        self.src_files.extend(glob.glob(cxx_test_path + "/**/*.[ch]pp", recursive=True))
        self.cmake_files = glob.glob(
            cxx_src_path + "/**/CMakeLists.txt", recursive=True
        )
        # Add top-level CMakeLists.txt
        self.cmake_files.append("./CMakeLists.txt")
        # Add package configuration file
        self.cmake_files.append(glob.glob("./cmake/*Config.cmake.in").pop())

    def __replace_string(self, string: str, old_str: str, new_str: str):
        if not new_str in string:
            return string.replace(old_str, new_str)
        return string

    def __rename_file(self, old_file_path: Path, new_file_path: Path):
        if new_file_path.exists():
            print(
                f"Existing file at {new_file_path} is overwritten with {old_file_path}"
            )
        shutil.move(old_file_path, new_file_path)

    def __rename_folder(self, old_path: Path, new_path: Path):
        if new_path.exists():
            # Check if empty or only empty folders are contained, if yes - remove it
            new_path_subpaths = glob.glob(str(new_path) + "/**", recursive=True)
            for path in new_path_subpaths:
                if not os.path.isdir(path):
                    raise RuntimeError("Target location is not empty")
            shutil.rmtree(new_path)
        shutil.move(old_path, new_path)

    def mod_src_files_pipc_sa(self):
        """Modify source files as needed for pipc-sa"""
        for file in self.src_files:
            with open(file, mode="r", encoding="UTF-8") as file_handler:
                data = file_handler.read()

            data = re.sub(r"PIPC_(\w+)", r"PIPC_SA_\1", data)
            data = self.__replace_string(data, "namespace pipc", "namespace pipc_sa")
            data = re.sub(r"#include (.+)pipc(.+)", r"#include \1pipc_sa\2", data )
            data = self.__replace_string(data, "pipc::", "pipc_sa::")

            with open(file, "w", encoding="UTF-8") as file_handler:
                file_handler.write(data)

    def mod_cmake_files_pipc_sa(self):
        """Modify CMakeLists.txt files as needed for pipc-sa"""
        for file in self.cmake_files:
            with open(file, mode="r", encoding="UTF-8") as file_handler:
                data = file_handler.read()

            data = self.__replace_string(data, "pipc", "pipc_sa")

            with open(file, mode="w", encoding="UTF-8") as file_handler:
                file_handler.write(data)

    def move_files_pipc_sa(self):
        """Adjust file paths as needed for pipc_sa"""
        pipc_folders = glob.glob(self.cxx_src_path + "/**/pipc/", recursive=True)
        pipc_folders.extend(glob.glob(self.cxx_test_path + "/**/pipc/", recursive=True))

        for path in pipc_folders:
            self.__rename_folder(Path(path), Path(path.replace("/pipc/", "/pipc_sa/")))

        # Rename cMake package configuration file
        self.__rename_file(
            Path(glob.glob("./cmake/*Config.cmake.in").pop()),
            Path("./cmake/pipc_saConfig.cmake.in"),
        )


# Main function, if file is used as script
if __name__ == "__main__":
    mod = FileModifier("src", "tests")
    mod.mod_src_files_pipc_sa()
    mod.mod_cmake_files_pipc_sa()
    mod.move_files_pipc_sa()
