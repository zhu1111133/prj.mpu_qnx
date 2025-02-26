#!/usr/bin/env python
# ----------------------------------------------------------------------------
# Usage: This is a script to help developers with the usage
# of the HELIX framework
# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
# Filename: qac_utils.py
# Author(s): Ingo Jauch CC-AD/ESW4 (Maintainer)
#            Andre Silva CC-AD/ESW4 (Maintainer)
# ----------------------------------------------------------------------------

from qac.qac_version import QacVersion


def has_summary_export(config):
    qac_version = QacVersion(config.cli_version_string)
    (major, minor) = qac_version.major_minor()

    return qac_version.is_helix() and (major > 2019 or minor >= 2)
