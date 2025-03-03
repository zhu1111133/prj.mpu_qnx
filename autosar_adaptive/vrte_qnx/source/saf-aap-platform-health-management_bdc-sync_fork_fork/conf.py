# Configuration file for the Sphinx documentation builder.
#
# This file only contains a selection of the most common options. For a full
# list see the documentation:
# https://www.sphinx-doc.org/en/master/usage/configuration.html

# -- Path setup --------------------------------------------------------------
# If extensions (or modules to document with autodoc) are in another directory,
# add these directories to sys.path here. If the directory is relative to the
# documentation root, use os.path.abspath to make it absolute, like shown here.
import sys
import os
import shutil
import subprocess
from pathlib import Path
from sphinxcontrib.needs.api import add_dynamic_function

sys.path.insert(0, os.path.abspath('/conf'))
print("Sys Path: ", sys.path)
import vrteconf as vrteconf

# Add Binary tests
sys.path.insert(0, os.path.abspath('tests/VRTE_BT/pytest/'))
sys.path.insert(0, os.path.abspath('tests/VRTE_BT/pytest/Alive/'))
sys.path.insert(0, os.path.abspath('tests/VRTE_BT/pytest/BinaryIntegration/'))
sys.path.insert(0, os.path.abspath('tests/VRTE_BT/pytest/Daemon/'))
sys.path.insert(0, os.path.abspath('tests/VRTE_BT/pytest/Deadline/'))
sys.path.insert(0, os.path.abspath('tests/VRTE_BT/pytest/ExmSupervision/'))
sys.path.insert(0, os.path.abspath('tests/VRTE_BT/pytest/Framework/'))
sys.path.insert(0, os.path.abspath('tests/VRTE_BT/pytest/Global/'))
sys.path.insert(0, os.path.abspath('tests/VRTE_BT/pytest/Local/'))
sys.path.insert(0, os.path.abspath('tests/VRTE_BT/pytest/Logical/'))
sys.path.insert(0, os.path.abspath('tests/VRTE_BT/pytest/ModeDependency/'))
sys.path.insert(0, os.path.abspath('tests/VRTE_BT/pytest/Performance/'))
sys.path.insert(0, os.path.abspath('tests/VRTE_BT/pytest/RecoveryNotification/'))
sys.path.insert(0, os.path.abspath('tests/VRTE_BT/pytest/SharedMemory/'))
sys.path.insert(0, os.path.abspath('tests/VRTE_BT/pytest/SupervisedEntity/'))
sys.path.insert(0, os.path.abspath('tests/VRTE_BT/pytest/Watchdog/'))

# Add binary test framework documentation
sys.path.insert(0, os.path.abspath('tools/ted_facade'))
sys.path.insert(0, os.path.abspath('tools/tester_daemon_com'))

sys.path.insert(0, os.path.abspath('tests/saf_process_check'))

# Add docs folder for custom report filters
sys.path.insert(0, os.path.abspath('docs'))

# Generate annotated binary test configurations
sys.path.insert(0, os.path.abspath('tools/arxml_sections'))
from add_arxml_sections import add_section_comments
add_section_comments(Path("tests/framework/phmtest-plugin/model_ar-21-11/PhmContributions_TestFramework.arxml"), Path("_doc/_gen/phm-PhmContributions_TestFramework.arxml"))
add_section_comments(Path("tests/framework/phmtest-plugin/model_ar-21-11/Machines_testframework_machine.arxml"), Path("_doc/_gen/Machines_testframework_machine.arxml"))
add_section_comments(Path("tests/framework/phmtest-plugin/machine_configs/machine_configs.arxml"), Path("_doc/_gen/machine_configs.arxml"))
add_section_comments(Path("tests/framework/phmtest-plugin/model_ar-21-11/PhmContributions_TestFramework_logical_max_boundary.arxml"), Path("_doc/_gen/PhmContributions_TestFramework_logical_max_boundary.arxml"))
add_section_comments(Path("tests/VRTE_SCT/factory/flatcfg/model_ar-21-11/max_buffer_settings/phmtest_system_main.arxml"), Path("_doc/_gen/Factory_SCT_max_buffer_settings.arxml"))
add_section_comments(Path("tests/VRTE_SCT/factory/flatcfg/model_ar-21-11/min_buffer_settings/phmtest_system_main.arxml"), Path("_doc/_gen/Factory_SCT_min_buffer_settings.arxml"))
add_section_comments(Path("tests/VRTE_SCT/factory/flatcfg/model_ar-21-11/default/phmtest_system_main.arxml"), Path("_doc/_gen/Factory_SCT_default_settings.arxml"))
add_section_comments(Path("tests/VRTE_SCT/factory/flatcfg/model_ar-21-11/phm_config_but_no_watchdog_config/phmtest_system_main.arxml"), Path("_doc/_gen/Factory_SCT_no_watchdog_settings.arxml"))
add_section_comments(Path("tests/VRTE_SCT/factory/flatcfg/model_ar-21-11/watchdog_config_but_no_phm_config/phmtest_system_main.arxml"), Path("_doc/_gen/Factory_SCT_no_PhmConfig.arxml"))

# -- Pipeline theme import from conan package "docs_as_code_theme" -----------
sys.path.append(os.path.join(os.path.dirname(__file__)))
theme_available = None
if os.path.isdir('docs_as_code_theme'):
    try:
        import docs_as_code_theme
        from docs_as_code_theme import themeconf
        theme_available = True
        print("[DEBUG] Applying 'docs_as_code_theme'")
    except:
        theme_available = False
        print("[ERROR] Error importing theme, please check the dir 'docs_as_code_theme'")
else:
    theme_available = False
    print("[DEBUG] No 'docs_as_code_theme' available. Install via conan.")

# -- Project information -----------------------------------------------------
project = 'Platform Health Management'
author = 'Clemens Kutz'

copyright = '2022'


# The full version, including alpha/beta/rc tags
release = vrteconf.release


# -- General configuration ---------------------------------------------------

# Add any Sphinx extension module names here, as strings. They can be
# extensions coming with Sphinx (named 'sphinx.ext.*') or your custom
# ones.
extensions = vrteconf.extensions

if theme_available:
    extensions.append('docs_as_code_theme')

# Breathe (doxygen settings)
breathe_projects = {
    "Platform_Health_Management": "_doc/doxygen/xml/"
}

# PlantUML settings
cwd = os.getcwd()
if os.path.exists(os.path.join(cwd, "../_tools/plantuml.jar")):
    plantuml = 'java -Djava.awt.headless=true -jar %s' % os.path.join(cwd, "../_tools/plantuml.jar")
elif os.path.exists('/usr/share/plantuml/plantuml.jar'):
    plantuml = 'java -Djava.awt.headless=true -jar /usr/share/plantuml/plantuml.jar'
else:
    raise RuntimeError("Could not find plantuml.jar, please check the README.md")

# If we are running on windows, we need to manipulate the path,
# otherwise plantuml will have problems.
if os.name == "nt":
    plantuml = plantuml.replace("/", "\\")
    plantuml = plantuml.replace("\\", "\\\\")

plantuml_output_format = 'png'
plantuml_batch_size = 100

# Add any paths that contain templates here, relative to this directory.
templates_path = ['_templates']


# The suffix(es) of source filenames.
# You can specify multiple suffix as a list of string:
#
# source_suffix = ['.rst', '.md']
source_suffix = '.rst'

# Root directory for test results
#tr_rootdir = '_quality_QNX_x86_64/'

# List of patterns, relative to source directory, that match files and
# directories to ignore when looking for source files.
# This pattern also affects html_static_path and html_extra_path.
exclude_patterns = [
    'Thumbs.db',
    '.DS_Store',
    'build',
    '_bin*',
    '_dep*',
    '_build*',
    '_misc',
    '_releases',
    '_tmp',
    '_log',
    'README.md',
    'tools',
    '.azuredevops',
    'cmake',
    '_gen',
    'docs/requirements/AUTOSAR_TPS_ManifestSpecification/_A_Appendix.rst',
    '_ut*',
    '_ct*',
    '_bt*',
    '.pytest_cache*',
    'tests/.pytest_cache*',
    'tests/resourcemeas/README.md',
    'azure-pipeline-templates',
    'tests/studioartifacts/testproject',
    "vrte-process-bundle"
]

autodoc_mock_imports = [
    "pytatoo",
    "paramiko",
    "VRTE_BT",
    "RecoveryNotification",
    "conftest"
]

# -- Options for HTML output -------------------------------------------------

# The theme to use for HTML and HTML Help pages.  See the documentation for
# a list of builtin themes.
#

#import sphinx_theme
#html_theme = "stanford_theme"
#html_theme_path = [sphinx_theme.get_html_theme_path('stanford-theme')]

# Enable referencing images directly
numfig = True

import sphinx_rtd_theme
if theme_available:
    html_theme = 'docs_as_code_theme'
    html_logo = themeconf.html_logo
    html_context = themeconf.html_context
else:
    html_theme = 'sphinx_rtd_theme'

html_theme_path = [sphinx_rtd_theme.get_html_theme_path()]
html_css_files = ['custom.css']

# -- Need Directives configuration ------------------------------------------------

needs_services = vrteconf.needs_services
try:
    needs_layouts = vrteconf.needs_layouts
except AttributeError:
    print('To use layouts in CM-Service, usage of image cloudia5customerdtr.azurecr.io/vrte-build-images/sphinxneeds > 1.1.0 is required')

# -- Helper Function for BT tracing
def tr_link_testcase(app, need, needs, *args, **kwargs):
    if 'classname' not in need or not need['classname']:
        return []

    if 'case' not in need or not need['case']:
        return []

    # pytest_report=f"{need['classname']}::{need['case']}"
    pytest_report = f"{need['case']}"
    googletest_report = f"{need['classname']}"
    links = []
    for need_target in needs.values():
        if 'title' not in need_target:
            continue
        if need_target['title'] in pytest_report or need_target['title'] in googletest_report:
            if need_target['type'] == "test_spec":
                links.append(need_target["id"])

    return links

needs_extra_options = vrteconf.needs_extra_options
needs_types = vrteconf.needs_types
needs_extra_links = vrteconf.needs_extra_links

needs_functions = vrteconf.needs_functions
needs_global_options = vrteconf.needs_global_options
needs_global_options.update({'result_of': ("[[tr_link_testcase()]]", 'type=="testcase"')})

extensions.append('sphinx.ext.autodoc')

# -- Incremental build support -----------------------------------------------
# https://sphinxcontrib-needs.readthedocs.io/en/latest/configuration.html#inc-build

def setup(app):

    try:
        branch_type = 'develop'
        release_branches = ['release/', 'hotfix/']
        branch = subprocess.check_output(['git' , 'rev-parse', '--abbrev-ref', 'HEAD']).strip().decode('ascii')

        if 'main' == branch or any(x in branch for x in release_branches):
            print('Current branch is main or release branch')
            branch_type = 'release'
    except:
        branch_type = 'develop'

    app.tags.add(branch_type)
    add_dynamic_function(app, tr_link_testcase)
