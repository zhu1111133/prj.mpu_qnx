from pete.lib.file_interface_base import FileInterfaceBase
from os.path import abspath
import os

os.chdir(os.path.dirname(__file__))


class Assertions:
    """Container with assertions for FileInterface tests."""

    def __init__(self):
        self.create_dir_entries = set()
        self.upload_file_entries = list()


class FileInterfaceBaseSpy(FileInterfaceBase):
    """
    Class to test callouts done from FileInterfaceBase.

    This class is a spy, which records all forwarding calls
    from FileInterfaceBase.
    """

    def __init__(self, assertions):
        super().__init__()
        self.assertions: Assertions = assertions

    def _upload_file(self, local_path, remote_path, overwrite=None):
        assert (local_path, remote_path) in self.assertions.upload_file_entries

    def _create_dirs(self, dirs: set):
        assert self.create_dir_entries == self.assertions.create_dir_entries

    def test_upload_batch(self, local_path, remote_path):
        self.prepare_upload(local_path, remote_path)
        self.do_upload()


def test_upload_batch_single_file():
    """Upload a single file."""
    assertions = Assertions()
    assertions.create_dir_entries.add("/test_files_out")
    assertions.upload_file_entries.append((abspath("test_files/my_file_in_tmp.txt"),
                                           "/test_files_out/my_file_in_tmp.txt"))
    FileInterfaceBaseSpy(assertions).test_upload_batch(
        abspath("test_files/my_file_in_tmp.txt"),
        "/test_files_out")


def test_upload_batch_single_file_very_long_path():
    """Upload a single file."""
    assertions = Assertions()
    assertions.create_dir_entries |= \
        {
            "/test_files_out",
            "/test_files_out/very",
            "/test_files_out/very/long",
            "/test_files_out/very/long/path"
        }
    assertions.upload_file_entries.append((abspath("test_files/my_file_in_tmp.txt"),
                                           "/test_files_out/very/long/path/my_file_in_tmp.txt"))
    FileInterfaceBaseSpy(assertions).test_upload_batch(
        abspath("test_files/my_file_in_tmp.txt"),
        "/test_files_out/very/long/path")


def test_upload_batch_single_directory():
    """Upload a single directory."""
    assertions = Assertions()
    assertions.create_dir_entries |= \
        {
            "/test_files_out",
            "/test_files_out/test_files",
            "/test_files_out/test_files/my_empty_folder",
            "/test_files_out/test_files/my_folder"
        }
    assertions.upload_file_entries += \
        [
            (
                abspath("test_files/my_file_in_tmp.txt"),
                "/test_files_out/test_files/my_file_in_tmp.txt"
            ),
            (
                abspath("test_files/my_folder/my_file_in_folder.txt"),
                "/test_files_out/test_files/my_folder/my_file_in_folder.txt"
            ),
        ]
    FileInterfaceBaseSpy(assertions).test_upload_batch(
        abspath("test_files"),
        "/test_files_out")


def test_upload_batch_single_directory_contents():
    """Upload a single directory's contents."""
    assertions = Assertions()
    assertions.create_dir_entries |= \
        {
            "/test_files_out",
            "/test_files_out/my_empty_folder",
            "/test_files_out/my_folder"
        }
    assertions.upload_file_entries += \
        [
            (
                abspath("test_files/my_file_in_tmp.txt"),
                "/test_files_out/my_file_in_tmp.txt"
            ),
            (
                abspath("test_files/my_folder/my_file_in_folder.txt"),
                "/test_files_out/my_folder/my_file_in_folder.txt"
            ),
        ]
    FileInterfaceBaseSpy(assertions).test_upload_batch(
        abspath("test_files/*"),
        "/test_files_out")
    FileInterfaceBaseSpy(assertions).test_upload_batch(
        abspath("test_files/**"),
        "/test_files_out")


def test_upload_batch_filter():
    """Upload with a glob filter."""
    assertions = Assertions()
    assertions.create_dir_entries |= \
        {
            "/test_files_out",
        }
    assertions.upload_file_entries += \
        [
            (
                abspath("test_files/my_file_in_tmp.txt"),
                "/test_files_out/my_file_in_tmp.txt"
            )
        ]
    FileInterfaceBaseSpy(assertions).test_upload_batch(
        abspath("test_files/*.txt"),
        "/test_files_out")


def test_upload_batch_filter_recursive():
    """Upload with a recursive glob filter."""
    assertions = Assertions()
    assertions.create_dir_entries |= \
        {
            "/test_files_out",
        }
    assertions.upload_file_entries += \
        [
            (
                abspath("test_files/my_file_in_tmp.txt"),
                "/test_files_out/my_file_in_tmp.txt"
            ),
            (
                abspath("test_files/my_folder/my_file_in_folder.txt"),
                "/test_files_out/my_file_in_folder.txt"
            ),
        ]
    FileInterfaceBaseSpy(assertions).test_upload_batch(
        abspath("test_files/**/*.txt"),
        "/test_files_out")


if __name__ == "__main__":
    test_upload_batch_single_file()
    test_upload_batch_single_file_very_long_path()
    test_upload_batch_single_directory()
    test_upload_batch_single_directory_contents()
    test_upload_batch_filter()
    test_upload_batch_filter_recursive()
