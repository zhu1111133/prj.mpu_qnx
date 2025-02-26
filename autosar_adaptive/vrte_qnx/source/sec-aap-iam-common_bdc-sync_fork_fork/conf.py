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

sys.path.append(os.path.abspath('/conf'))
import vrteconf as vrteconf

sys.path.append(os.path.join(os.path.dirname(__file__)))
print("Sys Path: ", sys.path)

import itertools
from sphinxcontrib.needs.api import add_dynamic_function

# Support fallback for default theme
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

project = 'sec-aap-iam-common'
copyright = '2023'
author = 'VRTESecurityTeam'

# The full version, including alpha/beta/rc tags
#Remark: We currently don't set the version information.
#release = vrteconf.release


# -- General configuration ---------------------------------------------------

# Add any Sphinx extension module names here, as strings. They can be
# extensions coming with Sphinx (named 'sphinx.ext.*') or your custom
# ones.

extensions = vrteconf.extensions
if theme_available:
  extensions.append('docs_as_code_theme')  # until not added to vrteconf.extensions!

#Breathe (doxygen settings)
breathe_projects = {
    "sec-aap-iam-common": "_doc/doxygen/xml/"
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

plantuml_output_format = 'svg'
plantuml_batch_size = 100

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
        '.git',
        'Thumbs.db',
        '.DS_Store',
        'build',
    	'test_framework',
        '_dep*',
        '_build*',
        '_misc',
        '_releases',
        '_tmp',
        '_log',
        'doc',
        'README.md',
        '**/README.md',
        '.azuredevops',
        '**/ShapesLibrary/_build',
        'package',
        'docs/data_model/template',
        'docs/instructions/template',
        'venv'
        ]

# Use command line parameter `-t show_process_requirements` if you want to see
# the requirements for the process and their linkage to process elements.
if not tags.has('show_process_requirements'):
    exclude_patterns.append('docs/process_requirements')


# -- Options for HTML output -------------------------------------------------

# The theme to use for HTML and HTML Help pages.  See the documentation for
# a list of builtin themes.
#

# import sphinx_theme
# html_theme = "stanford_theme"
# html_theme_path = [sphinx_theme.get_html_theme_path('stanford-theme')]

import sphinx_rtd_theme

if theme_available:
    html_theme = "docs_as_code_theme"
    html_logo = themeconf.html_logo
    html_context = themeconf.html_context
else:
    html_theme = "sphinx_rtd_theme"

# Same for both themes:
html_theme_path = [sphinx_rtd_theme.get_html_theme_path()]
html_css_files = ["custom.css"]

# Add any paths that contain custom static files (such as style sheets) here,
# relative to this directory. They are copied after the builtin static files,
# so a file named "default.css" will overwrite the builtin "default.css".
html_static_path = ['_static', '_doc/doxygen/html/']


# -- Directives configuration ------------------------------------------------

needs_services = vrteconf.needs_services
needs_extra_options = vrteconf.needs_extra_options
needs_types = vrteconf.needs_types
needs_extra_links = vrteconf.needs_extra_links

needs_global_options = vrteconf.needs_global_options

needs_global_options.update({"result_of": "[[tr_link('classname', 'title')]]"})
needs_types.append(
    dict(
        directive="test_conf",
        title="Test Configuration",
        prefix="TC_",
        color="#ac6dd1",
        style="artifact",
    )
)
try:
    needs_layouts = vrteconf.needs_layouts
except AttributeError:
    print(
        "To use layouts in CM-Service, usage of image cloudia5customerdtr.azurecr.io/vrte-build-images/sphinxneeds > 1.1.0 is required"
    )
