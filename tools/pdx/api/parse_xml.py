from xml.etree import ElementTree
import sys
from datetime import datetime

configValuePathFile = sys.argv[1]

class CommentedTreeBuilder ( ElementTree.TreeBuilder ):
    def __init__(self):
        super().__init__()
    
    def comment(self, data):
        self.start(ElementTree.Comment, {})
        self.data(data)
        self.end(ElementTree.Comment)
        
class parseXml_Nissan:
    def __init__ ( self, configValuePathFile, otaPackageChecksum, otaPackageCompressedSize, otaPackageUncompressedSize, odxFilePath ):
        self.odxFilePath = odxFilePath
        
        # Read configuration values from text file
        lines = open(configValuePathFile).read().split("\n")
        self.OTA_PACKAGE_NAME = (lines[2].replace('OTA_PACKAGE_NAME=', '')).replace('.zip','.bin')
        self.OTA_PACKAGE_BLOCK= lines[3].replace('OTA_PACKAGE_BLOCK=', '')
        self.OTA_PACKAGE_START_ADDRESS= lines[4].replace('OTA_PACKAGE_START_ADDRESS=', '')
        self.DID_F012_OperationalReference = lines[5].replace('DID_F012_OperationalReference=', '')
        self.DID_F191_VehicleManufacturerECUHardwareNumber = lines[6].replace('DID_F191_VehicleManufacturerECUHardwareNumber=', '')
        self.DID_F194_SystemSupplierECUSoftwareNumber = lines[7].replace('DID_F194_SystemSupplierECUSoftwareNumber=', '')
        self.DID_F195_SystemSupplierECUSoftwareVersionNumber = lines[8].replace('DID_F195_SystemSupplierECUSoftwareVersionNumber=', '')

        # read values from input
        self.otaPackageChecksum = otaPackageChecksum
        self.otaPackageCompressedSize = otaPackageCompressedSize
        self.otaPackageUncompressedSize = otaPackageUncompressedSize

        self.ODX_NAME = self.DID_F191_VehicleManufacturerECUHardwareNumber + '.odx-f'

    def parseIndexFile ( self, xmlFileName ):
        # load and parse index.xml file
        with open(xmlFileName, 'rt') as f:
            parser = ElementTree.XMLParser(target=CommentedTreeBuilder())
            tree = ElementTree.parse(f, parser=parser)
        # get root element
        root = tree.getroot()
        # initialize count
        count = 0

        # modify SHORT-NAME element
        for child in root.iter('SHORT-NAME'):
            child.text = str(self.DID_F012_OperationalReference)
            break 

        # modify ODX_NAME and OTA_PACKAGE_NAME elements
        for child in root:
            for child1 in child:
                for child2 in child1:
                    for child3 in child2:
                        if count == 0:
                            child3.text = str(self.ODX_NAME)
                            count = count+1
                        elif count == 1:
                            child3.text = str(self.OTA_PACKAGE_NAME)
                            count = count+1
                            break

        # write back to index.xml file
        tree.write(xmlFileName, encoding='utf-8', xml_declaration=True, method="xml")

        # close file
        f.close()

    def parseOdxFile ( self, xmlFileName ):
        # read xml file
        with open(xmlFileName, 'rt') as f:
            parser = ElementTree.XMLParser(target=CommentedTreeBuilder())
            tree = ElementTree.parse(f, parser=parser)

        # get root element
        root = tree.getroot()
        count = 0

        # Update SHORT-NAME of ODX file 
        for child in root.iter('SHORT-NAME'):            
            if count == 1 :
                child.text = str(self.DID_F012_OperationalReference)
                break
            count = count + 1
        # reset count
        count = 0
        
        # Update relevant fields in ODX file
        # update IDENT-VALUE fields
        for child in root:
            for child1 in child.iter('IDENT-VALUE'):
                if count == 0:
                    child1.text = str(self.DID_F191_VehicleManufacturerECUHardwareNumber)
                    count = count+1
                elif count == 1:
                    child1.text = str(self.DID_F194_SystemSupplierECUSoftwareNumber)
                    count = count + 1
                elif count == 2:
                    child1.text = str(self.DID_F195_SystemSupplierECUSoftwareVersionNumber)
                    count = count + 1
                else:
                    child1.text = str(self.otaPackageChecksum)
                    break
        # reset count
        count=0

        # Update SOURCE-START-ADDRESS fields
        for child in root.iter('SOURCE-START-ADDRESS'):
            child.text = str(self.OTA_PACKAGE_START_ADDRESS)
            break

        # Update COMPRESSED-SIZE fields
        for child in root.iter('COMPRESSED-SIZE'):
            child.text = str(self.otaPackageCompressedSize)
            break

        # Update UNCOMPRESSED-SIZE fields
        for child in root.iter('UNCOMPRESSED-SIZE'):
            child.text = str(self.otaPackageUncompressedSize)
            break

        # Update DATAFILE fields
        for child in root.iter('DATAFILE'):
                child.text = str(self.OTA_PACKAGE_NAME)

        # Update LOGICAL-BLOCK-INDEX fields
        for child in root.iter('LOGICAL-BLOCK-INDEX'):
                child.text = str(self.OTA_PACKAGE_BLOCK)

        # write back to ODX file
        odxFileName = self.odxFilePath + '/' + self.DID_F191_VehicleManufacturerECUHardwareNumber + '.odx-f'
        tree.write(odxFileName, encoding='utf-8', xml_declaration=True, method="xml")
        f.close()

class parseXml_DFL:
    def __init__ ( self, configValuePathFile, otaPackageChecksum, otaPackageCompressedSize, otaPackageUncompressedSize, odxFilePath ):
        self.odxFilePath = odxFilePath
        
        # Read configuration values from text file
        lines = open(configValuePathFile).read().split("\n")
        self.OTA_PACKAGE_NAME = (lines[2].replace('OTA_PACKAGE_NAME=', '')).replace('.zip','.bin')
        self.OTA_PACKAGE_BLOCK= lines[3].replace('OTA_PACKAGE_BLOCK=', '')
        self.OTA_PACKAGE_START_ADDRESS= lines[4].replace('OTA_PACKAGE_START_ADDRESS=', '')
        self.DID_F012_OperationalReference = lines[5].replace('DID_F012_OperationalReference=', '')
        self.DID_F191_VehicleManufacturerECUHardwareNumber = lines[6].replace('DID_F191_VehicleManufacturerECUHardwareNumber=', '')

        # read values from input
        self.otaPackageChecksum = otaPackageChecksum
        self.otaPackageCompressedSize = otaPackageCompressedSize
        self.otaPackageUncompressedSize = otaPackageUncompressedSize

        self.ODX_NAME = self.DID_F191_VehicleManufacturerECUHardwareNumber + '.odx-f'

    def parseIndexFile ( self, xmlFileName ):
        # load and parse index.xml file
        with open(xmlFileName, 'rt') as f:
            parser = ElementTree.XMLParser(target=CommentedTreeBuilder())
            tree = ElementTree.parse(f, parser=parser)
        # get root element
        root = tree.getroot()
        # initialize count
        count = 0

        # update datetime
        timestamp = datetime.now().strftime("%Y-%m-%dT%H:%M:%S")
        for child in root.iter('DATE'):
            child.text = str(timestamp)
            break
        
        # update the SHORT-NAME
        for child in root.iter('SHORT-NAME'):
            if count == 2:
                child.text = str("ODX_Data\\"+ self.OTA_PACKAGE_NAME)
                break
            count = count + 1
        #reset count
        count = 0

        # update the ODX Name and OTA package
        for child in root.iter('FILE'):
            if count == 0:
                child.text = str("ODX_Data\\" + self.ODX_NAME)
                count = count + 1
            elif count == 1:
                child.text = str("ODX_Data\\"+ self.OTA_PACKAGE_NAME)
                break

        # write back to index.xml file
        tree.write(xmlFileName, encoding='utf-8', xml_declaration=True, method="xml")

        # close file
        f.close()

    def parseOdxFile ( self, xmlFileName ):
        # read xml file
        with open(xmlFileName, 'rt') as f:
            parser = ElementTree.XMLParser(target=CommentedTreeBuilder())
            tree = ElementTree.parse(f, parser=parser)

        # get root element
        root = tree.getroot()
        count = 0
        
        # Update relevant fields in ODX file
        # update IDENT-VALUE fields
        for child in root:
            for child1 in child.iter('IDENT-VALUE'):
                if count == 0:
                    child1.text = str(self.DID_F191_VehicleManufacturerECUHardwareNumber)
                    count = count+1
                else:
                    child1.text = str(self.otaPackageChecksum)
                    break
        # reset count
        count=0

        # Update SOURCE-START-ADDRESS fields
        for child in root.iter('SOURCE-START-ADDRESS'):
            child.text = str(self.OTA_PACKAGE_START_ADDRESS)
            break

        # Update COMPRESSED-SIZE fields
        for child in root.iter('COMPRESSED-SIZE'):
            child.text = str(self.otaPackageCompressedSize)
            break

        # # Update UNCOMPRESSED-SIZE fields
        # for child in root.iter('UNCOMPRESSED-SIZE'):
        #     child.text = str(self.otaPackageUncompressedSize)
        #     break

        # Update UNCOMPRESSED-SIZE fields
        for child in root.iter('UNCOMPRESSED-SIZE'):
            child.text = str(self.otaPackageCompressedSize)
            break

        # Update DATAFILE fields
        for child in root.iter('DATAFILE'):
                child.text = str(self.OTA_PACKAGE_NAME)

        # Update LOGICAL-BLOCK-INDEX fields
        for child in root.iter('LOGICAL-BLOCK-INDEX'):
                child.text = str(self.OTA_PACKAGE_BLOCK)

        # write back to ODX file
        odxFileName = self.odxFilePath + '/' + self.DID_F191_VehicleManufacturerECUHardwareNumber + '.odx-f'
        tree.write(odxFileName, encoding='utf-8', xml_declaration=True, method="xml")
        f.close()

class parseXml:
    def __init__ ( self, configValuePathFile, otaPackageChecksum, otaPackageCompressedSize, otaPackageUncompressedSize, odxFilePath ):
        self.odxFilePath = odxFilePath
        
        # Read configuration values from text file
        lines = open(configValuePathFile).read().split("\n")
        self.OTA_PACKAGE_NAME = lines[0].replace('PDX_FORMAT=', '')
        if self.OTA_PACKAGE_NAME == "DFL":
            self.parseXmlObject = parseXml_DFL(configValuePathFile, otaPackageChecksum, otaPackageCompressedSize, otaPackageUncompressedSize, odxFilePath)
        else:
            self.parseXmlObject = parseXml_Nissan(configValuePathFile, otaPackageChecksum, otaPackageCompressedSize, otaPackageUncompressedSize, odxFilePath)
        

    def getObjectInstance(self):
        return self.parseXmlObject
