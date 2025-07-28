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

sys.path.insert(0, os.path.abspath('/conf'))
print("Sys Path: ", sys.path)

import vrteconf as vrteconf

sys.path.append(os.path.relpath('scripts'))
import do_gen_detail_design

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

project = 'stm-aap-state-manager-project-shared-platform'
copyright = '2024'
#author = ''

# The full version, including alpha/beta/rc tags
release = vrteconf.release


# -- General configuration ---------------------------------------------------

# Add any Sphinx extension module names here, as strings. They can be
# extensions coming with Sphinx (named 'sphinx.ext.*') or your custom
# ones.
extensions = vrteconf.extensions

if theme_available:
    extensions.append('docs_as_code_theme')  # until not added to vrteconf.extensions!

#Breathe (doxygen settings)
breathe_projects = {
    #"VRTE": "example/SimpleFcCluster/_build_docs/doxy/xml/"
    "stm-aap-state-manager-project-shared-platform": "_doc/doxygen/xml/"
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

# Add any paths that contain templates here, relative to this directory.
templates_path = ['_templates']


# The suffix(es) of source filenames.
# You can specify multiple suffix as a list of string:
#
source_suffix = ['.rst', '.md']
#source_suffix = '.rst'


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
        '_bt*',
        '_tools/astree',
        '_ut_tools',
        'doc',
        '.azuredevops'
        ]


# -- Options for HTML output -------------------------------------------------

# The theme to use for HTML and HTML Help pages.  See the documentation for
# a list of builtin themes.
#

#import sphinx_theme
import sphinx_rtd_theme
if theme_available:
    html_theme = 'docs_as_code_theme'
    html_logo = themeconf.html_logo
    html_context = themeconf.html_context
else:
    html_theme = 'sphinx_rtd_theme'

# Same for both themes:
html_theme_path = [sphinx_rtd_theme.get_html_theme_path()]
html_css_files = [ 'custom.css']

# Add any paths that contain custom static files (such as style sheets) here,
# relative to this directory. They are copied after the builtin static files,
# so a file named "default.css" will overwrite the builtin "default.css".
html_static_path =  ['docs/sphinx_static', '_doc/doxygen/html/']

# -- Needs Layout configuration -----------------------------------------------
# Note: this enables the CM-Service; this links the requirements to the feature work items.

try:
    needs_layouts = vrteconf.needs_layouts
except AttributeError:
    print('To use layouts in CM-Service, usage of image cloudia5customerdtr.azurecr.io/vrte-build-images/sphinxneeds > 1.1.0 is required')

# -- Helper Function for BT and UT tracing
def tr_link_testcase(app, need, needs, *args, **kwargs):
    if ('case_name' not in need or not need['case_name']) and ('suite' not in need or not need['suite']):
        return []
    report = f"{need['case_name']}"
    report_suite = f"{need['suite']}"
    report = report.upper()
    report_suite = report_suite.upper()

    links = []
    # loop over all needs...
    for need_target in needs.values():
        if 'full_title' not in need_target:
            continue
        if 'type' not in need_target:
            continue
        if need_target['type'] == 'test_spec' :
            if need_target['full_title'].upper() == report or 'TEST_' + need_target['full_title'].upper() == report:
                links.append(need_target["id"])
            elif need_target['full_title'].upper() == report_suite or 'TEST_' + need_target['full_title'].upper() == report_suite:
                links.append(need_target["id"])

    return links



# -- Directives configuration ------------------------------------------------

needs_services = vrteconf.needs_services
needs_extra_options = vrteconf.needs_extra_options
needs_types = vrteconf.needs_types
needs_extra_links = vrteconf.needs_extra_links

needs_functions = vrteconf.needs_functions
needs_functions.append(tr_link_testcase)
needs_global_options = vrteconf.needs_global_options
needs_global_options.update({'result_of': ("[[tr_link_testcase()]]", 'type=="testcase"')})

suppress_warnings = ['myst.header']


# -- Generate Test specs for UT from *.cpp files -------------------------------------
# This function iterates through all UT *.cpp files, 
# extracts only the group name specified by '@defgroup' keyword
# and writes to vrte_ut.rst with the format:
#   .. doxygengroup:: <Test Suite Group Name>
#       :project: stm-aap-state-manager-project-shared-platform
# The final html output is done automatically via Doxygen/Breathe
def generateUTspecs():
    ut_tests_path = 'tests/VRTE_UT'
    vrte_project   = 'stm-aap-state-manager-project-shared-platform'

    # following path and filename pattern for BT and CT
    vrte_ut_filepath = 'docs/test/Unit Tests/vrte_ut.rst'
    vrte_ut_contents = '************\nUnit Tests\n************\n\n'

    # walk through all directories, sub-directories, and files under UT test folder
    for root, dirs, files in os.walk(ut_tests_path):
        for file in files:
            filepath = os.path.join(root, file)
            with open(filepath, 'r') as ut_file:
                for line_no, line in enumerate(ut_file):
                     # find if UT test file contains keyword "@defgroup"
                    if '@defgroup' in line:
                        # extract group name and include in testspec contents
                        vrte_ut_contents += '.. doxygengroup:: ' + line.split(' ')[2] + '\n'
                        vrte_ut_contents += '    :project: ' + vrte_project + '\n\n'

    # clear all file content
    open(vrte_ut_filepath, 'w').close()
    # write all extracted test spec contents
    with open(vrte_ut_filepath, 'w') as ut_docs:
            ut_docs.write(vrte_ut_contents)


# -- Generate Test Results------------------------------------------------------
# When Test Results are available, iterate through all *.xml files and
# create *.rst output file with all results. Otherwise create an ampty file
# in order to prevent error during generation of doc on local machine.
def generateTestResults(test_scope):
    result_base_path = '_test_reports/_' + test_scope + '_reports/' + test_scope + '/'
    result_file_name = 'results_' + test_scope + '.rst'

    if not os.path.isdir(result_base_path):
        os.makedirs(result_base_path, exist_ok=True)


    files = os.listdir(result_base_path)
# clear file content
    open(result_base_path + result_file_name, 'w').close()
    with open(result_base_path + result_file_name, 'w') as file:
        file.write('************************\n')
        file.write(test_scope.upper()+' Results\n')
        file.write('************************\n\n')
        for xml in files:
            if ((not xml.endswith('.rst')) and (not xml.endswith('logs')) and (not xml.endswith('.txt'))):
                file.write('.. test-file:: ' + test_scope.upper () + '_' + xml + '\n')
                file.write('    :file: ' + result_base_path + xml + '/' + xml + '_' + test_scope.upper () +  '_report.xml\n')
                file.write('    :id: ' + test_scope.upper () + '_STM_' + xml.upper() + '\n')
                file.write('    :auto_suites:\n')
                file.write('    :auto_cases:\n\n')

generateTestResults('ut')
generateTestResults('ct')
generateUTspecs()

# Generate detail design documents from doxygen for subcomponents
do_gen_detail_design.generate()
