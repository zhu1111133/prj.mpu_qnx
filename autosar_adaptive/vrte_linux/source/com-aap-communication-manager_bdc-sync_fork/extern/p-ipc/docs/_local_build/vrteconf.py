# -- General configuration ------------------------------------------------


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
               'myst_parser'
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
                        'bin_type', 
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
               dict(directive="stake_req", title="Stakeholder Requirement", prefix="STAKE_", color="#ac6dd1", style="artifact"),
               dict(directive="sys_req", title="Software SubSystem Requirement", prefix="RS_", color="#ac6dd1", style="artifact"),
               dict(directive="sw_req", title="Software Requirement", prefix="SWS_", color="#ac6dd1", style="artifact"),
               dict(directive="verify", title="Verification Criteria", prefix="VC_", color="#b894ff", style="artifact"),
               dict(directive="package", title="Build Package", prefix="BP_", color="#7573ff", style="package"),
               dict(directive="sw_bin", title="Software Binary", prefix="SB_", color="#8cb2ff", style="node"),
               dict(directive="pub_if", title="Public Interface", prefix="PUB_", color="#60ebc8", style="node"),
               dict(directive="sw_comp", title="Software Component", prefix="SC_", color="#1fdb25", style="component"),
               dict(directive="des_dec", title="Design Decision", prefix="DD_", color="#efff9c", style="artifact"),
               dict(directive="test_spec", title="Test Specification", prefix="TS_", color="#bbff00", style="artifact"),
               dict(directive="work_item", title="Work Item", prefix="WI_", color="#9856a5", style="node"),

               # Kept for backwards compatibility
               dict(directive="need", title="Need", prefix="N_", color="#9856a5", style="node")
               ]

needs_extra_links = [
   {
      "option": "includes",
      "incoming": "included by",
      "outgoing": "includes"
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
      "outgoing": "relates to"
   },
   {
      "option": "tests",
      "incoming": "tested by",
      "outgoing": "tests"
   },
   {
      "option": "verfied_by",
      "incoming": "verfies",
      "outgoing": "verfied by"
   },
   {
      "option": "result_of",
      "incoming": "test result",
      "outgoing": "result of"
   },
   {
      "option": "implemented_by",
      "incoming": "implemented by",
      "outgoing": "implements"
   },
]


needs_functions = []

needs_global_options = {}