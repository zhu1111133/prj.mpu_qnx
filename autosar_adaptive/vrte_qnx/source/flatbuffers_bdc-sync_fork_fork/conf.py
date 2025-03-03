# Configuration file for the Sphinx documentation builder.
#
# This file only contains a selection of the most common options. For a full
# list see the documentation:
# https://www.sphinx-doc.org/en/master/usage/configuration.html

import sys
import os
import glob

# -- Generate Test Results------------------------------------------------------
# When Test Results are available, iterate through all *.xml files and
# create *.rst output file with all results. Otherwise create an empty file
# in order to prevent error during generation of doc on local machine.
def generateTestResults(test_scope):
    result_base_path = '_ut/_test_reports/' + test_scope + '_reports/'
    result_file_name = 'test_results_' + test_scope + '.rst'

    if not os.path.isdir(result_base_path):
        os.makedirs(result_base_path, exist_ok=True)

    files = glob.glob(result_base_path + '**/*.xml', recursive=True)

    with open(result_base_path + result_file_name, 'w') as file:
        file.write('UT results' + '\n')
        file.write('==========' + '\n')
        file.write('\n')

        for xml in files:
            if xml.endswith('.xml'):
                #file.write('.. test-results:: ' + result_base_path + xml + '\n')

                # Split the replace in two parts, so if UT_report is not there at least .xml is removed
                test_name = xml.replace(".xml", "")
                if test_scope == 'ut':
                    test_name = test_name.split('/')[-1]
                file.write('.. test-file:: Results for ' + test_scope.upper() + ' ' + test_name + '\n')
                file.write('   :file: ' + xml + '\n')
                file.write('   :id: TR_' + test_scope.upper() + '_' + test_name.upper() + '\n')
                file.write('   :auto_suites:' + '\n')
                file.write('   :auto_cases:' + '\n')
                file.write('\n')


generateTestResults('ut')


# -- Path setup --------------------------------------------------------------
# If extensions (or modules to document with autodoc) are in another directory,
# add these directories to sys.path here. If the directory is relative to the
# documentation root, use os.path.abspath to make it absolute, like shown here.

sys.path.insert(0, os.path.abspath('/conf'))
print("Sys Path: ", sys.path)

import vrteconf as vrteconf

# Support fallback for default theme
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

project = "FLATBUFFERS-Documentation"
copyright = "2024"
author = ""

# The full version, including alpha/beta/rc tags
release = vrteconf.release

# -- General configuration ---------------------------------------------------

# Add any Sphinx extension module names here, as strings. They can be
# extensions coming with Sphinx (named 'sphinx.ext.*') or your custom
# ones.
extensions = vrteconf.extensions
if theme_available:
    extensions.append('docs_as_code_theme')  # until not added to vrteconf.extensions!

# Breathe (doxygen settings)
breathe_projects = {"FLATBUFFERS-Documentation": "_doc/doxygen/xml/"}

# PlantUML settings
cwd = os.getcwd()
if os.path.exists(os.path.join(cwd, "../_tools/plantuml.jar")):
    plantuml = 'java -Djava.awt.headless=true -jar %s' % os.path.join(
        cwd, "../_tools/plantuml.jar")
elif os.path.exists('/usr/share/plantuml/plantuml.jar'):
    plantuml = 'java -Djava.awt.headless=true -jar /usr/share/plantuml/plantuml.jar'
else:
    raise RuntimeError(
        "Could not find plantuml.jar, please check the readme.md")

cpp_id_attributes = [
    "FLATBUFFERS_ATTRIBUTE",
    "FLATBUFFERS_CONSTEXPR",
    "FLATBUFFERS_OVERRIDE",
    "FLATBUFFERS_DELETE_FUNC",
    "FLATBUFFERS_EXCLUDE_COVERAGE_START",
    "FLATBUFFERS_EXCLUDE_COVERAGE_END",
]
cpp_paren_attributes = [
  "(weak)",
  "weak",
]

# If we are running on windows, we need to manipulate the path,
# otherwise plantuml will have problems.
if os.name == "nt":
    plantuml = plantuml.replace("/", "\\")
    plantuml = plantuml.replace("\\", "\\\\")

plantuml_output_format = 'png'

# Add any paths that contain templates here, relative to this directory.
templates_path = ['_templates']


# The suffix(es) of source filenames.
# You can specify multiple suffix as a list of string:
#
# source_suffix = ['.rst', '.md']
source_suffix = '.rst'


# List of patterns, relative to source directory, that match files and
# directories to ignore when looking for source files.
# This pattern also affects html_static_path and html_extra_path.
exclude_patterns = [
    'Thumbs.db',
    '.DS_Store',
    'build',
    '_dep*',
    '_build*',
    '_bin*',
    '_misc',
    '_releases',
    '_tmp',
    '_log',
    'doc',
    'tools',
    'readme.md',
    '**/*.md',
    '.azuredevops',
    'venv',
    'env',
    'docs/requirements/VRTE_RS_FlatCfg.rst',
    'vrte-process-bundle'
]


# -- Options for HTML output -------------------------------------------------

# The theme to use for HTML and HTML Help pages.  See the documentation for
# a list of builtin themes.
#

#import sphinx_theme
#html_theme = "stanford_theme"
#html_theme_path = [sphinx_theme.get_html_theme_path('stanford-theme')]

import sphinx_rtd_theme
if theme_available:
    html_theme = 'docs_as_code_theme'
    html_logo = themeconf.html_logo
    html_context = themeconf.html_context
else:
    html_theme = 'sphinx_rtd_theme'

# Same for both themes:
html_theme_path = [sphinx_rtd_theme.get_html_theme_path()]
html_css_files = ['custom.css']

# Add any paths that contain custom static files (such as style sheets) here,
# relative to this directory. They are copied after the builtin static files,
# so a file named "default.css" will overwrite the builtin "default.css".
html_static_path = ['docs/_static', '_doc/doxygen/html/']

# -- Needs Layout configuration -----------------------------------------------
# Note: this enables the CM-Service; this links the requirements to the feature work items.

try:
    needs_layouts = vrteconf.needs_layouts
except AttributeError:
    print('To use layouts in CM-Service, usage of image cloudia5customerdtr.azurecr.io/vrte-build-images/sphinxneeds > 1.1.0 is required')

# -- Directives configuration ------------------------------------------------

needs_services = vrteconf.needs_services
needs_extra_options = vrteconf.needs_extra_options
needs_types = vrteconf.needs_types + [
    dict(
        directive="sys_req",
        title="System Requirement",
        prefix="SYSREQ_ ",
        color="#efff9c",
        style="artifact",
    ),
]

needs_extra_links = vrteconf.needs_extra_links
needs_functions = vrteconf.needs_functions
needs_global_options = vrteconf.needs_global_options

# -- Helper for requirement analysis
# Currently we do not have "analyze" need defined in vrte_conf.py.
# To run requirement analysis and document result as Docs-As-Code as in intermediate
# solution we added the definition locally.
intermediate_type = dict(
    directive="analyze",
    title="Analysis Results",
    prefix="AY_",
    color="#ac6dd1",
    style="artifact",
)
needs_types.append(intermediate_type)


# -- Helper Function for test tracing
# Function to link the testcase(result) to the test_spec
#
# How?
# Find the testfile of the testcase.
# The test_spec links with satisfied_by to the testfile
#
def tr_link_testcase(app, need, needs, *args, **kwargs):
    if 'classname' not in need or not need['classname']:
        return []

    if 'case' not in need or not need['case']:
        return []

    needs_dict = {x['id']: x for x in needs.values()}

    # Find the ID of the testfile
    testfile_id = ""
    for link_id in need['links']:
        if (needs_dict[link_id]['type'] == 'testfile'):
            testfile_id = link_id
            break

    # Abort if the ID could not be found
    if testfile_id == "":
        print(f"{log_prefix}No test-file found")
        return []

    # Get the ID to the test_spec
    # Unfortunately satisfied_by_back is not yet filled here so we have to search manually
    testspec_id = []
    for search_need in needs.values():
        if search_need['type'] == "test_spec":
            if search_need['satisfied_by'] and testfile_id in search_need['satisfied_by']:
                testspec_id.append(search_need['id'])

    # Check if at least one test_spec was found
    if not testspec_id:
        # Do not output the warning for UT as they normally do not have a spec
        if not testfile_id.startswith("TR_UT_"):
            print(f"{log_prefix}No test_spec found for '{testfile_id}'")
        return []
    else:
        # Done - return the found test_spec
        return testspec_id

needs_functions.append(tr_link_testcase)
needs_global_options.update(
    {'result_of': ("[[tr_link_testcase()]]", 'type=="testcase"')})
