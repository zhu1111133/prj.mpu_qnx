#!/usr/bin/env python3
# -*- coding: utf-8 -*-
__copyright__ = "Copyright 2026 by Robert Bosch GmbH. All rights reserved."
from conans import ConanFile
from conan.tools.files import update_conandata
from conan.tools.scm import Git
from os.path import join


class PreShutdownEventsConan(ConanFile):
    name = "preShutdownEvents"
    url = "https://github.boschdevcloud.com/ford-dat3/prj.ford_dat3_csw"
    description = ""
    author = "Robert Bosch GmbH"
    version = "1.0.0"
     # Add necessary settings/options
    exports_sources = "*preshutdown_events.h"
    no_copy_source = True
    #settings = "os", "compiler", "build_type", "arch"

    def export(self):
        git = Git(self, join(self.recipe_folder))
        scm_url = git.get_remote_url()
        scm_commit = git.get_commit()
        update_conandata(self,{"sources":{"url": scm_url,"commit": scm_commit}})

    def package(self):
        self.copy("preshutdown_events.h", src ="", dst="inc")


    def package_info(self):
        self.cpp_info.components[""].includedirs = ["inc"]
