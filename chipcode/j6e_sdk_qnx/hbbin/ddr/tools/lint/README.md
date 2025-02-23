# README
# python-src
***

```
    Author: Qishuai Wang
    This is one python script tool, to checkout line length exceed.
```

## Usage:
    python3 c-lint 
```
c-lint.py [-h] [--dir TARGET_DIRECTORY] [--exclude EXC_F]
                 [--ext FILE_EXT] [--tab_size TABLE_SIZE]
                 [--line_limit LINE_COL_LIMIT] [--version]

C-lint program.

optional arguments:
    '--help', '-h', help information.
    '--dir', '-d', input parameter of 'target_directory'.
                    Target directory: This script will check all file in this directory
                    and sub-directorys. Default value './'
    '--exclude', '-x', input parameter of 'exc_f'.
                    Files or directory to be excluded. Format as "xxx yyy zzz", Default value ''
    '--ext', '-e', input parameter of 'file_ext'.
                    File extension: The string of support file's extension. Format as ".c .h", Default value ".py .c .h."
    '--tab_size', '-t', input parameter of 'table_size'.
                    Table size: The columns of one table character. Default value 8.
    '--line_limit', '-l', input parameter of 'line_col_limit'.
                    Line length limit: Max columns of one line. Default value 120.
```


