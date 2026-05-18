"""
   Copyright (C) 2025 Robert Bosch GmbH.
   The reproduction, distribution and utilization of this file as well
   as the communication of its contents to others without express
   authorization is prohibited. Offenders will be held liable for the
   payment of damages. All rights reserved in the event of the grant of
   a patent, utility model or design.
"""

"""sphinx configuration file."""

import sys
from pathlib import Path

if str(Path(__file__).parent) not in sys.path:  # ensure that conf.py path is part of pythons package lookup path
    sys.path.append(str(Path(__file__).parent))

import os
from sphinx.errors import ConfigError
from rdflib import Namespace,Graph
from sphinx_needs.api import add_dynamic_function

from docs.config.themes import theme_options
from docs.config.utils import (
    git_config,
    last_updated_from_git,
    multi_glob,
    version_from_project_toml,
)
import subprocess
from elefanto.sphinx.config.needs_config_parser import NeedsConfigParser
from das_metamodel.needs import REQ as requirement
from das_metamodel import DAS
# NOT intended to be overwritten, but extendable.



# path config
mpu_repo = str(Path(subprocess.check_output("git rev-parse --show-toplevel".split()).decode().strip()))
build_path = Path(f"{mpu_repo}/tools/docs/build/")
sys.path.append(mpu_repo)
metamodel_path = build_path / "metamodel"
ontology_path = metamodel_path / "ontologies"
build_rdf_path = build_path / "rdf"
build_rdf_path.mkdir(parents=True, exist_ok=True)
elefanto_glossary_dir = str(build_path/ "generated" / "glossaries")
elefanto_template_dir = str(build_path/ "generated" / "templates")
elefanto_disable_inference = True

# Overrides via custom configuration
add_extensions = []
add_exclude_patterns = []
add_extra_tags = []
add_needs_types = []
add_needs_extra_options = ["owner","external_tool_test_case_id", "external_tool_test_unit", "testcase_name"]
add_needs_extra_links = []
add_needs_warnings = {}
add_needs_string_links = {}
add_rst_prolog = ""

# -- General configuration -----------------------------------------------------------------------------------

# General information about the project. Should from conf_custom.py
project = "mpc4-mpu-qnx-ppj-fvg4"
elefanto_namespace = "urn:mpc4-mpu-qnx-ppj-fvg4:"
html_show_copyright = False
# The version info for the project you're documenting, acts as replacement for
# |version| and |release|, also used in various other places throughout the
# built documents.
version = version_from_project_toml()
release = version_from_project_toml()

source_suffix = ".rst"
language = "en"
templates_path = ["docs/templates"]

# List of patterns, relative to source directory, that match files and
# directories to ignore when looking for source files.
# This pattern also affects html_static_path and html_extra_path .
exclude_patterns = multi_glob(
    ".*",
    "_*",
    "**/*/README.md",
    "*.md"
)

# -- Options for HTML output ---------------------------------------------------------------------------------

html_theme = "sphinx_book_theme"  # other options see tools/docs/source/config/themes.py
html_theme_options = theme_options(html_theme)
html_static_path = ["docs/assets/"]
html_js_files = ["versioning.js"]  # activate our custom version selector
html_title = project
html_css_files = [f"{html_theme.replace('_', '-')}-custom.css"]  # this allows for special theme customizations
html_last_updated_fmt = last_updated_from_git()
html_sidebars = {"**": ["navbar-logo.html", "version.html", "search-field.html", "sbt-sidebar-nav.html"]}

github_username = git_config("user.name")
github_repository = "repo_url"
# Needs+ Extension Options

# -- Sphinx extensions ---------------------------------------------------------------------------------------
extensions = [
    "das_metamodel.extension",
    "sphinxcontrib.plantuml",
    "sphinx.ext.viewcode",
    "myst_parser",
    "sphinx.ext.graphviz",
    "sphinx.ext.todo",
    "sphinx_copybutton",
    "sphinx.ext.inheritance_diagram",
    "sphinx_design",
    "sphinxcontrib.jquery",
    "sphinx_needs_jira_linker",
    "taco.tm_extension",
    "taco.tc_extension",
]

# Plantuml
plantuml = "java -Djava.awt.headless=true -jar "+mpu_repo+ "/tools/docs/plantuml/plantuml-mit-1.2025.0.jar"
plantuml_output_format = "svg"

# Myst
myst_enable_extensions = ["colon_fence", "attrs_inline"]
myst_heading_anchors = 4
# Needs
needs_build_json = True
master_doc = "index"
needs_id_regex = "^[A-Za-z0-9_]{5,}"  # Allow variants to be lowercase
# Include the ppj_fvg4-specific docs and symlinked trees Sphinx should see
include_patterns = [
    "index.rst",
    "doc/**",
    "doc_symlink/tools/taco_mpu/docs/**",
    "doc_symlink/system/persistency_manager/doc/**",
    "doc_symlink/system/security/doc/**",
    "doc_symlink/system/qnx_bsp/doc/**",
    "doc_symlink/system/ota_app/doc/**",
    "doc_symlink/system/diag_app/ppj_fvg4_app/stm/doc/**",
    "doc_symlink/system/diag_app/ppj_fvg4_app/stm/test/test_cases/**",
    "doc_symlink/arch/doc/**",
    "doc_symlink/tools/sw_int_test/**",
    # Test management artifacts
    "test/test_management/**",
    # Customer-specific OTA docs
    "ota/doc/**",
    "diag/doc/**",
    "aracom_gw/doc/**",

]

needs_plus_file_path = str(build_path /"output"/"needs_plus.json")
needs_plus_cache_file_path  = str(build_path /"output"/"needs_plus_cache.json")
needs_plus_attribute_filter = [ # list of attributes that should be included
    "id",
    "da_status"
]

# metamodel
ontologies = [
    str(ontology_path / "bosch_core_ontology_v1_2.ttl"),
    str(ontology_path / "eng_requirementcore_ontology_v1.ttl"),
    str(ontology_path / "itdm_technicaldocument_ontology_v1.ttl"),
    str(ontology_path / "x_idea_mc_red.ttl"),
]
elefanto_instance_prefix = "instance"
instance_uri = "urn:demonstrator:instance:"
config_parser = NeedsConfigParser(instance_prefix=elefanto_instance_prefix, instance_uri=instance_uri)
# config_parser.parse_configs(original_config_path=str(metamodel_path / "needs.py"), ontology_paths=ontologies)
needs_types, needs_extra_options, needs_extra_links, needs_warnings = config_parser.get_configs()

# Taco extensions
## Test Management
# taco_tm_debug = True
taco_tm_dir = [f"{mpu_repo}/test/test_management"]
taco_tm_output = f"{mpu_repo}/tools/taco_mpu/docs/generated/sw-test-management/"

## Test Cases
# taco_tc_debug = True
taco_tc_dirs = [f"{mpu_repo}/tools/sw_int_test/**/"]
taco_tc_output = f"{mpu_repo}/tools/taco_mpu/docs/generated/sw-test/"
taco_tc_template_dir = f"{mpu_repo}/tools/taco_mpu/docs/templates/"
taco_tc_template_mapping = {
    "cpp": {
        "template": "cpp.yaml",
        "output_file": "cpp_tests.rst",
    },
}

needs_types.extend(
    [
        {"directive": "test-selection", "title": "Test Selection", "prefix": "TL_", "color": "#00BFFF", "style": "octagon"},
        {"directive": "test-suite", "title": "Test Suite", "prefix": "TS_", "color": "#FFD700", "style": "ellipse"},
        {"directive": "par-test", "title": "Test Case", "prefix": "TC_", "color": "#FF69B4", "style": "hexagon"},
    ]
)
needs_extra_links.extend(
    [
        {
            "option": "refered_test_suite",
            "incoming": "is referred to by",
            "outgoing": "refers_test_selection",
            "copy": False,
            "style": "#A9D6E5",
        },
        {
            "option": "contains_test_case",
            "incoming": "contains Test Case",
            "outgoing": "contained_id",
            "copy": False,
            "style": "#F4A261",
        },
        {
            "option": "parameter",
            "incoming": "is part of",
            "outgoing": "part_of",
            "copy": False,
            "style": "#D8E751",
        },
    ]
)

# sphinx-needs layout options
# add permalink icon
needs_layouts = {
    "default": {
        "grid": "simple",
        "layout": {
            "head": [
                '<<meta("type_name")>>: **<<meta("title")>>** <<meta_id()>> <<permalink()>> <<collapse_button("meta", '
                'collapsed="icon:arrow-down-circle", visible="icon:arrow-right-circle", initial=False)>> '
            ],
            "meta": ["<<meta_all(no_links=True)>>", "<<meta_links_all()>>"],
        },
    },
    "test_case_layout": {
        "grid": "simple",
        "layout": {
            "head": [
                '<<meta("type_name")>>: **<<meta("title")>>** <<meta_id()>> <<permalink()>> <<collapse_button("meta", '
                'collapsed="icon:arrow-down-circle", visible="icon:arrow-right-circle", initial=False)>> '
            ],
            "meta": [
               "<<meta_all(no_links=True)>>",
               "<<meta_links_all()>>",
               "Test Outcomes: <<link('https\://rb-itoa-spl-artemis.de.bosch.com:8000/en-US/app/tamer_std_mpc4HwSw/std_taco_details?form.tcidentifier=urn%3Ampc4-mpu-bsw%3A{{id}}', text='Splunk Dashboard', is_dynamic=False)>>",  # noqa: W605
            ],
        },
    }
}

needs_default_layout = "default"
needs_global_options = {
    "layout": ("test_case_layout", 'type == "test-case"', "default"),
}

# Codebeamer configuration
tracker_yaml_path = f"{mpu_repo}/customers/ppj_fvg4/codebeamer_configs/codebeamer_trackers.yaml"
config_json_path = Path(f"{mpu_repo}/customers/ppj_fvg4/codebeamer_configs/config.json")
artifactory_base_url = "https://artifactory-02.boschdevcloud.com/artifactory/mpc4-generic-develop-local/prj.mpu_qnx/docs-as-code/codebeamer/prod/ppj_fvg4/"
artifactory_host = "artifactory-02.boschdevcloud.com"

codebeamer_needs_config = CodebeamerNeedsConfiguration(
    codebeamer_base_url="https://rb-cb-13-p.dev.bosch.com/",
    docs_build_root=str(build_path.resolve()),
    tracker_yaml_path=tracker_yaml_path,
    config_json_path=config_json_path,
    artifactory_base_url=artifactory_base_url,
    artifactory_host=artifactory_host,
)

with Path(tracker_yaml_path).open(mode="r", encoding="utf-8") as codebeamer_trackers_file:
    baselined_codebeamer_trackers = yaml.safe_load(codebeamer_trackers_file)

successfully_registered_tracker_data = codebeamer_needs_config.register_codebeamer_baselined_external_needs(
    baselined_codebeamer_trackers
)

needs_external_needs_cb = codebeamer_needs_config.get_needs_external_needs_config()
doors_needs_external_needs = []
needs_external_needs = [*needs_external_needs_cb, *doors_needs_external_needs]

# elefanto
rel_template_path = "templates"
instance_namespace = Namespace(instance_uri)
group_property = requirement.package
metamodel_extra_ontology = Graph()
elefanto_schema_path = str(build_rdf_path / "schema.ttl")
metamodel_extra_ontology.serialize(destination=elefanto_schema_path)
elefanto_allow_violations = False
elefanto_allow_warnings = False

elefanto_shapes_blacklist = [DAS["BoschRequirement-satisfiesRequirement"], DAS["SoftwareRequirementL5-satisfiesRequirement"], DAS["Requirement-isVerfiedByTestCase"], DAS["AgreedRequirement-isDerivedFrom"], DAS["AgreedRequirement-isVerifiedBy"]]

# This error message is used for all detected errors of the same kind
error_msg = 'The sphinx-needs {0} is defined by the platform and is not intended to be overwritten.'

# Adding custom configuration for extensions
if (None != add_extensions and len(add_extensions) > 0):
    for extension in add_extensions:
        extensions.append(extension)

# Adding custom configuration for exclude patterns
if (None != add_exclude_patterns and len(add_exclude_patterns) > 0):
    for patterns in add_exclude_patterns:
        exclude_patterns.append(patterns)

# Adding custom configuration for needs_types
TYPE_KEYWORD = 'directive'
if (None != add_needs_types and len(add_needs_types) > 0):
    for custom_type in add_needs_types:
        for platform_type in needs_types:
            if (custom_type[TYPE_KEYWORD] == platform_type[TYPE_KEYWORD]):
                raise ConfigError(error_msg.format(f"type '{custom_type[TYPE_KEYWORD]}'"))
        needs_types.append(custom_type)

# Adding custom configuration for needs_extra_options
if (None != add_needs_extra_options and len(add_needs_extra_options) > 0):
    needs_extra_options += add_needs_extra_options

# Adding custom configuration for needs_extra_links
LINK_KEYWORD = 'option'
if (None != add_needs_extra_links and len(add_needs_extra_links) > 0):
    for custom_link in add_needs_extra_links:
        for platform_link in needs_extra_links:
            if (custom_link[LINK_KEYWORD] == platform_link[LINK_KEYWORD]):
                raise ConfigError(error_msg.format(f"extra link with 'option = {custom_link[LINK_KEYWORD]}'"))
        needs_extra_links.append(custom_link)

# Adding custom configuration for needs_warnings
if (None != add_needs_warnings and len(add_needs_warnings) > 0):
    for custom_warning in add_needs_warnings:
        for platform_warning in needs_warnings:
            if (custom_warning == platform_warning):
                raise ConfigError(error_msg.format(f"warning '{custom_warning}'"))
        needs_warnings[custom_warning] = add_needs_warnings[custom_warning]
