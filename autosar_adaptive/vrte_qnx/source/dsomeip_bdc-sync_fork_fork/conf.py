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
import pathlib
from docutils import nodes
import json

with open('docs/user_doc/performance_measurements/results.txt', 'r') as f:
    cpu_load = json.load(f)

sys.path.insert(0, os.path.abspath('/conf'))
print("Sys Path: ", sys.path)

import vrteconf as vrteconf

from sphinxcontrib.needs.api import add_dynamic_function

# -- Generate BT Spec --------------------------------------------------------
os.system('python3 tests/BTs_DSOMEIP/script_convert_py_to_rst/dia_convert_to_rst.py tests/BTs_DSOMEIP')

# -- Generate RT Spec --------------------------------------------------------
os.system('python3 tests/RTs/script_convert_py_to_rst/dia_convert_to_rst.py tests/RTs')

# -- Generate TC8 Spec --------------------------------------------------------
os.system('python3 tests/TC8/script_convert_py_to_rst/dia_convert_to_rst.py tests/TC8')

# -- Generate CT Spec from BT Spec --------------------------------------------------------
os.system('python3 tests/BTs_DSOMEIP/script_convert_py_to_rst/convert_bt_to_ct.py')

# -- Project information -----------------------------------------------------

project = 'com-someip'
copyright = '2021'
#author = ''

# The full version, including alpha/beta/rc tags
release = vrteconf.release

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


# -- General configuration ---------------------------------------------------

# Add any Sphinx extension module names here, as strings. They can be
# extensions coming with Sphinx (named 'sphinx.ext.*') or your custom
# ones.
extensions = vrteconf.extensions

if theme_available:
    extensions.append('docs_as_code_theme')  # until not added to vrteconf.extensions!

#Breathe (doxygen settings)
breathe_projects = {
    "VRTE": "_doc/doxygen/xml/"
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
# source_suffix = ['.rst', '.md']
source_suffix = '.rst'

needs_id_regex = '^[A-Za-z0-9_]{3,}'

# List of patterns, relative to source directory, that match files and
# directories to ignore when looking for source files.
# This pattern also affects html_static_path and html_extra_path.
exclude_patterns = [
        'Thumbs.db',
        '.DS_Store',
        '_build',
        'test_framework',
        '_dep*',
        '_build*',
        '_misc',
        '_releases',
        '_tmp',
        '_log',
        'doc',
        'extern/p-ipc',
        'extern/com-aap-communication-manager',
        'linux_tests',
        'README.md',
        '.azuredevops',
        'tools/pete'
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
    html_context['cpu_load'] = cpu_load
else:
    html_theme = 'sphinx_rtd_theme'

# Same for both themes:
html_theme_path = [sphinx_rtd_theme.get_html_theme_path()]
html_css_files = [ 'custom.css']

html_theme_options = {
    # Navigation sticks to scrolling
    'sticky_navigation': True,
    # Unlimited navigation depth
    'navigation_depth': -1 
}

# Add any paths that contain custom static files (such as style sheets) here,
# relative to this directory. They are copied after the builtin static files,
# so a file named "default.css" will overwrite the builtin "default.css".
html_static_path = ['docs/static', '_doc/doxygen/html/']

# -- Needs Layout configuration -----------------------------------------------
# Note: this enables the CM-Service; this links the requirements to the feature work items.

try:
    needs_layouts = vrteconf.needs_layouts
except AttributeError:
    print('To use layouts in CM-Service, usage of image cloudia5customerdtr.azurecr.io/vrte-build-images/sphinxneeds > 1.1.0 is required')

# -- Directives configuration ------------------------------------------------

needs_services = vrteconf.needs_services
needs_extra_options = vrteconf.needs_extra_options
needs_types = vrteconf.needs_types
needs_extra_links = vrteconf.needs_extra_links

needs_functions = vrteconf.needs_functions
needs_global_options = vrteconf.needs_global_options

suppress_warnings = ['myst.header']


def tr_link_testcase(app, need, needs, *args, **kwargs):
    '''
    Helper Function for test result tracing
    '''

    if 'classname' not in need or not need['classname']:
        return []

    if 'case' not in need or not need['case']:
        return []

    if need['case'] == 'Code_Review':
        links = []
        test_name = need['classname'] + '_' + need['case']
        for need_target in needs.values():
            if 'title' not in need_target:
                continue
            if test_name == need_target['id']:
                links.append(need_target['id'])
        return links
    
    if 'UT' in need['id']:
        links = []

        # TEST_F: classname="<TestFixtureName>"
        # TEST_P: classname="<InstantiationName>/<TestFixtureName>"
        temp = need['classname']
        if '/' in temp:                 # TEST_P classname ?
            temp = temp.split('/')[1]   # Get rid of <InstantiationName> and '/'

        # Delete 'Test' word at the end of classname
        test = temp.split('Test')[0]

        # TEST_F: testcase name="<TestName>"
        # TEST_P: testcase name="<TestName>/<Param name>"
        case_name = need['case']
        if '/' in case_name:                    # TEST_P testcase name ?
             case_name = case_name.split('/')[0]# Get rid of '/' and <Param name>

        # Make test ID name
        test_name = 'TS_UT_' + test + '_' + case_name

        # Find same test ID name, and make links.
        for need_target in needs.values():
            if test_name == need_target['id']:
                links.append(need_target['id'])
        return links

    temp = need['classname']
    test_name = temp.split('.')[0]

    if "radar" in temp:
        test_name += "_radar"
    elif "fusion" in temp:
        test_name += "_fusion"
    if "_custom_gw" in temp:
        test_name += "_custom_gw"

    # Needed to be able to trace CT on standard reports page
    if 'CT_' in need['id']:
        test_name = test_name.replace('BT_', 'CT_')

    test_opt = f"{test_name}::{need['case']}"
    links = []
    for need_target in needs.values():
        if 'title' not in need_target:
            continue
        if test_opt == need_target['title']:
            links.append(need_target["id"])

    return links

needs_global_options.update({'result_of': ("[[tr_link_testcase()]]", 'type=="testcase"')})

doxygen_root_path_html = "/sphinxneeds/_doc/html/_static"

def linktofile(app, pattern):
    def role(name, rawtext, text, lineno, inliner, options={}, content=[]):
        app = inliner.document.settings.env.app

        # get doxygen output directory
        doxy_output_path = app.config["doxygen_root_path_html"]

        # get relative path of the source file to the root
        file_path_rel = os.path.relpath(
            inliner.document.attributes["source"], app.srcdir
        )

        # append relative path to output dir --> here we will create the html file from rst
        linkTo = pathlib.Path(str(app.outdir) + "/" + file_path_rel)

        print("Link from " + str(linkTo.parents[0]))
        print("Link to   " + str(doxy_output_path))

        file_path_rel_to_doxy = os.path.relpath(
            doxy_output_path, str(linkTo.parents[0])
        )
        print("Relative path: " + str(file_path_rel_to_doxy))

        doxy_path_rel = os.path.relpath(
            doxy_output_path, app.outdir + "/" + str(file_path_rel)
        )
        print("Parameter: ", text)

        # default link text can be overwritten by the user
        linkText = "Doxygen documentation"
        fileName = ""
        if "<" in text and ">" in text:
          parameterList = text.split("<")
          if 2 == len(parameterList):
            linkText = parameterList[0] #.strip()
            fileName = parameterList[1].replace('>', '')
          elif 1 == len(parameterList):
            fileName = parameterList[0].replace('>', '')
          else:
            print("Error in parameter ", text)
        else:
          print("No link is given in ", text)
          print("Usage: :linkdoxygen:`Text <your filename>`")

        url = str(file_path_rel_to_doxy) + "/" + pattern % (fileName,)
        print("linktofile-role:  name      == " + name)
        print("linktofile-role:  url       == " + url)
        print("linktofile-role:  link text == " + linkText)

        node = nodes.reference(rawtext, linkText, refuri=url, **options)

        return [node], []

    return role


def rstjinja(app, docname, source):
    """
    Render our pages as a jinja template for fancy templating goodness.
    """
    # Make sure we're outputting HTML
    if app.builder.format != 'html':
        return
    src = source[0]
    rendered = app.builder.templates.render_string(
        src, app.config.html_context
    )
    source[0] = rendered

def setup(app):
    # Set up dynamic functions via API in order to still allow incremental build
    # See https://sphinxcontrib-needs.readthedocs.io/en/latest/configuration.html#inc-build
    app.connect("source-read", rstjinja)
    add_dynamic_function(app, tr_link_testcase)
    app.add_role("linkdoxygen", linktofile(app, "%s"))
    app.add_config_value("doxygen_root_path_html", "", "html")
