#!/usr/bin/env python

import git
import os
import shutil

def get_git_root():
    repo = git.Repo(os.getcwd(), search_parent_directories=True)
    root = repo.working_tree_dir
    return root

githook_dir = '/.git/hooks/'
tools_dir = '/tools/'
repo_dir = get_git_root()

file_list = [
    "format-staged.sh",
    "git-clang-format.bat",
    "git-clang-format.py",
    "pre-commit"
    ]

def main():
    for filename in file_list:
        shutil.copy (repo_dir + tools_dir + filename, repo_dir + githook_dir)
    return

if __name__ == '__main__':
    main()
