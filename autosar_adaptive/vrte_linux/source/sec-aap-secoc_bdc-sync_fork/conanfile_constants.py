"""Module containing constants that are common for all Conan packages related to a single sw package.
   All related packages shall use the same settings and options so that the same variant data can
   be used for resolving the right variant of the package."""

SETTINGS = "os", "arch", "compiler"

OPTIONS = {}

DEFAULT_OPTIONS = {}

PYTHON_REQUIRES = "vrte-conan-base/1.2.0@vrte-ci/tools"
PYTHON_REQUIRES_EXTEND = "vrte-conan-base.VRTEBase"

SW_PACKAGE_NAME = "secoc-lib"

description = (
    "Central recipe file that includes dependencies for all secoc-lib packages"
)
REVISION = "auto"
AUTHOR = "VRTESecurityTeam"
LICENSE = "proprietary"
URL = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Security/_git/sec-aap-secoc"
