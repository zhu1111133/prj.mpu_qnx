<!--
  \copyright  (c) 2018-2020 Robert Bosch GmbH. All rights reserved.
-->
<!--- Markdown: https://help.github.com/en/github/writing-on-github --->

---
title: Diagnostics User Documentation
subtitle: "Tools for Documentation"
author: Diagnostics Team
version: 0.0.1
rights: © 2020 Robert Bosch GmbH
lang: "en"
titlepage: true
---


---

**Copyright Notice**

&copy; 2020 Robert Bosch GmbH. All rights reserved.

---


## References ##
This documentation provides an overview about tools we are using for User-Documentation generation process.

## Overview ##

 * generateCodeCoverage.sh
 * generatePlantumlPNGs.py
 * generateDocumentation.py


### Tool generatePlantumlPNGs.py ###

`python` script to generate _png_ images from _Plantuml_ files. Therefore, this script will scan all folders for `*.plantuml` files and convert this via _Plantuml_ tool.

For more information you can call:

```
python3 generatePlantumlPNGs.py -h
```


#### Used python libraries: ####

 * subprocess
 * logging
 * pathlib
 * argparse

Thus, you have to install `python3-distutils`, `Plantuml` and `sphinx-build`.

### Tool generateUserDocumentation.py ###

`python` script which uses Sphinx to generate User Documentation.

For more information you can call:

```
python3 generateDocumentation.py -h
```

To create pdf files a working latex (Xelatex) installation is required.

The script will generate a User Documentation stored in `doc`.