# Module containing constants that are common for all Conan packages related to a single sw package.
# All related packages shall use the same settings and options so that the same variant data can
# be used for resolving the right variant of the package.

from conans import ConanFile

class ConanFileStm(ConanFile):
    license = "proprietary"
    url = "https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-StateManagement/_git/stm-aap-state-manager"

    # Have to mention the file here otherwise the conanfile_generic_requirements cannot be imported properly
    # in case the package is downloaded from a remote to the local cache
    exports = "conanfile_generic_requirements.py"

    # Settings must relate to ~/.conan/settings.yml and be a subset, are parameterized by the profile
    settings = "os", "arch", "compiler"
    # generators maintained in base class

    # Add vrte base logic
    python_requires = "vrte-conan-base/1.2.0@vrte-ci/tools"
    python_requires_extend = "vrte-conan-base.VRTEBase"

    options = {}
    default_options = {}
# end of class ConanFileStm

# Define global variables for dependencies
core_types              = "core-types/1.4.6@vrte-ci-prj4/testing"
exm_executionclient_lib = "exm-executionclient-lib/5.0.11-rc.1@vrte-ci-prj4/testing"

# Build requires
vrte_docs_conf          = "vrte-docs-conf/[^1]@vrte-ci/tools"
docs_as_code_theme      = "docs_as_code_theme/[^1]@vrte-ci/tools"
googletest_vrte         = "googletest-vrte/1.12.3@vrte-ci-prj4/testing"
