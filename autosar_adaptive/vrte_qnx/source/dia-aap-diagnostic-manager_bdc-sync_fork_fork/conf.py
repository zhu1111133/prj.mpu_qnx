# @copyright 2020-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
#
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
import glob
import pathlib
import subprocess

script_path = pathlib.Path( __file__ ).parent

sys.path.insert(0, os.path.abspath('vrte-docs-conf'))
sys.path.insert(0, os.path.abspath('/conf'))
# get core extensions
sys.path.insert(0, os.path.abspath('libs/core/src/CMakeModules/conf_ReST/_extensions'))
print("Sys Path: ", sys.path)

import vrteconf as vrteconf

# Logging
from sphinx.util import logging
logger = logging.getLogger(__name__)

from sphinxcontrib.needs.api import add_dynamic_function

# -- Generate test results ---------------------------------------------------
if subprocess.call([sys.executable, 'docs/scripts/test_results.py']):
    print("[ERROR] Error calling test_results.py!")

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

project = 'dia-diagnostic-manager'
copyright = '2021'
author = ''

# The full version, including alpha/beta/rc tags
release = vrteconf.release


# -- General configuration ---------------------------------------------------

# Add any Sphinx extension module names here, as strings. They can be
# extensions coming with Sphinx (named 'sphinx.ext.*') or your custom
# ones.
extensions = vrteconf.extensions

# To link to Doxygen generated files
extensions.append( 'LinkToDoxygen' )

# To filter content from TOC-Tree
extensions.append( 'TocTreeWithFilter' )
# We don't want to see this elements in the TOC tree within this project
toc_tree_remove_tags = ['uCoreGenericDocumentation', 'uCoreGenericDocumentationSingle','uCorePublicInterfaces','notUsedInVrte']

doxygen_root_path_html = str(script_path/"_doc/html/doxygen")

#Breathe (doxygen settings)
breathe_projects = {
    "VRTE": "_doc/doxy/xml/"
    }

breathe_default_project = "VRTE"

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
plantuml_syntax_error_image = True
plantuml_batch_size = 100

# Add any paths that contain templates here, relative to this directory.
templates_path = ['_templates']

# The suffix(es) of source filenames.
# You can specify multiple suffix as a list of string:
#
# source_suffix = ['.rst', '.md']
source_suffix = '.rst'

needs_id_regex = '^[A-Za-z0-9_]{3,}'

# List of patterns, relative to source directory, that match files and
# directories to ignore when looking for source files.
# This pattern also affects html_static_path and html_extra_path.
exclude_patterns = [
        'Thumbs.db',
        'build',
        # Ignore all _* dirs except _tools/process
        '_[!t]*',
        '_t[!o]*',
        '_to[!o]*',
        '_too[!l]*',
        '_tool[!s]*',
        '_tools?*',
        '_tools/[!p]*',
        '_tools/p[!r]*',
        '_tools/pr[!o]*',
        '_tools/pro[!c]*',
        '_tools/proc[!e]*',
        '_tools/proce[!s]*',
        '_tools/proces[!s]*',
        '_tools/process?*',
        'README.md',
        'tools',
        'azure-pipeline-templates/*',
        # Ignore Readme file from example folder
        'example/Readme.md',
        # Ignore hidden directories
        '.*',
        '**/.*',
        # Ignore some files from uCore
        '**/core/src/README.md',
        '**/core/tools/templateGenerator/README.md',
        '**/core/tools/templateGenerator/README.rst',
        '**/README_Details.md',
        '**/README_Main.md',
        '**/README_Tools.md',
        # Ignore in VRTE not used plugins and interfaces
        '**/core/src/dia_coreadapter_app_state_management',
        '**/core/src/dia_coreadapter_trace',
        '**/core/src/dia_coreadapter_trace_aralog',
        '**/core/src/dia_coreplugin_dynamic_loader',
        '**/core/src/dia_coreplugin_updownload',
        '**/core/src/dia_coreplugin_srvhdl_internal',
        '**/core/src/dia_coreplugin_dem_base/docs/user_docu/User_Docu_001_PublicInterfaces.rst',
        '**/core/src/dia_coreplugin_dem_srvhdl/docs/user_docu/User_Docu_001_PublicInterfaces.rst',
        '**/core/src/dia_coreplugin_doip/docs/user_docu/User_Docu_001_PublicInterfaces.rst',
        '**/core/src/dia_coreplugin_ecureset/docs/user_docu/User_Docu_001_PublicInterfaces.rst',
        '**/core/src/dia_coreplugin_engine/docs/user_docu/User_Docu_001_PublicInterfaces.rst',
        '**/core/src/dia_coreplugin_props/docs/user_docu/User_Docu_001_PublicInterfaces.rst',
        '**/core/src/dia_coreplugin_roe/docs/user_docu/User_Docu_001_PublicInterfaces.rst',
        '**/core/src/dia_coreplugin_routines/docs/user_docu/User_Docu_001_PublicInterfaces.rst',
        '**/core/src/dia_coreplugin_security/docs/user_docu/User_Docu_001_PublicInterfaces.rst',
        '**/core/src/dia_coreplugin_udd/docs/user_docu/User_Docu_001_PublicInterfaces.rst',
        '**/core/src/dia_plugin_persistence/docs/user_docu/User_Docu_001_PublicInterfaces.rst',
        '**/core/src/dia_ukernel/docs/user_docu/User_Docu_001_PublicInterfaces.rst',
        # Ignore README from test demo client
        'tests/test_doip_python_demo_client/README.md',
        # Ignore developer BTs
        'tests/VRTE_BT/pytest/BT_Developer',
        ]


# -- Options for HTML output -------------------------------------------------

# The theme to use for HTML and HTML Help pages.  See the documentation for
# a list of builtin themes.
#

#import sphinx_theme
#html_theme = "stanford_theme"
#html_theme_path = [sphinx_theme.get_html_theme_path('stanford-theme')]

if theme_available:
    html_theme = 'docs_as_code_theme'
    html_logo = themeconf.html_logo
    html_context = themeconf.html_context
    html_theme_path = [docs_as_code_theme.get_html_theme_path()]
else:
    import sphinx_rtd_theme
    html_theme = 'sphinx_rtd_theme'
    html_theme_path = [sphinx_rtd_theme.get_html_theme_path()]

html_css_files = ['custom.css']

# Add any paths that contain custom static files (such as style sheets) here,
# relative to this directory. They are copied after the builtin static files,
# so a file named "default.css" will overwrite the builtin "default.css".
html_static_path = ['docs/_static']

html_extra_path = ['docs_extra']

# -- Need Directives configuration ------------------------------------------------

needs_services = vrteconf.needs_services
needs_extra_options = vrteconf.needs_extra_options
needs_global_options = vrteconf.needs_global_options
needs_types = vrteconf.needs_types
needs_extra_links = vrteconf.needs_extra_links

try:
    needs_layouts = vrteconf.needs_layouts
except AttributeError:
    print('To use layouts in CM-Service, usage of image cloudia5customerdtr.azurecr.io/vrte-build-images/sphinxneeds > 1.1.0 is required')


# -- Test report configuration -------------------------------------------------

# Use longer test case IDs to avoid collisions
tr_case_id_length = 10


def tr_link_testcase(app, need, needs, *args, **kwargs):
    '''
    Helper Function for test result tracing
    '''

    if 'classname' not in need or not need['classname']:
        return []

    if 'case' not in need or not need['case']:
        return []

    test_opt = f"{need['classname']}::{need['case']}"
    links = []
    for need_target in needs.values():
        if 'title' not in need_target:
            continue
        if test_opt == need_target['title']:
            links.append(need_target["id"])

    return links

needs_global_options.update({'result_of': ("[[tr_link_testcase()]]", 'type=="testcase"')})


# Cache for the result of find_needs_included_by_sw_bin
needs_included_by_sw_bin = dict()

def find_needs_included_by_sw_bin(needs):
    '''
    Build up dict of needs that are included by any sw_bin
    '''

    global needs_included_by_sw_bin

    if needs_included_by_sw_bin:
        return needs_included_by_sw_bin

    needs_included_by_sw_bin = dict()
    for sw_bin in (n for n in needs.values() if n['type'] == 'sw_bin' and 'includes' in n):
        for include in sw_bin['includes']:
            needs_included_by_sw_bin.setdefault(include, []).append(sw_bin)

    return needs_included_by_sw_bin


def tr_link_bin_testspec(app, need, needs, *args, **kwargs):
    '''
    Helper Function to link binary with test specification
    '''

    # Collect the need ids that are linked as tested
    tests = set()
    if 'tests' in need:
        # filter out our own function name
        tests = {t for t in need['tests'] if not 'tr_link_bin_testspec' in t}
    else:
        tests = set()

    # This is where we collect the need ids of linked binaries
    sw_bins = set()
    processed_pairs = set()

    for tested_need in (needs[t] for t in tests):
        if tested_need['type'] == 'sw_req' and 'satisfied_by' in tested_need:
            for satisfied_need in (needs[s] for s in tested_need['satisfied_by']):
                if satisfied_need['type'] in ('sw_bin', 'pub_if'):
                    if satisfied_need['id'] not in tests:
                        if (satisfied_need['id'], need['id']) not in processed_pairs:
                            sw_bins.add(satisfied_need['id'])
                            processed_pairs.add((satisfied_need['id'], need['id']))
                elif satisfied_need['type'] == 'sw_comp':
                    needs_included_by_sw_bin = find_needs_included_by_sw_bin(needs)
                    if satisfied_need['id'] in needs_included_by_sw_bin:
                        for sw_bin in needs_included_by_sw_bin[satisfied_need['id']]:
                            if sw_bin['id'] not in tests:
                                if (sw_bin['id'], need['id']) not in processed_pairs:
                                    processed_pairs.add((sw_bin['id'], need['id']))
                                    sw_bins.add(sw_bin['id'])
                    else:
                        logger.warning(f"{satisfied_need['type']} {satisfied_need['id']} is not directly included in any sw_bin!")
                else:
                    logger.info(f"{satisfied_need['type']} {satisfied_need['id']} linked by {tested_need['type']} {tested_need['id']} is not considered for automatic linking to binary test.")

    return list(sw_bins)


def tr_link_pubif_testspec(app, need, needs, *args, **kwargs):
    '''
    Helper Function to link public interface with test specification
    '''

    # Collect the need ids that are linked as tested
    tests = set()
    if 'tests' in need:
        # filter out our own function name
        tests = {t for t in need['tests'] if not 'tr_link_pubif_testspec' in t}
    else:
        tests = set()

    # This is where we collect the need ids of linked public interfaces
    pub_ifs = set()

    for tested_need in (needs[t] for t in tests):
        if tested_need['type'] == 'sw_req' and 'satisfied_by' in tested_need:
            for satisfied_need in (needs[s] for s in tested_need['satisfied_by']):
                if satisfied_need['type'] == 'pub_if' and satisfied_need['id'] not in tests:
                    pub_ifs.add(satisfied_need['id'])

    return list(pub_ifs)


def setup(app):
    # Set up dynamic functions via API in order to still allow incremental build
    # See https://sphinxcontrib-needs.readthedocs.io/en/latest/configuration.html#inc-build
    add_dynamic_function(app, tr_link_testcase)
    add_dynamic_function(app, tr_link_bin_testspec)
    add_dynamic_function(app, tr_link_pubif_testspec)
