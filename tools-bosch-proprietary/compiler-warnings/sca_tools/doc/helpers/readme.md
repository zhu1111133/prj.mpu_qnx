# Helper Scripts 

This directory contains scripts to simplify work with markdown files.

<a name="generate_html_anchors.py"></a>

## generate_html_anchors.py

Script generates HTML anchors in markdown files based on headings in file, except the first (main) heading.
Anchors are generated in files right above the corresponding headings. By default, script runs in 'dry-run'
mode, it creates temporary files with '.tmp' extension with generated links, original markdown files are
not being changed. To update original files, run script with option `--apply`

| Arguments              | Description                                                                              |
| ---------------------- | ---------------------------------------------------------------------------------------- |
| --apply                | Boolean parameter. Applies changes to original markdown files. Default is set to `False` |
| --dir                  | Path to a directory with markdown files. Default is directory where script started       |


*Example of generated HTML anchor for the markdown heading:*

```
<a name="foo-bar"></a>

## Foo bar
```

<a name="validate_links.py"></a>

## validate_links.py

Script validates links in markdown files in the specified directory. It checks that each link is pointing to an
existing markdown heading or file. All external links are excluded from validation.
As result script prints the links that are referring to a non-existing headings or files.

| Arguments              | Description                                                                              |
| ---------------------- | ---------------------------------------------------------------------------------------- |
| --dir                  | Path to a directory with markdown files. Default is directory where script started       |
