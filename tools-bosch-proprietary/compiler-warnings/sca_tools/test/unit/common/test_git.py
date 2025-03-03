# =============================================================================
#  C O P Y R I G H T
# -----------------------------------------------------------------------------
#  Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
#
#  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
#  distribution is an offensive act against international law and may be
#  prosecuted under federal law. Its content is company confidential.
# =============================================================================
#  Filename: test_git.py
# ----------------------------------------------------------------------------
""" Tests for swq/common/git/git.py """

from unittest import TestCase
from unittest.mock import patch, Mock
from git import GitError, InvalidGitRepositoryError
from swq.common import git
from swq.common.return_codes import RC_GIT_COMMAND_ERROR


@patch('git.Repo')
class TestGitCommands(TestCase):
    """Test Git commands included git module"""
    def setUp(self):
        self.config = Mock(git_diff_filter='rd',
                           project_root='/path/to/project',
                           merge_base='origin/develop')
        self.repo_search_parent_directories = True
        self.target_hash = 'abc123'

    def test_rev_parse(self, mocked_git_repo):
        """Test rev_parse function"""
        # Without errors
        mocked_git_repo.return_value = Mock()
        mocked_git = mocked_git_repo.return_value.git
        mocked_rev_parse = mocked_git.rev_parse
        _git_output = 'output'
        mocked_rev_parse.return_value = _git_output
        expected_output = _git_output

        output, return_code = git.rev_parse(self.config.project_root)

        mocked_git_repo.assert_called_once_with(
            self.config.project_root,
            search_parent_directories=self.repo_search_parent_directories)
        mocked_rev_parse.assert_called_once_with('--verify', 'HEAD')
        self.assertEqual(output, expected_output)
        self.assertEqual(return_code, 0)
        mocked_git_repo.reset_mock()

        # With git.Repo error
        mocked_git_repo.side_effect = InvalidGitRepositoryError
        expected_output = ''

        output, return_code = git.rev_parse(self.config.project_root)

        mocked_git_repo.assert_called_once_with(
            self.config.project_root,
            search_parent_directories=self.repo_search_parent_directories)
        mocked_git.assert_not_called()
        self.assertEqual(output, expected_output)
        self.assertEqual(return_code, RC_GIT_COMMAND_ERROR)
        mocked_git_repo.reset_mock()

        # With git.GitError error
        mocked_git_repo.return_value = Mock()
        mocked_git = mocked_git_repo.return_value.git
        mocked_rev_parse = mocked_git.rev_parse
        mocked_rev_parse.side_effect = GitError
        expected_output = ''

        output, return_code = git.rev_parse(self.config.project_root)

        self.assertEqual(output, expected_output)
        self.assertEqual(return_code, RC_GIT_COMMAND_ERROR)
        mocked_git_repo.reset_mock()

    def test_merge_base_hash(self, mocked_git_repo):
        """Test merge_base_hash function"""
        # Without errors
        mocked_git_repo.return_value = Mock()
        mocked_git = mocked_git_repo.return_value.git
        mocked_merge_base = mocked_git.merge_base
        _git_output = 'output'
        mocked_merge_base.return_value = _git_output
        expected_output = _git_output

        output, return_code = git.merge_base(self.config.project_root,
                                             self.target_hash)

        mocked_merge_base.assert_called_once_with('HEAD', self.target_hash)
        self.assertEqual(output, expected_output)
        self.assertEqual(return_code, 0)
        mocked_git_repo.reset_mock()

        # With git.GitError error
        mocked_git_repo.return_value = Mock()
        mocked_git = mocked_git_repo.return_value.git
        mocked_merge_base = mocked_git.merge_base
        mocked_merge_base.side_effect = GitError
        expected_output = ''

        output, return_code = git.merge_base(self.config.project_root,
                                             self.target_hash)

        self.assertEqual(output, expected_output)
        self.assertEqual(return_code, RC_GIT_COMMAND_ERROR)
        mocked_git_repo.reset_mock()

    def test_git_diff(self, mocked_git_repo):
        """Test git_diff function"""
        # Without errors
        mocked_git_repo.return_value = Mock()
        mocked_git = mocked_git_repo.return_value.git
        mocked_diff = mocked_git.diff
        _diff_filter = 'rd'
        _git_output = 'output'
        mocked_diff.return_value = _git_output
        expected_output = _git_output

        output, return_code = git.git_diff(self.config.project_root,
                                           self.target_hash,
                                           diff_filter=_diff_filter)

        mocked_diff.assert_called_once_with(self.target_hash,
                                            'HEAD',
                                            name_only=True,
                                            diff_filter=_diff_filter)
        self.assertEqual(output, expected_output)
        self.assertEqual(return_code, 0)
        mocked_git_repo.reset_mock()

        # With git.GitError error
        mocked_git_repo.return_value = Mock()
        mocked_git = mocked_git_repo.return_value.git
        mocked_diff = mocked_git.diff
        mocked_diff.side_effect = GitError
        expected_output = ''

        output, return_code = git.git_diff(self.config.project_root,
                                           self.target_hash)

        self.assertEqual(output, expected_output)
        self.assertEqual(return_code, RC_GIT_COMMAND_ERROR)
        mocked_git_repo.reset_mock()

    def test_git_diff_submodule(self, mocked_git_repo):
        """Test git_diff_submodule function"""
        # Without errors
        mocked_git_repo.return_value = Mock()
        mocked_git = mocked_git_repo.return_value.git
        mocked_diff = mocked_git.diff
        _diff_filter = 'rd'
        _git_output = 'output'
        _submodule = 'foo'
        mocked_diff.return_value = _git_output
        expected_output = _git_output

        output, return_code = git.git_diff_submodule(self.config.project_root,
                                                     self.target_hash,
                                                     _submodule, _diff_filter)

        mocked_diff.assert_called_once_with(self.target_hash,
                                            'HEAD',
                                            _submodule,
                                            name_only=True,
                                            diff_filter=_diff_filter)
        self.assertEqual(output, expected_output)
        self.assertEqual(return_code, 0)
        mocked_git_repo.reset_mock()

        # With git.GitError error
        mocked_git_repo.return_value = Mock()
        mocked_git = mocked_git_repo.return_value.git
        mocked_diff = mocked_git.diff
        mocked_diff.side_effect = GitError
        expected_output = ''

        output, return_code = git.git_diff_submodule(self.config.project_root,
                                                     self.target_hash,
                                                     _submodule, _diff_filter)

        self.assertEqual(output, expected_output)
        self.assertEqual(return_code, RC_GIT_COMMAND_ERROR)
        mocked_git_repo.reset_mock()
