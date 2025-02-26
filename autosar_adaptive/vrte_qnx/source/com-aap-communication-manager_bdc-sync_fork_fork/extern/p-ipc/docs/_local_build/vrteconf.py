"""
Process configuration for sphinx-needs.

© 2023 ETAS GmbH. All rights reserved.
"""

# The full version, including alpha/beta/rc tags
release = ''

# Add any Sphinx extension module names here, as strings. They can be
# extensions coming with Sphinx (named 'sphinx.ext.*') or your custom
# ones.
extensions = [ 'sphinxcontrib.needs',
               'sphinxcontrib.plantuml', 
               'sphinxcontrib.test_reports', 
               'breathe',
               'sphinx.ext.mathjax',
               'sphinx.ext.ifconfig',
               'myst_parser',
               'sphinx.ext.autodoc'
             ]


# -- Directives configuration ------------------------------------------------
from cmservice import ChangeManagementService
import os

needs_services = {
    # To fix warning described here: https://github.com/useblocks/sphinxcontrib-needs/issues/168
    # Cloud GitHub configuration
    'github-issues': {},
    'github-prs': {},
    'github-commits': {},

    'cm-service': {
        'class': ChangeManagementService,
        'class_init': {
            'custom_init': True,
        }
    }
}

from docutils.parsers.rst import directives

needs_extra_options = [ 'dng_id', 
                        'safety_level', 
                        'securityrelevant',
                        'cfg_type',
                        'bin_type',
                        'if_type',
                        'reject_reason', 
                        'wi_id', 
                        'wi_link', 
                        'wi_type', 
                        'area_path', 
                        'iteration_path' 
                     ]

needs_layouts = {
     'related-info': {
         'grid': 'simple',
         'layout': {
             'head': ['<<meta("type_name")>>: **<<meta("title")>>** <<meta_id()>>  <<collapse_button("meta", collapsed="icon:arrow-down-circle", visible="icon:arrow-right-circle", initial=False)>>'],
             'meta': ['<<meta_all(prefix="", postfix="", exclude=["layout", "wi_link"], no_links=True)>>',
                      '<<meta_links_all(prefix="", postfix="", exclude=None)>>',
                      'link: <<link("wi_link", "link", is_dynamic=True)>>']
         }
     }
}

# TODO: needs_statuses is colliding with .. test-file::. Why?
#needs_statuses = [
#    dict(name="open", description="Nothing done yet"),
#    dict(name="in progress", description="Someone is working on it"),
#    dict(name="implemented", description="Work is done and implemented"),
#]

needs_types = [
               # Common
               dict(directive="verify", title="Verification Criteria", prefix="VC_", color="#b894ff", style="artifact"),
               dict(directive="test_spec", title="Test Specification", prefix="TS_", color="#bbff00", style="artifact"),
               dict(directive="work_item", title="Work Item", prefix="WI_", color="#9856a5", style="node"),

               # Product Level
               dict(directive="stake_req", title="Stakeholder Requirement", prefix="STK_", color="#ffffff", style="artifact"),
               dict(directive="req", title="Product Requirement", prefix="RS_", color="#ffffff", style="artifact"),
               dict(directive="dpl_env", title="Deployment Execution Environment", prefix="ENV_", color="#cff3fc", style="node"),
               dict(directive="dpl_proj", title="Deployment Project", prefix="PRJ_", color="#cff3fc", style="node"),
               dict(directive="fc", title="Function Cluster", prefix="FC_", color="#cff3fc", style="component"),
               dict(directive="interface", title="Interface", prefix="IF_", color="#60ebc8", style="interface"),
               dict(directive="arc_des_dec", title="Architectural Design Decision", prefix="ADD_", color="#efff9c", style="artifact"),

               # Function Cluster Level
               dict(directive="sw_req", title="Software Requirement", prefix="SWS_", color="#ffffff", style="artifact"),
               dict(directive="package", title="Build Package", prefix="BP_", color="#7573ff", style="folder"),
               dict(directive="sw_bin", title="Software Binary", prefix="SB_", color="#8cb2ff", style="rectangle"),
               dict(directive="config", title="Configuration", prefix="CFG_", color="#8cb2ff", style="file"),
               dict(directive="pub_if", title="Public Interface", prefix="PUB_", color="#60ebc8", style="interface"),
               dict(directive="sw_comp", title="Software Component", prefix="SC_", color="#1fdb25", style="component"),
               dict(directive="des_dec", title="Design Decision", prefix="DD_", color="#efff9c", style="artifact"),
               
               # Kept for backwards compatibility
               dict(directive="need", title="Need", prefix="N_", color="#9856a5", style="node")
               ]

needs_extra_links = [
   {
      "option": "includes",
      "incoming": "included by",
      "outgoing": "includes",
      "style_start": "*-",
      "style_end": "-"
   },
   {
      "option": "provided_by",
      "incoming": "provides",
      "outgoing": "provided by",
      "style_start": "-",
      "style_end": "-#"
   },
   {
      "option": "requires",
      "incoming": "is required by",
      "outgoing": "requires",
      "style_start": "#-",
      "style_end": "-("
   },
   {
      "option": "configured_by",
      "incoming": "configures",
      "outgoing": "is configured by",
      "style_start": "-",
      "style_end": ">"
   },
   {
      "option": "realized_by",
      "incoming": "realizes",
      "outgoing": "is realized by"
   },
   {
      "option": "satisfied_by",
      "incoming": "satisfies",
      "outgoing": "is satisfied by"
   },
   {
      "option": "relates_to",
      "incoming": "related by",
      "outgoing": "relates to",
      "style_start": "-",
      "style_end": "->"
   },
   {
      "option": "tests",
      "incoming": "tested by",
      "outgoing": "tests",
      "style_start": "-up",
      "style_end": "->"
   },
   {
      "option": "verified_by",
      "incoming": "verifies",
      "outgoing": "verified by"
   },
   {
      "option": "result_of",
      "incoming": "test result",
      "outgoing": "result of",
      "style_start": "-up",
      "style_end": "->"
   },
   {
      "option": "implemented_by",
      "incoming": "implements",
      "outgoing": "implemented by"
   },
]


needs_functions = []

needs_global_options = {}

needs_warnings = {}
