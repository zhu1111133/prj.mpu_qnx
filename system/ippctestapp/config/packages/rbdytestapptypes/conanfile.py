"""
   Copyright (C) 2025 Robert Bosch GmbH.
   The reproduction, distribution and utilization of this file as well
   as the communication of its contents to others without express
   authorization is prohibited. Offenders will be held liable for the
   payment of damages. All rights reserved in the event of the grant of
   a patent, utility model or design.
"""

__copyright__ = """
==============================================================================
 @copyright (c) 2024 by Robert Bosch GmbH. All rights reserved.

 The reproduction, distribution and utilization of this file as
 well as the communication of its contents to others without express
 authorization is prohibited. Offenders will be held liable for the
 payment of damages and can be prosecuted. All rights reserved particularly
 in the event of the grant of a patent, utility model or design.
==============================================================================
"""

from conan import ConanFile


class testapptypesConan(ConanFile):
    """Header-only package WITHOUT CMake"""

    name = "rbdytestapptypes"
    description = "This package contains types for sending and receiving MacsecIpc request/response information"
    package_type = "header-library"

   # python_requires = "fd3_conan_common/0.0.6@fd3/release"
   # python_requires_extend = "fd3_conan_common.FD3ConanBase"
    python_requires = "rabbit_conan/0.3.4@ra/__"
    python_requires_extend = "rabbit_conan.ConanFileBase"

    # Not using CMake, so need to re-define those methods
    #def generate(self):
    #    pass

    #def build(self):
    #    pass

    #def package(self):
    #    self.copy("*.h", src="inc", dst="include")
