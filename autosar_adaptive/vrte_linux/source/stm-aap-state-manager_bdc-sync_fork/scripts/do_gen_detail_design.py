#!/usr/bin/env python3

'''
(C) 2021 Robert Bosch GmbH.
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

vrte_project   = 'stm-aap-state-manager'
vrte_component = 'bosch::vrte::stm'

subcomponents = {'cm':           ['Doxygen Documentation' ,'/libs/cm'],
                'eh':            ['Doxygen Documentation' ,'/libs/eh'],
                'ecucfg':        ['Config Manager'        ,'/libs/common'],
                'osm':           ['Doxygen Documentation' ,'/libs/osm'],
                'fgm':           ['Doxygen Documentation' ,'/libs/fgm'],
                'sm':            ['Doxygen Documentation' ,'/libs/sm'],
                'pluginmanager': ['Plugin Manager'        ,'/libs/common'],
                'testing':       ['Doxygen Documentation' ,'/tests'],
                '':              ['Generic'               ,'/libs/common'],}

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

def main():

    #0. Get root folder
    print('======================================================')
    print(__file__ + ' is generating detail designs...')
    get_root_dir = subprocess.run(['git', 'rev-parse', '--show-toplevel'], stdout=subprocess.PIPE).stdout
    root_dir = str(get_root_dir).strip('b\'').replace('\\n', '')
    print('Root folder: ' + root_dir + '\n')

    #1. Get list of all generated class documents by Doxygen
    os.chdir(root_dir + DOXYGEN_XML_PATH)
    result = subprocess.run(['ls class*.xml'], shell=True, stdout=subprocess.PIPE)
    paths = list(str(result.stdout).split('\\n'))

    #2. Parse namespaces from xml file name
    classedDict = {}
    for path in paths:
        classedDict[path.strip('b\'').strip('class').strip('\.xml').replace('_1_1', '::').replace('__', '_')] =\
                                                                                    path.strip('b\'').strip('\.xml')

    #3. Category classes for each subcomponents
    for subcomp_key in subcomponents.keys():
        print(subcomponents[subcomp_key][0] + ':')
        if subcomp_key == '':
            children_class = [cls for cls in classedDict if re.fullmatch(vrte_component + ':{2}[\w]+', cls)]
            removed_namespace = vrte_component + '::'
        else:
            children_class = [cls for cls in classedDict if (vrte_component + '::' + subcomp_key) in cls]
            removed_namespace = vrte_component + '::' + subcomp_key + '::'

        #4. Create docx-as-code document for each subcomponent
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
                    # print(classedDict[class_ns])
                    # Write class name
                    f.write(doc_class_name_template.replace('$$CLASS_NAME$$', class_ns.replace(removed_namespace, '')))

                    # Write class diagram reference to doxygen
                    inherit_graph = root_dir + DOXYGEN_HTML_PATH + '/' + classedDict[class_ns] + '__inherit__graph.png'
                    coll_graph    = root_dir + DOXYGEN_HTML_PATH + '/' + classedDict[class_ns] + '__coll__graph.png'
                    if os.path.exists(inherit_graph):
                        f.write(class_ns.replace(removed_namespace, '') + ' inheritance diagram:\n\n')
                        f.write('.. image:: ' + os.path.relpath(inherit_graph, os.path.dirname(output_doc)) + '\n\n')
                    if os.path.exists(coll_graph):
                        f.write(class_ns.replace(removed_namespace, '') + ' collaboration diagram:\n\n')
                        f.write('.. image:: ' + os.path.relpath(coll_graph, os.path.dirname(output_doc)) + '\n\n')

                    # Write class desciption reference to doxygen
                    f.write(doc_class_content_template.replace('$$CLASS_NAMESPACE$$', class_ns)
                                                        .replace('$$PROJECT_NAME$$', vrte_project))
        print()
    print('======================================================')

if __name__ == '__main__':
    main()
    sys.exit(0)
