# -*- coding: utf-8 -*-
##
#  @file
#  @copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
#


class CMakeDependencyCreator:

    ##
    #
    # @param[in] module_build_dependency_list -- Dependency list of the plugin
    #
    def __init__(self, module_build_dependency_list, module_runtime_dependency_list):
        print("CMakeDependencyCreator")

        # List of dependencies
        self.m_build_dep_list = []
        self.m_runtime_dep_list = []

        # filter input list for dependencies and put into self.m_build_dep_list
        for k, v in module_build_dependency_list.items():
            if v is not None:
                self.m_build_dep_list.append(k)

        # filter input list for dependencies and put into self.m_build_dep_list
        for k, v in module_runtime_dependency_list.items():
            if v is not None:
                self.m_runtime_dep_list.append(k)

        print(
            "The build process of this Plugin depends on "
            + str(len(self.m_build_dep_list))
            + " Modules: "
        )
        for x in range(len(self.m_build_dep_list)):
            print(" ", self.m_build_dep_list[x])
        print(
            "The runtime process of this Plugin depends on "
            + str(len(self.m_runtime_dep_list))
            + " Modules: "
        )
        for x in range(len(self.m_runtime_dep_list)):
            print(" ", self.m_runtime_dep_list[x])

    ## Create a string of all build time depending adapters or plugins separated by a space.
    #
    # \return string with all build time depending adapters or plugins
    def get_buildDependencyString(self):
        list = ""
        listSize = len(self.m_build_dep_list)

        if 0 == listSize:
            list = '"' + '"'
        else:
            for x in range(listSize):
                item = '"' + str(self.m_build_dep_list[x].strip()) + '" '
                list += item

        return list

    ## Create a string of all build time depending adapters or plugins separated by a space.
    #
    # \return string with all build time depending adapters or plugins
    def get_runtimeDependencyString(self):
        list = ""
        listSize = len(self.m_runtime_dep_list)

        if 0 == listSize:
            list = '"' + '"'
        else:
            for x in range(listSize):
                item = '"' + str(self.m_runtime_dep_list[x].strip()) + '" '
                list += item

        return list
