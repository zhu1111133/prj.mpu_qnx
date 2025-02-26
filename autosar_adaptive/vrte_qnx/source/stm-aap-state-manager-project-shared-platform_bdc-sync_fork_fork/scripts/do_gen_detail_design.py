#!/usr/bin/env python3

'''
(C) 2018-2023 Robert Bosch GmbH.
The reproduction, distribution and utilization of this file as
well as the communication of its contents to others without express
authorization is prohibited. Offenders will be held liable for the
payment of damages. All rights reserved in the event of the grant
'''
import os
import re
import subprocess
import sys

#####################################################
#####################################################
## REQUIRED:
##   - Doxygen must be run before.
##   - Output folder of Doxygen must be available.
##
#####################################################

DOXYGEN_XML_PATH     = '/_doc/doxygen/xml'
DOXYGEN_HTML_PATH    = '/_doc/doxygen/html'
DETAILED_DESIGN_ROOT = '/docs/detailed_design/detailed_design.rst'
DOC_FILE_SUFFIX      = '_detailed_design.rst'
GENFILE_OUT_DIR      = '_doc'

vrte_project   = 'stm-aap-state-manager-project-shared-platform'
vrte_component = 'bosch::vrte::stm'

subcomponents = {'cm':            ['Doxygen Documentation' , '/cm'],
                 'eh':            ['Doxygen Documentation' , '/eh'],
                 'osm':           ['Doxygen Documentation' , '/osm'],
                 'fgm':           ['Doxygen Documentation' , '/fgm'],
                 'smm':           ['Doxygen Documentation' , '/smm'],
                 'nm':            ['Doxygen Documentation' , '/nm'],
                 'sh':            ['Doxygen Documentation' , '/sh'],
                 'ecucfg':        ['Config Manager'        , '/common'],
                 'pluginmanager': ['Plugin Manager'        , '/common'],
                 'persistency':   ['Persistency Handler'   , '/common'],
                 '':              ['Generic'               , '/common'],}

doc_title_template = '''#############################################
$$SUBCOMPONENT$$
#############################################

'''

doc_class_name_template = '''*********************************************
$$CLASS_NAME$$
*********************************************

'''

doc_class_content_template = '''.. doxygenclass:: $$CLASS_NAMESPACE$$
   :members:
   :protected-members:
   :private-members:
   :project: $$PROJECT_NAME$$

'''

doc_struct_content_template = '''.. doxygenstruct:: $$STRUCT_NAMESPACE$$
   :members:
   :protected-members:
   :private-members:
   :project: $$PROJECT_NAME$$

'''

def generate():

    #0. Get root folder
    print('======================================================')
    print(__file__ + ' is generating detail designs...')
    get_root_dir = subprocess.run(['git', 'rev-parse', '--show-toplevel'], stdout=subprocess.PIPE).stdout
    root_dir = str(get_root_dir).strip('b\'').replace('\\n', '')
    print('Root folder: ' + root_dir + '\n')

    #1. Get list of all generated class/struct XML documents by Doxygen
    paths = []
    for file in os.listdir(root_dir + DOXYGEN_XML_PATH):
        if file.endswith('.xml') and not file.startswith('namespace'):
            paths.append(file)

    #2. Convert from XMLs file name to namespaces and store
    #   For e.g: classbosch_1_1vrte_1_1stm_1_1fgm_1_1CIFunctionGroup.xml -> classbosch::vrte::stm::fgm::CIFunctionGroup
    classesDict = {}
    for path in paths:
        classesDict[path.strip('b\'').replace('_1_1', '::').replace('__', '_').replace('.xml', '')] = path.strip('b\'').replace('.xml', '')

    #3. Category classes for each subcomponents
    for subcomp_key in subcomponents.keys():
        print(subcomponents[subcomp_key][0] + ':')
        if subcomp_key == '':
            children_class = [cls for cls in classesDict if re.fullmatch('(struct|class)' + vrte_component + ':{2}[\w]+', cls)]
            removed_namespace = vrte_component + '::'
        else:
            children_class = [cls for cls in classesDict if (vrte_component + '::' + subcomp_key) in cls]
            removed_namespace = vrte_component + '::' + subcomp_key + '::'

        #4. Create docs-as-code document for each subcomponent
        if children_class:
            # print (children_class)
            dir = root_dir + '/' + GENFILE_OUT_DIR + subcomponents[subcomp_key][1]
            if not os.path.isdir(dir):
                os.makedirs(dir)
            output_doc = dir + '/' + ('common' if subcomp_key == '' else subcomp_key) + DOC_FILE_SUFFIX
            rel_path_to_design_root = os.path.relpath(output_doc, root_dir + DETAILED_DESIGN_ROOT)
            print (f'Writing to {output_doc} (rel: {rel_path_to_design_root}')
            with open(output_doc, 'w') as f:
                f.write(doc_title_template.replace('$$SUBCOMPONENT$$', subcomponents[subcomp_key][0]))
                for class_ns in children_class:
                    # Get generated class diagrams from Doxygen (images)
                    inherit_graph = root_dir + DOXYGEN_HTML_PATH + '/' + classesDict[class_ns] + '__inherit__graph.png'
                    coll_graph    = root_dir + DOXYGEN_HTML_PATH + '/' + classesDict[class_ns] + '__coll__graph.png'

                    if class_ns.startswith('struct'):
                        isDoxygenStruct = True
                    elif class_ns.startswith('class'):
                        isDoxygenStruct = False
                    else:
                        print("struct/class name is invalid")
                        continue

                    # Remove prefix struct/class from generated name space
                    class_ns = class_ns.replace('struct', '').replace('class', '')

                    # Write class/struct name
                    f.write(doc_class_name_template.replace('$$CLASS_NAME$$', class_ns.replace(removed_namespace, '')))

                    # Write class diagrams
                    if os.path.exists(inherit_graph):
                        f.write(class_ns.replace(removed_namespace, '') + ' inheritance diagram:\n\n')
                        f.write('.. image:: ' + os.path.relpath(inherit_graph, os.path.dirname(output_doc)) + '\n\n')
                    if os.path.exists(coll_graph):
                        f.write(class_ns.replace(removed_namespace, '') + ' collaboration diagram:\n\n')
                        f.write('.. image:: ' + os.path.relpath(coll_graph, os.path.dirname(output_doc)) + '\n\n')

                    # Write class/struct desciption reference to doxygen
                    if isDoxygenStruct:
                        f.write(doc_struct_content_template.replace('$$STRUCT_NAMESPACE$$', class_ns)
                                                            .replace('$$PROJECT_NAME$$', vrte_project))
                    else:
                        f.write(doc_class_content_template.replace('$$CLASS_NAMESPACE$$', class_ns)
                                                            .replace('$$PROJECT_NAME$$', vrte_project))
        print()
    print('======================================================')

if __name__ == '__main__':
    generate()
    sys.exit(0)
