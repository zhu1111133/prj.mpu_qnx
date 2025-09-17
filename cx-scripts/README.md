# C/C++ Source File Copier

This Python script (`copy_source_files.py`) is designed to copy C/C++ source files from a specified source directory to a target directory, while preserving the original directory structure. It's particularly useful for gathering all relevant source code into a single, organized location. The script also includes robust handling for symlinks to prevent infinite loops and ensures only C/C++ related files are copied.

## Features

*   **Preserves Directory Structure:** Replicates the source directory hierarchy in the target location.
*   **C/C++ File Filtering:** Only copies files with common C/C++ extensions (`.c`, `.cpp`, `.cc`, `.cxx`, `.c++`, `.h`, `.hpp`, `.hh`, `.hxx`, `.h++`).
*   **Symlink Handling:**
    *   Follows symlinked directories and copies their contents.
    *   Copies the *content* of symlinked files (not the symlink itself).
    *   **Detects and Prevents Infinite Loops:** Uses a visited path mechanism to avoid getting stuck in symlink cycles.
*   **Logging:** Provides detailed logs of the copy process to the console and a `file_copy.log` file.
*   **User Confirmation:** Prompts the user before proceeding if the target directory already exists.

## Prerequisites

*   Python 3.x

## How to Use

1.  **Save the Script:** Save the provided Python code as `copy_source_files.py` (or any other `.py` extension).
2.  **Run from Terminal:** Open your terminal or command prompt and navigate to the directory where you saved the script.

### Basic Usage

To copy C/C++ files from a source directory (e.g., `my_project`) to a new directory named `oss` (default target directory):

```bash
python3 copy_source_files.py --source my_project