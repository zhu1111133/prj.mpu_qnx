import os
import sys
import time
import shutil
import paramiko
import xml.etree.ElementTree as ET 

#TARGET_PATH = "Z:\\VCUP_TEST" #"U:\\toTest"
TARGET_IP_VM = "192.168.150.128"
#TARGET_IP_VCUP = "192.168.111.20"
RESULTS_LOCATION = os.path.join(os.path.dirname(sys.argv[0]), "Results")
XML_CONFIG_FILE = "testDataConfig.xml"
XML_CONFIG_FILE_PATH = os.path.join(os.path.dirname(sys.argv[0]), XML_CONFIG_FILE)

def ReadRemoteSystemPath(xmlConfigFile):
	remoteSystemPath = ""
	tree = ET.parse(xmlConfigFile) 
	root = tree.getroot()
	for activity in root:
		if activity.tag == "RemoteSetup":
			remoteSystemPath = activity.find('RemoteSystemPath').text
		if remoteSystemPath == None:
			if not os.path.exists("_test_artifacts"):
				os.makedirs("_test_artifacts")
			remoteSystemPath = os.path.join(os.path.dirname(sys.argv[0]), "_test_artifacts")
		return remoteSystemPath
				
def ReadTargetIp(xmlConfigFile):
	targetIp = ""
	tree = ET.parse(xmlConfigFile) 
	root = tree.getroot()
	for activity in root:
		if activity.tag == "RemoteSetup":
			targetIp = activity.find('TargetIp').text
		return targetIp
	
	

def UpdateStatus(statusType):
	fd = open(os.path.join(os.path.dirname(sys.argv[0]) , "statusInfo.cfg"), "w")
	fd.write("<STATUS>\n")
	fd.write(statusType + "\n")
	fd.write("</STATUS>\n")
	fd.flush()
	fd.close()

def OpenSSH(targetIp, username, password):
	targetSSH = paramiko.SSHClient()
	targetSSH.set_missing_host_key_policy(paramiko.AutoAddPolicy())
	targetSSH.connect(hostname = targetIp, username = username, password = password)
	return targetSSH


def CreateCommandMap(xmlConfigFile):
	CommandList = []
	tree = ET.parse(xmlConfigFile) 
	root = tree.getroot()
	for activity in root:
		if activity.tag == "Run":
			for Command in activity:
				CommandList.append([Command.get('shell'), Command.text])
	return CommandList
	

def ExecuteCommandSequence(commandSequence):
	targetSSH = OpenSSH(ReadTargetIp(XML_CONFIG_FILE_PATH), "root", "root")
	#print(commandSequence)
	
	shellCmd = {}
	shellLogFileMap = {}
	for singleCommand in commandSequence:
		shell = singleCommand[0]
		if shell not in shellCmd:
			shellCmd[shell] = targetSSH.invoke_shell()
			shellLogFileMap[shell] = open(RESULTS_LOCATION + "\\" + shell + ".txt", "w")
		shellCmd[shell].send(singleCommand[1] + "\n")
		time.sleep(1)
		if shellCmd[shell].recv_ready():
			alldata = shellCmd[shell].recv(1024)
			while shellCmd[shell].recv_ready():
				alldata += shellCmd[shell].recv(1024)
			shellLogFileMap[shell].write(alldata.decode("ascii"))
	
	UpdateStatus("FINISHED")		
	
	for shellFile in shellLogFileMap:
		if shellCmd[shellFile].recv_ready():
			alldata = shellCmd[shellFile].recv(1024)
			while shellCmd[shellFile].recv_ready():
				alldata += shellCmd[shellFile].recv(1024)
			shellLogFileMap[shellFile].write(alldata.decode("ascii"))
		shellLogFileMap[shellFile].close()
		
		
def CopyToTarget(targettype, binaryMap):
	archPath = ""
	if targettype == "VM":
		targetIp = TARGET_IP_VM
		archPath = os.path.join(os.path.dirname(sys.argv[0], "_build_qnx_x86_64"))
	elif targettype == "VCUP":
		targetIp = ReadTargetIp(XML_CONFIG_FILE_PATH)
		archPath = os.path.join(os.path.dirname(sys.argv[0]), "_build_qnx_aarch64")

	targetSSH = OpenSSH(targetIp, "root", "root")
	for crypto_bin_file in binaryMap:
		sourcePath = os.path.join(archPath, crypto_bin_file)
		targetPath = binaryMap[crypto_bin_file][0] + "/" + crypto_bin_file
		targetSCP = targetSSH.open_sftp()
		print(sourcePath, targetPath)
		targetSCP.put(sourcePath, targetPath)
	targetSCP.close()
	targetSSH.close()


def CopyToRemote(srcPath, remotePath, binaryMap):
	for crypto_bin_file in binaryMap:
		for root, dirs, files in os.walk(srcPath):
			for file in files:
				if file == crypto_bin_file:
					file_to_copy = os.path.join(root, file)
					shutil.copyfile(file_to_copy, os.path.join(remotePath, file))
	
	

def CreateTargetFileMap(xmlConfigFile):
	binaryMap = {}
	tree = ET.parse(xmlConfigFile) 
	root = tree.getroot()
	for activity in root:
		if activity.tag == "Copy":
			for file in activity:
				sourceFile = file.find('Source').text
				destPath = file.find('Destination').text
				arch = file.get('arch')
				type = file.get('type')
				fileProperties = []
				fileProperties.append(destPath)
				fileProperties.append(arch)
				fileProperties.append(type)
				binaryMap[sourceFile] = fileProperties
	return binaryMap
	
	
def main():

	print("Executing the script in Python .....")
	print(os.path.join(os.path.dirname(sys.argv[0])))
	binaryMap = {}
	targetPath = ReadRemoteSystemPath(XML_CONFIG_FILE_PATH)
	binaryMap = CreateTargetFileMap(XML_CONFIG_FILE_PATH)
	if sys.argv[1] == "CopyToRemote":
		if "build_dir" in os.environ:
			srcPath = os.path.join(os.path.dirname(sys.argv[0]), os.environ['build_dir'])
			remotePath = os.path.join(targetPath, os.environ['build_dir'])
			if not os.path.exists(remotePath):
				os.makedirs(remotePath)
			CopyToRemote(srcPath, remotePath, binaryMap)
			shutil.copyfile(os.path.basename(__file__), os.path.join(targetPath, os.path.basename(__file__)))
			shutil.copyfile(XML_CONFIG_FILE, os.path.join(targetPath, XML_CONFIG_FILE))
						
		else:
			print(EnvironmentError)

	elif sys.argv[1] == "CopyToTarget":
		print("Copy to target")
		UpdateStatus("COPYING")
		CopyToTarget(sys.argv[2], binaryMap)
		CommandSeq = CreateCommandMap(XML_CONFIG_FILE_PATH)
		UpdateStatus("RUNNING")
		ExecuteCommandSequence(CommandSeq)
		UpdateStatus("DONE")

	else:	
		print("Invalid Argument. ")
	
if __name__ == "__main__":
    main()
	