# XC-CT Sphinx Templates

Here you find latest released templates for XC-CT SWAD and SWCDD


## Contribution

For feedback or improvement, please contact EPL Architecture group
https://inside-docupedia.bosch.com/confluence/display/OneCMEPL/Contact+Persons


**Content:**
The source of templates you find in subfolder _source_.
They will include Tips and Hints how to fill out the chapters. You can safely remove those Tips in your project after you added your content.

In this template folder, SWAD and 1..n SWCDDs are build together in a single HTML page. You can control the generation by adapting the corresponding *.rst files:  

* index.rst: control the main chapters, e.g. if you want to separate SWCDD and SWAD
* swad/swad_index.rst: control which sub rst files shall be included
* swcdd/swcdd_index.rst: control which SWCDDs (1..n) shall be included in doc generation
* swcdd/swcdd_a.rst: control which chapters in SWCDD A  shall be included in doc generation

To generate the HTML in folder _build_ call

* build.bat (for Windows)
* setup.ps1 (call once to create the build environment) and build.ps1 (for Windows - powershell)
* build.sh (for Linux, WSL, OSD etc.)

or call _sphinx-build -b html source build_ in the top level folder

On Top Level Page of the generated HTML you find an example of _PLANTUML_ diagram.
The architecture team recommends for traceability and consistency, that for SWCDD and SWAD you should use the Enterprise Architect diagrams from your project or the Building Set model. PlantUml is an additional method you can use for additional diagrams.

To publish you can use the scripts:
* publish.sh (for Linux, WSL, OSD etc.)
* publish.ps1 (for Windows - powershell), if setup.ps1 was called before

Call the scripts without arguments to see the usage:

    Usage: publish.sh DOCUPEDIA_ROOT DOCUPEDIA_TOKEN
             DOCUPEDIA_ROOT: e.g. Inter+Node+Communication, if document shall be published in https://inside-docupedia.bosch.com/confluence/display/ESPHome/Inter+Node+Communication
             DOCUPEDIA_TOKEN: your Personal Access Token from  https://inside-docupedia.bosch.com/confluence/plugins/personalaccesstokens/usertokens.action


**Configuration**
There are serveral files for document configuration

* config.py: Project settings and top-level control of the sphinx tool
* _static/s5defs.txt: provede common roles you can use in your reStructuredText e.g. color codes
* _static/bosch.css: Overwrite default.css (from spinx-rdt-theme) e.g. color codes
* _static/bosch.css: Overwrite default.css (from spinx-rdt-theme) e.g. document layout

The overall theme is _sphinx-rtd-theme_ (https://github.com/readthedocs/sphinx_rtd_theme)

In subfolder _img_ you can put your image files to be used in your documents in PNG, JPEG, BPM or SVG.

## Tags

## Links

Reference Syntax of RST (reStructuredText) (https://docutils.sourceforge.io/docs/)


## More about us

Visit [XC-CT Architecture](https://inside-docupedia.bosch.com/confluence/x/cz96Lw) for more information


(C) 2021-2022 Robert Bosch GmbH
----
