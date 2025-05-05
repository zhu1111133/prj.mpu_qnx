## Code formatting
- [Code formatting](#code-formatting)
  - [Python code formatting](#python-code-formatting)
  - [Cmake formatting](#cmake-formatting)
  - [EOL symbols](#eol-symbols)

### <a name="python">Python code formatting</a>

To keep python code in this repository formatted [Black](https://github.com/psf/black) tool is used. It formats code in compliance with [PEP 8](https://peps.python.org/pep-0008/) style guide (full description of Black coding style rules can be found in its [documentation](https://black.readthedocs.io/en/stable/the_black_code_style/current_style.html)).

The tool be installed by running `pip install black`. See [pyproject.toml](../../pyproject.toml) file to check which version of Black is used.
(_Note_: 22.8.0 is the latest version that can be run with Python 3.6, later versions require Python 3.7+)

To format files run `black .` from the main [googletest_baremetal](../..) folder. You can also use following options:
* `--diff` to see what the formatter would change in files
* `--check` to see if any files should be formatted.

*_Using pre-commit hook_*: [.pre-commit-config.yaml](../../.pre-commit-config.yaml) file holds list of pre-commit hooks settings.
To apply it in your local copy of the repository install pre-commit with `pip install pre-commit` and then run `pre-commit install`.
Now black formatter will be automatically applied to all the files staged for commit.
Note that in case some files are changed by pre-commit hook, commit is not created. So repeat `git add` and `git commit` again to commit changes.
Hooks can be turned off by running `pre-commit uninstall`.
### <a name="cmake-formatting">Cmake formatting</a>

Cmake files are formatted using [cmake-format] (https://pypi.org/project/cmake-format/) tool from cmake-lang.
Formatting rules are configured in [.cmake-format](../../.cmake-format) file (all available settings could be found [here](https://cmake-format.readthedocs.io/en/latest/format-usage.html)). 
Use [cmake_format.bat](./cmake_format.bat) script to apply formatting to cmake files in this project or [cmake_format_check.bat](./cmake_format_check.bat) to see is there any files should be formatted 
(both scripts exclude original googletests files from consideration to avoid affecting [modification_review.diff](../../test_package/qualification_documents/modification_review/modification_review.diff))

### <a name="eol-symbols">EOL symbols</a>

To avoid mix of LF and CRLF used as an EOL symbol, that may cause some problems (e.g. with displaying diff in commit changes), LF symbol should be used everywhere in this project (except batch files, see [.gitattributes](../../.gitattributes)). This folder contains [fix_eol.bat](./fix_eol.bat) script that can be run locally. It checks EOL symbols and replace (CRLF->LF) if required.