"""
   Copyright (C) 2025 Robert Bosch GmbH.
   The reproduction, distribution and utilization of this file
   as well as the communication of its contents to others without
   express authorization is prohibited. Offenders will be held
   liable for the payment of damages. All rights reserved in the
   event of the grant of a patent, utility model or design.
"""

"""Sphinx theme configuration definitions."""

from typing import Any, Dict

# from .utils import COPIER_TEMPLATE_ANSWERS

_THEME_OPTIONS = {
    "sphinx_book_theme": {
        # supports only sphinx<7 (as of 07/2023)
        "show_navbar_depth": 1,
        "collapse_navigation": True,
        "repository_url": "https://github.boschdevcloud.com/mpc4/prj.mpu_qnx",
        "use_repository_button": True,
        "use_edit_page_button": True,
        "repository_branch": "main",
        "home_page_in_toc": True,
        "search_bar_text": "Search...",
        "home_page_in_toc": False,
        "navbar_center": ["boschbanner.html"],
    },
    "sphinx_rtd_theme": {
        # supports only sphinx<7 (as of 07/2023)
        "collapse_navigation": True,
        "logo_only": False,
    },
    "pydata_sphinx_theme": {
        # supports sphinx 7+ but needs a slightly different toc structure for the main top nav to look right
        "collapse_navigation": True,
        "use_edit_page_button": False,
        "icon_links": [
            {
                "name": "GitHub",
                "url": "https://github.boschdevcloud.com/mpc4/prj.mpu_qnx",
                "icon": "fa-brands fa-square-github",
                "type": "fontawesome",
            }
        ],
    },
}


def theme_options(theme: str) -> Dict[str, Any]:
    """Get the theme options dict for a given supported theme."""
    if theme not in _THEME_OPTIONS:
        raise Exception(f"theme {theme} is not supported. Must be one of {_THEME_OPTIONS.keys}.")

    return _THEME_OPTIONS[theme]
