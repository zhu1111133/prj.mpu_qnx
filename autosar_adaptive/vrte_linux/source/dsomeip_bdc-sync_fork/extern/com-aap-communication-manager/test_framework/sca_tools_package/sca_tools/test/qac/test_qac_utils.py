# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
# Filename: 	test_qac_utils.py
# Author(s): 	Andre Silva (CC-AD/ESW4)
# ----------------------------------------------------------------------------
""" Tests for qac/qac_utils.py """

from unittest import TestCase, mock
from unittest.mock import patch
from qac import qac_utils


class TestQacUtils(TestCase):
    """ TestQacUtils class """
    def setUp(self):
        self.config = mock.Mock()

    @patch('qac.qac_utils.QacVersion')
    def test_has_summary_export_true(self, mock_qac_version):
        """ Test has_summary_export_false() return true """
        instance = mock_qac_version.return_value
        instance.major_minor.return_value = (2019, 2)
        instance.is_helix.return_value = True
        self.assertTrue(qac_utils.has_summary_export(self.config))

        instance.major_minor.return_value = (2019, 1)
        self.assertFalse(qac_utils.has_summary_export(self.config))

        instance.is_helix.return_value = False
        instance.major_minor.return_value = (2, 4)
        self.assertFalse(qac_utils.has_summary_export(self.config))
