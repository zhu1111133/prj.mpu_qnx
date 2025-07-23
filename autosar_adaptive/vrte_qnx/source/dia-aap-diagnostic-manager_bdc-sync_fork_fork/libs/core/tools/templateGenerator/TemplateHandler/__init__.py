# -*- coding: utf-8 -*-
##
#  @file
#  @copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
#

from .CMakeDependencyCreator import CMakeDependencyCreator

import os
import fileinput
import string
import sys
import datetime


##
#
#  This Generator will creates:
#    - CMakeLists.txt
#    - module base HEADER and CPP file (inclusive dynamic loading wrapper)
#
class DiagModuleFileGenerator:
    ##
    #  @param[in] self                           -- The object pointer
    #  @param[in] name                           -- Name of the module
    #  @param[in] path                           -- Directory where module is stored
    #  @param[in] root_namespace                 -- Root Namespace, is used within CPP and HEADER file
    #  @param[in] module_prefix                  -- Prefix used for plugin/adapter e.q. core or custom
    #  @param[in] module_type                    -- Module Type, is used to identify if the module is a plugin or adapter
    #  @param[in] module_build_dependency_list   -- Dependency list of the module
    #  @param[in] module_runtime_dependency_list -- Dependency list of the module
    #
    def __init__(
        self,
        name,
        module_path,
        root_namespace,
        module_prefix,
        module_type,
        module_build_dependency_list,
        module_runtime_dependency_list,
    ):
        self.m_version = 0.02
        ## Module Name
        self.m_name = name
        ## Path to the Module
        self.m_module_path = module_path
        ## Module Type
        self.m_module_type = module_type

        self.m_current_time_obj = datetime.datetime.now()

        print("File Generator")
        print("")
        print("Module Name:             " + self.m_name)
        print("Module Type:             " + self.m_module_type)
        print("Module Path:             " + self.m_module_path)

        ## Main Namespace used for this Plugin
        self.m_namespace_main = root_namespace
        print("Module Main Namespace:   " + self.m_namespace_main)
        ## Name of the module class (e.g. coreplugin are the delivered plugins created by the diag core team)
        self.m_module_name_prefix = module_prefix
        print("Module Prefix:           " + self.m_module_name_prefix)
        ## The Module Starting Point Class
        self.m_module_class_name = (
            string.capwords(self.m_module_name_prefix.lower())
            + string.capwords(self.m_module_type.lower())
            + string.capwords(self.m_name.lower())
        )
        print("Module Class Name:       " + self.m_module_class_name)

        self.m_module_runtime_dependency_list = module_runtime_dependency_list
        self.m_module_build_dependency_list = module_build_dependency_list

        ## Generate everything
        self.__write_cmake_file(
            self.m_module_build_dependency_list, self.m_module_runtime_dependency_list
        )
        self.__write_cpp_header_file()

    ## Write the root CMakeFile (CMakeLists.txt) with replacing the string $$DIAG_CMAKE_***$$ into directory specified
    #  by m_pluginPath
    #
    #  @param[in] self The object pointer.
    #  @param[in] moduleDependencyList -- Dependency list of the plugin
    def __write_cmake_file(
        self, module_build_dependency_list, module_runtime_dependency_list
    ):

        f = open(os.path.join(self.m_module_path, "CMakeLists.txt"), "w")
        depCreator = CMakeDependencyCreator(
            module_build_dependency_list, module_runtime_dependency_list
        )

        buildDepString = depCreator.get_buildDependencyString()
        runtimeDepString = depCreator.get_runtimeDependencyString()

        gen_type = ""

        if self.m_module_type == "Plugin":
            gen_type = "PLUGIN"
        elif self.m_module_type == "Adapter":
            gen_type = "ADAPTER"
        else:
            print("WARNING ... Unkown Type!")
            print("We will exit now (unfinished!)")
            sys.exit(1)

        f.write(
            "# Created with Module Generator Version: " + str(self.m_version) + "\n\n"
        )
        # Loop over the Template file and replace placeholder with our values
        for line in fileinput.input(["TemplateFiles/CMakeLists.txt.in"], inplace=False):
            new_line = line.replace(
                "$$DIAG_FILE_YEAR$$", str(self.m_current_time_obj.year)
            )
            new_line = new_line.replace("$$DIAG_CMAKE_VERSION$$", "3.1")
            new_line = new_line.replace(
                "$$DIAG_CMAKE_PROJECT_NAME$$",
                self.m_namespace_main.lower()
                + "_"
                + self.m_module_name_prefix.lower()
                + self.m_module_type.lower()
                + "_"
                + self.m_name.lower(),
            )

            new_line = new_line.replace("$$DIAG_CMAKE_PROJECT_VERSION$$", "0.0.1")
            new_line = new_line.replace(
                "$$DIAG_CMAKE_SOURCE$$", "dia_" + self.m_module_class_name
            )
            new_line = new_line.replace(
                "$$DIAG_CMAKE_SOURCE_CPP$$",
                "   dia_" + self.m_module_class_name + ".cpp" + "\n",
            )
            new_line = new_line.replace(
                "$$DIAG_CMAKE_SOURCE_HEADER$$",
                "   dia_" + self.m_module_class_name + ".h" + "\n",
            )

            # new approach
            new_line = new_line.replace(
                "$$DIAG_CMAKE_GEN_MAPNAME$$",
                str(gen_type.upper() + "_" + self.m_name.upper()),
            )
            new_line = new_line.replace("$$DIAG_CMAKE_GEN_TYPE$$", gen_type.upper())
            new_line = new_line.replace(
                "$$DIAG_CMAKE_GEN_NAMESPACE$$", self.m_name.lower()
            )
            new_line = new_line.replace(
                "$$DIAG_CMAKE_GEN_ENTRY_CLASS_FILE_NAME$$",
                str("dia_" + self.m_module_class_name),
            )
            new_line = new_line.replace(
                "$$DIAG_CMAKE_GEN_ENTRY_OBJECT_CLASS_NAME$$", self.m_module_class_name
            )
            new_line = new_line.replace(
                "$$DIAG_CMAKE_GEN_RUNTIME_DEPENDENCIES$$", runtimeDepString
            )
            new_line = new_line.replace(
                "$$DIAG_CMAKE_GEN_INCLUDE_DEPENDENCIES$$", buildDepString
            )

            f.write(new_line)
        # finished ... close file
        f.close()

    ## Write the CPP and HEADER file with replacing the string $$DIAG_***$$ into directory specified by m_pluginPath
    #
    #
    def __write_cpp_header_file(self):
        cpp_file_name = "dia_" + self.m_module_class_name + ".cpp"
        h_file_name = "dia_" + self.m_module_class_name + ".h"

        base_class = ""
        h_includes = ""

        if self.m_module_type == "Plugin":
            base_class = "Plugin"
            h_includes = "#include <dia_Plugin.h>"
        elif self.m_module_type == "Adapter":
            base_class = "Adapter"
            h_includes = "#include <dia_Adapter.h>"
        else:
            print("WARNING ... Unkown Type!")
            print("We will exit now (unfinished!)")
            sys.exit(1)

        #
        # CPP
        #
        cpp_file_handler = open(os.path.join(self.m_module_path, cpp_file_name), "w")

        # Write CPP file
        for line in fileinput.input(
            ["TemplateFiles/dia_ModuleBase.cpp.in"], inplace=False
        ):
            # $$DIAG_CPP_NAME$$
            new_line = line.replace("$$DIAG_HEADER_NAME$$", h_file_name)
            new_line = new_line.replace("$$DIAG_CPP_NAME$$", cpp_file_name)
            new_line = new_line.replace(
                "$$DIAG_MAIN_NAMESPACE$$", self.m_namespace_main
            )
            new_line = new_line.replace("$$DIAG_SUB_NAMESPACE$$", self.m_name.lower())

            new_line = new_line.replace("$$DIAG_GENERATOR$$", "DiagTemplateGenerator")
            new_line = new_line.replace(
                "$$DIAG_MODULE_CLASS_NAME$$", self.m_module_class_name
            )
            new_line = new_line.replace("$$DIAG_MODULE_BASE_CLASS$$", base_class)
            new_line = new_line.replace(
                "$$DIAG_FILE_YEAR$$", str(self.m_current_time_obj.year)
            )

            cpp_file_handler.write(new_line)
        cpp_file_handler.close()

        #
        # HEADER
        #
        h_file_handler = open(os.path.join(self.m_module_path, h_file_name), "w")

        # Write header file
        for line in fileinput.input(
            ["TemplateFiles/dia_ModuleBase.h.in"], inplace=False
        ):
            new_line = line.replace("$$DIAG_HEADER_NAME$$", h_file_name)
            new_line = new_line.replace("$$DIAG_GENERATOR$$", "DiagTemplateGenerator")
            new_line = new_line.replace(
                "$$DIAG_FILE_YEAR$$", str(self.m_current_time_obj.year)
            )
            new_line = new_line.replace(
                "$$DIAG_HEADER_GUARD$$",
                self.m_namespace_main.upper()
                + "_"
                + self.m_module_name_prefix.upper()
                + self.m_module_type.upper()
                + "_"
                + self.m_name.upper()
                + "_H_INCLUDED",
            )

            new_line = new_line.replace(
                "$$DIAG_MAIN_NAMESPACE$$", self.m_namespace_main
            )
            new_line = new_line.replace("$$DIAG_SUB_NAMESPACE$$", self.m_name.lower())
            new_line = new_line.replace("$$DIAG_MODULE_BASE_CLASS$$", base_class)
            new_line = new_line.replace(
                "$$DIAG_MODULE_CLASS_NAME$$", self.m_module_class_name
            )

            new_line = new_line.replace("$$DIAG_HEADER_INCLUDES$$", h_includes)

            h_file_handler.write(new_line)
        h_file_handler.close()
