#!/bin/sh
from tools.pipc_standalone.file_modifier import FileModifier

fm = FileModifier("src", "tests")
fm.mod_src_files_pipc_sa()
fm.mod_cmake_files_pipc_sa()
fm.move_files_pipc_sa()