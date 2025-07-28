'''
(C) 2021 Robert Bosch GmbH.
The reproduction, distribution and utilization of this file as
well as the communication of its contents to others without express
authorization is prohibited. Offenders will be held liable for the
payment of damages. All rights reserved in the event of the grant
of a patent, utility model or design.
'''

import os
import sys
import getopt
import glob
import xml.etree.ElementTree as ET

xmlns='http://autosar.org/schema/r4.0'
ET.register_namespace('',  xmlns)

modeDeclarationGroupTemplate = '\
                <MODE-DECLARATION-GROUP>\n\
                  <SHORT-NAME>{FG}</SHORT-NAME>\n\
                  <INITIAL-MODE-REF DEST="MODE-DECLARATION">/RB/VRTE/Mode_Declaration_Groups/{FG}/{State}</INITIAL-MODE-REF>\n\
                  <MODE-DECLARATIONS>\n\
                  </MODE-DECLARATIONS>\n\
                </MODE-DECLARATION-GROUP>'

functionGroupStateTemplate = '\
                <MODE-DECLARATION>\n\
                    <SHORT-NAME>{State}</SHORT-NAME>\n\
                </MODE-DECLARATION>\n'

modeDeclarationGroupPrototypeTpl = '\
                <MODE-DECLARATION-GROUP-PROTOTYPE>\n\
                    <SHORT-NAME>{FG}</SHORT-NAME>\n\
                    <TYPE-TREF DEST="MODE-DECLARATION-GROUP">/RB/VRTE/Mode_Declaration_Groups/{FG}</TYPE-TREF>\n\
                </MODE-DECLARATION-GROUP-PROTOTYPE>'

swClusterTemplate = '\
                <SOFTWARE-CLUSTER>\n\
                    <SHORT-NAME>{SWCL}</SHORT-NAME>\n\
                    <CATEGORY>PLATFORM_CORE</CATEGORY>\n\
                    <DIAGNOSTIC-EXTRACT-REF DEST="DIAGNOSTIC-CONTRIBUTION-SET">/Diagnostics/Common/DiaContributionSet</DIAGNOSTIC-EXTRACT-REF>\n\
                    <MODULE-INSTANTIATION-REFS>\n\
                    <MODULE-INSTANTIATION-REF DEST="LOG-AND-TRACE-INSTANTIATION">/RB/VRTE/Machines/FlexibleSafety/FlexibleSafety_LogAndTraceInstantiation</MODULE-INSTANTIATION-REF>\n\
                    </MODULE-INSTANTIATION-REFS>\n\
                </SOFTWARE-CLUSTER>'

assignFG2ProcessTmpl = '\
                <FUNCTION-GROUP-STATE-IREF>\n\
                    <CONTEXT-MODE-DECLARATION-GROUP-PROTOTYPE-REF DEST="MODE-DECLARATION-GROUP-PROTOTYPE">/RB/VRTE/Machines/FlexibleSafetyFunctionGroupSet/{FG}</CONTEXT-MODE-DECLARATION-GROUP-PROTOTYPE-REF>\n\
                    <TARGET-MODE-DECLARATION-REF DEST="MODE-DECLARATION">/RB/VRTE/Mode_Declaration_Groups/{FG}/{State}</TARGET-MODE-DECLARATION-REF>\n\
                </FUNCTION-GROUP-STATE-IREF>'

fgInExecutionManifestTemplate ='<CONTEXT-MODE-DECLARATION-GROUP-PROTOTYPE-REF DEST="MODE-DECLARATION-GROUP-PROTOTYPE">/RB/VRTE/Machines/FlexibleSafetyFunctionGroupSet/{FG}</CONTEXT-MODE-DECLARATION-GROUP-PROTOTYPE-REF>'

class bcolors:
    HEADER = '\033[95m'
    OKBLUE = '\033[94m'
    OKCYAN = '\033[96m'
    OKGREEN = '\033[92m'
    WARNING = '\033[93m'
    FAIL = '\033[91m'
    ENDC = '\033[0m'
    BOLD = '\033[1m'
    UNDERLINE = '\033[4m'

class Features:
    INVALID     = 0
    ADD_FG      = 1
    ASSIGN_FG   = 2
    REMOVE_FG   = 3
    ADD_SWCL    = 4
    REMOVE_SWCL = 5
    RENAME_SWCL = 6

currentPath      = os.getcwd() + '/'
outputQtConfPath = currentPath + '../config/'
updatedArxmlPath = outputQtConfPath + 'updated_arxml/'
outputEcucfgPath = outputQtConfPath + 'output_ecucfg/'

exeManifestPath = updatedArxmlPath + 'ExecutionManifest/'
machineStateFile = updatedArxmlPath + 'MachineStates.arxml'
machineManifestFile = updatedArxmlPath + 'MachineManifest/prp_type1_MachineManifest.arxml'
swClusterFile = updatedArxmlPath + 'prpClass1_SWCluster.arxml'

arxmlPath = ''
addFg = ''
addFgStates = []
assignedProcessName = ''
assignedProcessFG = ''
assignedProcessFgState = ''
assignedProcessAppend = False
removeFg = ''
newSWCL = ''
newSWCLName = ''
oldSWCLName = ''
swcl2Remove = ''
keepUpdatedARXML = False
choosedFeature = Features.INVALID

#######################################################################################################
def usage():
    print("usage: gen_config.py [-h] --in=<abs_path_to_arxml_dir> --add_fg=<function_group_name> --fg_state=<state1,state2,...> [--keep]")
    print("                      --in=<abs_path_to_arxml_dir> --assign_ps=<process_name>,<fg_name>,<fg_state> [--append] [--keep]")
    print("                      --in=<abs_path_to_arxml_dir> --rm_fg=<function_group_name> [--keep]")
    print("                      --in=<abs_path_to_arxml_dir> --add_swcl=<swcl_name> [--keep]")
    print("                      --in=<abs_path_to_arxml_dir> --rename_swcl=<old_name,new_name> [--keep]")
    print("")
    print("optional arguments:")
    print("--append            : Use it when assign function group to process if you want to append assigned function group list instead of")
    print("                      removing the exist ones.")
    print("--keep              : Keep your updated ARXMLs instead of using original ARXMLs from prp-configuration.")
    print("")
    print("features:")
    print(""+ bcolors.OKCYAN + " 1. Add a new function group:" + bcolors.ENDC)
    print("    Ex: gen_config.py --in=/prp-configuration/arxml --add_fg=AddFG --fg_state=Off,On,Verify")
    print("    NOTE: First state of the list will be initial state of function group.")
    print(""+ bcolors.OKCYAN + " 2. Assign a function group to process:" + bcolors.ENDC)
    print("    Ex: gen_config.py --in=/prp-configuration/arxml --assign_ps=rb_stm_dummy_app,DefaultFG,On")
    print(""+ bcolors.OKCYAN + " 3. Remove a function group:" + bcolors.ENDC)
    print("    Ex: gen_config.py --in=/prp-configuration/arxml --rm_fg=RemoveFG")
    print(""+ bcolors.OKCYAN + " 4. Add a new Software Cluster (SWCL):" + bcolors.ENDC)
    print("    Ex: gen_config.py --in=/prp-configuration/arxml --add_swcl=SWCLUser1")
    print(""+ bcolors.OKCYAN + " 5. Remove a Software Cluster (SWCL):" + bcolors.ENDC)
    print("    Ex: gen_config.py --in=/prp-configuration/arxml --rm_swcl=SWCLUser1")
    print(""+ bcolors.OKCYAN + " 6. Rename a Software Cluster (SWCL):" + bcolors.ENDC)
    print("    Ex: gen_config.py --in=/prp-configuration/arxml --rename_swcl=SWCLUser1,SWCLUser2")
    print("")
    print("notes: ")
    print("- Updated ARXML files will be generated in /tests/VRTE_QT/config/updated_arxml directory.")
    print("- Ouput Ecucfg files will be generated in /tests/VRTE_QT/config/output_ecucfg directory.")
    print("")

#######################################################################################################
def parse_arguments(argv):
    global arxmlPath
    global addFg
    global addFgStates
    global assignedProcessName
    global assignedProcessFG
    global assignedProcessFgState
    global assignedProcessAppend
    global removeFg
    global newSWCL
    global newSWCLName
    global oldSWCLName
    global swcl2Remove
    global choosedFeature
    global keepUpdatedARXML

    if (len(sys.argv) <= 1):
        usage()
        sys.exit(1)
    try:
        opts, args = getopt.getopt(argv,"h",["in=","add_fg=","fg_state=","assign_ps=","rm_fg=","rename_fg=","add_swcl=","rm_swcl=","rename_swcl=","keep","append"])
    except getopt.GetoptError:
        print_error('[ERROR] Argument is invalid')
        usage()
        sys.exit(1)
    for opt, arg in opts:
        if opt == "-h":
            usage()
            sys.exit(0)
        if opt == "--in":
            arxmlPath = arg
        elif opt == "--add_fg":
            addFg = arg
            choosedFeature = Features.ADD_FG
        elif opt == "--fg_state":
            addFgStates = arg.split(',')
        elif opt == "--assign_ps":
            parsedArg = arg.split(',')
            if parsedArg is not None and len(parsedArg) > 2:
                assignedProcessName = parsedArg[0]
                assignedProcessFG = parsedArg[1]
                assignedProcessFgState = parsedArg[2]
            choosedFeature = Features.ASSIGN_FG
        elif opt == "--rm_fg":
            removeFg = arg
            choosedFeature = Features.REMOVE_FG
        elif opt == "--add_swcl":
            newSWCL = arg
            choosedFeature = Features.ADD_SWCL
        elif opt == "--rm_swcl":
            swcl2Remove = arg
            choosedFeature = Features.REMOVE_SWCL
        elif opt == "--rename_swcl":
            parsedArg = arg.split(',')
            if parsedArg is not None and len(parsedArg) > 1:
                oldSWCLName = parsedArg[0]
                newSWCLName = parsedArg[1]
            choosedFeature = Features.RENAME_SWCL
        elif opt == "--keep":
            keepUpdatedARXML = True
        elif opt == "--append":
            assignedProcessAppend = True

#######################################################################################################
def print_error(error):
    print (bcolors.FAIL + error + bcolors.ENDC)

#######################################################################################################
def init_config_workspace():
    print('[init_config_workspace] ENTER')
    if False == os.path.exists(outputQtConfPath):
        print_error('\t[ERROR]Invalid QT config path')
        sys.exit(1)
    if False == os.path.exists(arxmlPath):
        print_error('\t[ERROR]Invalid ARXML path ' + arxmlPath)
        sys.exit(1)
    print('\tARXML input: ' + arxmlPath + ' is ready!')
    print('\tEcucfg ouput: ' + outputQtConfPath + ' is ready!')

    # Create temporary arxml folder to update
    command='mkdir -p %s' % (updatedArxmlPath)
    result = os.system(command)
    if(result != 0):
        print_error("\t%s returned value: %s" %(result,command))
        sys.exit(1)

    if(False == keepUpdatedARXML):
        # Copy arxml files to temporary arxml folder
        command="cp -rf %s/* %s" % (arxmlPath, updatedArxmlPath)
        result = os.system(command)
        if(result != 0):
            print_error("\t%s returned value: %s" %(result,command))
            sys.exit(1)

    # Create ecucfg output folder
    command='mkdir -p %s' % (outputEcucfgPath)
    result = os.system(command)
    if(result != 0):
        print_error("\t%s returned value: %s" %(result,command))
        sys.exit(1)

    # Check availability of necessary files
    if False == os.path.exists(exeManifestPath):
        print_error('\t[ERROR] Execution Manifest folder is not exist')
        sys.exit(1)
    if False == os.path.exists(machineStateFile):
        print_error('\t[ERROR] Machine State configuration file is not exist')
        sys.exit(1)
    if False == os.path.exists(machineManifestFile):
        print_error('\t[ERROR] Machine Manifest configuration file is not exist')
        sys.exit(1)
    if False == os.path.exists(swClusterFile):
        print_error('\t[ERROR] Software Cluster configuration file is not exist')
        sys.exit(1)

    # Init Adaptive Studio Command Line tool
    init_vrte_fs()

    print('[init_config_workspace] EXIT')

#######################################################################################################
def init_vrte_fs():
    print('[init_vrte_fs] initializing vrte_fs ...')
    # Get dependencies information from conan build
    enVarListFile = currentPath + '../../../environment.sh.env'
    vrte_cli = []
    vrte_cli_path = ''
    if os.path.exists(enVarListFile):
        with open(enVarListFile) as fp:
            Lines = fp.readlines()
            for line in Lines:
                if 'VRTEB_FS_PROCESSOR_CLI_HOME' in line:
                    vrte_cli = line.split('=')
                    if (vrte_cli is not None) and (len(vrte_cli) == 2):
                        vrte_cli_path = vrte_cli[1].strip().strip('\"')

        # Get execution path of vrte_fs
        if vrte_cli_path != '':
            print ('\tvrte_cli_path = ' + vrte_cli_path)
            os.environ['PATH'] = f'{vrte_cli_path}:' + os.environ.get('PATH')
        else:
            print_error('\t[ERROR] vrte_fs tool is not found')
            sys.exit(1)
    else:
        print_error('\t[ERROR] %s is not found.' % enVarListFile)
        print('\t[HINT] Please run conan install!!!')
        sys.exit(1)

#######################################################################################################
def add_fg(f_fgName):
    print('[add_fg] ENTER')
    print('\tAdding function group')
    if f_fgName == '':
        print_error('\t[ERROR]Function group is invalid' )
        sys.exit(1)
    mytree = ET.parse(machineManifestFile)
    myroot = mytree.getroot()
    for child in myroot.findall(".//{%s}FUNCTION-GROUP-SET" % xmlns):
        # print(child.tag, child.attrib)
        for subchild in child.findall(".//{%s}FUNCTION-GROUPS" % xmlns):
            # print(subchild.tag, subchild.attrib)
            for modeDeclararion in subchild.findall(".//{%s}MODE-DECLARATION-GROUP-PROTOTYPE" % xmlns):
                if (f_fgName == modeDeclararion.find(".//{%s}SHORT-NAME"  % xmlns).text):
                    print_error(f"\t[ERROR]FunctionGroup {f_fgName} has been exist!!!")
                    sys.exit(1)
            newFG = subchild.append(ET.fromstring(modeDeclarationGroupPrototypeTpl.format(FG = f_fgName)))
    mytree.write(machineManifestFile, encoding="UTF-8", method="xml", xml_declaration=True)
    print('[add_fg] EXIT')

#######################################################################################################
def add_fg_state(f_fgName, f_fgState):
    print('[add_fg_state] ENTER')
    print('\tAdding function group states')
    if f_fgName == '':
        print_error('\t[ERROR]Function group is invalid' )
        sys.exit(1)

    if len(f_fgState) < 1:
        print_error('\t[ERROR]Function group states is invalid' )
        sys.exit(1)

    mytree = ET.parse(machineStateFile)
    myroot = mytree.getroot()
    for child in myroot.findall(".//{%s}ELEMENTS" % xmlns):
        # print(child.tag, child.attrib)
        for subchild in child.findall(".//{%s}MODE-DECLARATION-GROUP" % xmlns):
            if (f_fgName == subchild.find(".//{%s}SHORT-NAME"  % xmlns).text):
                print_error(f"\t[ERROR]This FunctionGroup {f_fgName} has been exist!!!")
                sys.exit(1)
        newFG = ET.fromstring(modeDeclarationGroupTemplate.format(FG = f_fgName,
                                                                        State = f_fgState[0]))
        newState =  newFG.find("./MODE-DECLARATIONS")
        for state in f_fgState:
            newFGState = newState.append(ET.fromstring(functionGroupStateTemplate.format(State = state)))
        child.append(newFG)
    mytree.write(machineStateFile, encoding="UTF-8", method="xml", xml_declaration=True)
    print('[add_fg_state] EXIT')

#######################################################################################################
def add_swcl(f_swcl):
    print('[add_swcl] ENTER')
    print('\tAdding Software Cluster...')
    if f_swcl == '':
        print_error('\t[ERROR]SWCL name is invalid' )
        sys.exit(1)
    mytree = ET.parse(swClusterFile)
    myroot = mytree.getroot()
    for child in myroot.findall(".//{%s}ELEMENTS" % xmlns):
        # print(child.tag, child.attrib)
        for subchild in child.findall(".//{%s}SOFTWARE-CLUSTER" % xmlns):
            if (f_swcl == subchild.find(".//{%s}SHORT-NAME"  % xmlns).text):
                print_error(f"\t[ERROR]SWCL {f_swcl} has been exist!!!")
                sys.exit(1)
        newSWCL = child.append(ET.fromstring(swClusterTemplate.format(SWCL = f_swcl)))
    mytree.write(swClusterFile, encoding="UTF-8", method="xml", xml_declaration=True)
    print('[add_swcl] EXIT')

#######################################################################################################
def remove_fg(f_fgName):
    print('[remove_fg] ENTER')
    print('\tRemoving function group')
    isFound = False

    if f_fgName == '':
        print_error('\t[ERROR]Function group is invalid' )
        sys.exit(1)
    mytree = ET.parse(machineManifestFile)
    myroot = mytree.getroot()
    for child in myroot.findall(".//{%s}FUNCTION-GROUP-SET" % xmlns):
        # print(child.tag, child.attrib)
        for subchild in child.findall(".//{%s}FUNCTION-GROUPS" % xmlns):
            # print(subchild.tag, subchild.attrib)
            for modeDeclararion in subchild.findall(".//{%s}MODE-DECLARATION-GROUP-PROTOTYPE" % xmlns):
                if (f_fgName == modeDeclararion.find(".//{%s}SHORT-NAME"  % xmlns).text):
                    subchild.remove(modeDeclararion)
                    isFound = True
    if (False == isFound):
        print_error('\t[ERROR] Function group %s is not found' % f_fgName)
        sys.exit(1)
    mytree.write(machineManifestFile, encoding="UTF-8", method="xml", xml_declaration=True)
    print('[remove_fg] EXIT')

#######################################################################################################
def remove_fg_state(f_fgName):
    print('[remove_fg_state] ENTER')
    print('\tRemoving function group states')
    isFound = False

    if f_fgName == '':
        print_error('\t[ERROR]Function group is invalid' )
        sys.exit(1)
    mytree = ET.parse(machineStateFile)
    myroot = mytree.getroot()
    for child in myroot.findall(".//{%s}ELEMENTS" % xmlns):
        # print(child.tag, child.attrib)
        for subchild in child.findall(".//{%s}MODE-DECLARATION-GROUP" % xmlns):
            if (f_fgName == subchild.find(".//{%s}SHORT-NAME"  % xmlns).text):
                child.remove(subchild)
                isFound = True
    if (False == isFound):
        print_error('\t[ERROR] Function group %s is not found' % f_fgName)
        sys.exit(1)
    mytree.write(machineStateFile, encoding="UTF-8", method="xml", xml_declaration=True)
    print('[remove_fg_state] EXIT')

#######################################################################################################
def remove_swcl(f_swcl):
    print('[remove_swcl] ENTER')
    print('\tRemoving Software Cluser...')
    isFound = False
    if f_swcl == '':
        print_error('\t[ERROR]SWCL name is invalid' )
        sys.exit(1)
    mytree = ET.parse(swClusterFile)
    myroot = mytree.getroot()
    for child in myroot.findall(".//{%s}ELEMENTS" % xmlns):
        # print(child.tag, child.attrib)
        for subchild in child.findall(".//{%s}SOFTWARE-CLUSTER" % xmlns):
            if (f_swcl == subchild.find(".//{%s}SHORT-NAME"  % xmlns).text):
                child.remove(subchild)
                isFound = True
    if (False == isFound):
        print_error('\t[ERROR] SWCL %s is not found' % f_swcl)
        sys.exit(1)
    mytree.write(swClusterFile, encoding="UTF-8", method="xml", xml_declaration=True)
    print(f'\tSoftware Cluser {f_swcl} has been removed')
    print('[remove_swcl] EXIT')

#######################################################################################################
def rename_swcl(f_swclOld, f_swclNew):
    print('[rename_swcl] ENTER')
    print('\tRenaming Software Cluser...')
    isFound = False
    if f_swclOld == '' or f_swclNew == '':
        print_error('\t[ERROR]SWCL name is invalid' )
        sys.exit(1)
    mytree = ET.parse(swClusterFile)
    myroot = mytree.getroot()
    for child in myroot.findall(".//{%s}ELEMENTS" % xmlns):
        # print(child.tag, child.attrib)
        for subchild in child.findall(".//{%s}SOFTWARE-CLUSTER" % xmlns):
            if (f_swclOld == subchild.find(".//{%s}SHORT-NAME"  % xmlns).text):
                subchild.find(".//{%s}SHORT-NAME"  % xmlns).text = f_swclNew
                isFound = True
    if (False == isFound):
        print_error('\t[ERROR] SWCL %s is not found' % f_swclOld)
        sys.exit(1)
    mytree.write(swClusterFile, encoding="UTF-8", method="xml", xml_declaration=True)
    print(f'\tSoftware Cluser {f_swclOld} has changed to {f_swclNew}')
    print('[rename_swcl] EXIT')

#######################################################################################################
def assign_process(f_processName, f_fgName, f_fgState):
    print('[assign_process] ENTER')
    print('\tAssigning process to function group')
    targetExeManifestFile = ''

    if f_processName == '':
        print_error('\t[ERROR]Process name is invalid' )
        sys.exit(1)
    if f_fgName == '':
        print_error('\t[ERROR]Function group is invalid' )
        sys.exit(1)
    if f_fgState == '':
        print_error('\t[ERROR]Function group state is invalid' )
        sys.exit(1)
    # Search for exist process
    for searchExeManifestFile in glob.glob(os.path.join(exeManifestPath, '*.arxml')):
        with open(searchExeManifestFile, 'r') as f:
            text = f.read()
            if '<SHORT-NAME>%s</SHORT-NAME>' % f_processName in text:
                targetExeManifestFile = searchExeManifestFile
    if targetExeManifestFile == '':
        print_error('\t[ERROR]' + f_processName + ' is not found in Execution Manifest')
        sys.exit(1)
    else:
        print('\tTargeted execution manifest file: ' + targetExeManifestFile)
        mytree = ET.parse(targetExeManifestFile)
        myroot = mytree.getroot()
        for child in myroot.findall(".//{%s}STATE-DEPENDENT-STARTUP-CONFIGS" % xmlns):
            # print(child.tag, child.attrib)
            for subchild in child.findall(".//{%s}FUNCTION-GROUP-STATE-IREFS" % xmlns):
                if False == assignedProcessAppend:
                    # Remove old function group assignment if exist
                    for assignedFG in subchild.getchildren():
                        # print(assignedFG.tag, assignedFG.attrib)
                        print("\tRemove old function group assignment")
                        subchild.remove(assignedFG)
                print("\tAssign a new function group state")
                subchild.append(ET.fromstring(assignFG2ProcessTmpl.format(FG = f_fgName, State = f_fgState)))
        mytree.write(targetExeManifestFile, encoding="UTF-8", method="xml", xml_declaration=True)
    print('[assign_process] EXIT')

#######################################################################################################
def remove_assign_process(f_fgName):
    print('[remove_assign_process] ENTER')
    print('\tRemoving assigned function group from processes')

    if f_fgName == '':
        print_error('\t[ERROR]Function group is invalid' )
        sys.exit(1)

    # Search for exist process
    for searchExeManifestFile in glob.glob(os.path.join(exeManifestPath, '*.arxml')):
        with open(searchExeManifestFile, 'r') as f:
            text = f.read()
            if fgInExecutionManifestTemplate.format(FG = f_fgName) in text:
                print('\tTargeted execution manifest file: ' + searchExeManifestFile)
                mytree = ET.parse(searchExeManifestFile)
                myroot = mytree.getroot()
                for child in myroot.findall(".//{%s}STATE-DEPENDENT-STARTUP-CONFIGS" % xmlns):
                    # print(child.tag, child.attrib)
                    for subchild in child.findall(".//{%s}FUNCTION-GROUP-STATE-IREFS" % xmlns):
                            for assignedFG in subchild.getchildren():
                                assignedFGState = assignedFG.find(".//{%s}TARGET-MODE-DECLARATION-REF" % xmlns)
                                if assignedFGState is not None and f_fgName in assignedFGState.text:
                                    subchild.remove(assignedFG)
                                    print("\tRemoved function group %s assignment" % f_fgName)
                mytree.write(searchExeManifestFile, encoding="UTF-8", method="xml", xml_declaration=True)
    print('[remove_assign_process] EXIT')

#######################################################################################################
def generate_ecucfg():
    print('[generate_ecucfg] ENTER')
    print('\tGenerating Ecucfg files... Please wait!!!')
    command = 'vrte_fs -v -b {arxml_dir} -fp "**.arxml" ecucfg -o {ecucfg_dir}'.format(arxml_dir = updatedArxmlPath, ecucfg_dir = outputEcucfgPath)
    result = os.system(command + ' >/dev/null 2>&1')
    if(result != 0):
        print_error('\t%s returned value: %s' %(result,command))
        print_error('[ERROR] Generate ecucfg files failed')
        sys.exit(1)
    print('\tGenerated successfully!!!')
    print('[generate_ecucfg] EXIT')

#######################################################################################################
def handle_feature(f_feature):
    if f_feature == Features.ADD_FG:
        add_fg(addFg)
        add_fg_state(addFg, addFgStates)
        # Generate Ecucfg files
        generate_ecucfg()
        return None
    if f_feature == Features.ASSIGN_FG:
        assign_process(assignedProcessName, assignedProcessFG, assignedProcessFgState)
        # Generate Ecucfg files
        generate_ecucfg()
        return None
    elif f_feature == Features.REMOVE_FG:
        remove_fg(removeFg)
        remove_fg_state(removeFg)
        remove_assign_process(removeFg)
        # Generate Ecucfg files
        generate_ecucfg()
        return None
    elif f_feature == Features.ADD_SWCL:
        add_swcl(newSWCL)
        # Generate Ecucfg files
        generate_ecucfg()
        return None
    elif f_feature == Features.REMOVE_SWCL:
        remove_swcl(swcl2Remove)
        # Generate Ecucfg files
        generate_ecucfg()
        return None
    elif f_feature == Features.RENAME_SWCL:
        rename_swcl(oldSWCLName, newSWCLName)
        # Generate Ecucfg files
        generate_ecucfg()
        return None
    else:
        print ('!!!There is no action required!!!!')
        return None

#######################################################################################################
##########################################################
#############################
if __name__ == '__main__':
    # Get argument from user
    parse_arguments(sys.argv[1:])
    # Copy original ARXML configuration to tests/VRTE_QT/config workspace
    init_config_workspace()
    # Process request actions
    handle_feature(choosedFeature)

print('!!! DONE !!!')
print('***************************************************************************')
