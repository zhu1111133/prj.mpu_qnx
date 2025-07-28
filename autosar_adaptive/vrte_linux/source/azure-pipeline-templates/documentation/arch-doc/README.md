<!-- 
#********************************************************************************************************************
#*                                                                                                                  *
#* COPYRIGHT RESERVED, Robert Bosch GmbH, 2020. All rights reserved.                                                *
#* The reproduction, distribution and utilization of this document as well as the communication of its contents to  *
#* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.   *
#* All rights reserved in the event of the grant of a patent, utility model or design.                              *
#*                                                                                                                  *
#********************************************************************************************************************
-->

# Description

This Azure Pipelines template is used to generate a human readable document (html) out of architecture information (model and textual data) including an upload to a static web site server that hosts the html pages. The adress of the static web site server is: https://docs.platform.ara.bosch-cloudia.com

Architecture is modelled in [Structurizr DSL](https://github.com/structurizr/dsl) and misc diagrams are written in [Mermaid](https://mermaid-js.github.io/mermaid) format. C4PlantUml files are generated from the [Structurizr DSL](https://github.com/structurizr/dsl). Finally picture files are generated from the diagram sources (mermaid and C4PlantUml).

The textual documentation that includes the generated picture file is written in [RST format](https://www.sphinx-doc.org/en/master/usage/restructuredtext/basics.html) ideally using an [Arc42 template](https://arc42.org/) that shall be adapted to support the [C4 methodology](https://c4model.com/).

## Architecture documentation processing workflow

![Azure Pipeline Execution Flow](pipeline-flow.drawio.svg)
## Folder Structure

The Azure pipeline assumes the following file/folder structure to be present:

```
<arch root>
  |-model <folder>
  |  |- structurizr.dsl file(s)
  |-doc <folder>
  |  |- _gen_ <folder>
  |  |- rst <folder>
  |  |   |- subchapter1.rst
  |  |   |- subchapter2.rst
  |  |   |- images <folder>
  |  |      |- image1.png
  |  |      |- image2.jpg
  |  |- mermaid <folder>
  |  |   |- mermaid_file1.mmd
  |  |   |- mermaid_file2.mmd
  |  |- puml <folder>
  |  |   |- uml_diagram1.puml
  |  |   |- uml_diagram2.puml
  |  |   |- structurizr_<c4 view>.puml
  |  |- index.rst file
  |  |- conf.py file
```

### archroot

Is a parameter in the pipeline template and defines the relative path from the GIT repository root to the child folders. If the model, doc folder are in the Git repository root then this parameter shall be empty. If it is not empty it must not start but must always end with a slash '/'.

### archroot/model

Contains the main [Structurizr DSL](https://structurizr.com/help/text) file and optionally *included* child dsl files from which the plantuml diagrams are generated (in the *doc/puml* folder).

### archroot/doc

Contains the root index.rst and conf.py file that is used by the sphinx tooling to generate the final architecture document(s).

#### archroot/doc/_gen

Contains the generated html files.

#### archroot/doc/mermaid

Contains the mermaid .mmd files that are processed and image files generated out of it. The image files are stored in the *archroot/doc/images*.folder and are called xyz.mmd.png or xyz.mmd.svg depending on the Azure pipeline configuration.

#### archroot/doc/images

Contains the image files that are manually created or which were generated from the mermaid files.

#### archroot/doc/puml

Contains the puml files that are referenced from the rst files and are converted on the fly by the sphinx tooling to images during the html files creation.
The files whose name starts with *structurizr* is generated from the model files in the *model* folder. These files shall not be versioned.


## Example

Find in [this GIT repository](https://dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_git/architecture_vrte_dev_infra) an example on how the template is used.
