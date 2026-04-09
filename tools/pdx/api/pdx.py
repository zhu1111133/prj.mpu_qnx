import checksum
from parse_xml import parseXml
import zipfile
import os
import sys

class pdx:
    def __init__(self):
        pass

    def generate(self, configValuePathFile, odxFilePath, indexXmlFile, odxXmlFile):
        print(f"Generating PDX files from {odxFilePath} using config {configValuePathFile}")

        #find the OTA package file with the .zip extension from the odxFilePath
        ota_zip_path = self.findOtaPackage(odxFilePath)

        # calculate sha256 checksum of the ota_zip_path
        checksumValue = checksum.sha256(ota_zip_path)
        print(f"SHA256 Checksum: {checksumValue}")

        # get sizes of files in the zip
        total_uncomp, total_comp = self.getZipSizes(ota_zip_path)

        # parse the xml configuration file
        configData = parseXml(configValuePathFile, checksumValue, total_comp, total_uncomp, odxFilePath)
        configData.getObjectInstance().parseIndexFile(indexXmlFile)
        configData.getObjectInstance().parseOdxFile(odxXmlFile)

    def findOtaPackage(self, odxFilePath):
        # Implementation for finding OTA package
        try:
            entries = os.listdir(odxFilePath)
        except FileNotFoundError:
            raise FileNotFoundError(f"Input path not found: {odxFilePath}")
        except NotADirectoryError:
            raise NotADirectoryError(f"Input path is not a directory: {odxFilePath}")

        zip_files = [
            os.path.join(odxFilePath, name)
            for name in entries
            if name.lower().endswith(".zip") and os.path.isfile(os.path.join(odxFilePath, name))
        ]

        if not zip_files:
            raise FileNotFoundError(f"No .zip OTA package found in: {odxFilePath}")
        if len(zip_files) > 1:
            raise RuntimeError(
                "Multiple .zip files found; expecting exactly one:\n" + "\n".join(zip_files)
            )

        ota_zip_path = zip_files[0]
        print(f"OTA package: {ota_zip_path}")

        return ota_zip_path
    
    def getZipSizes(self, zip_path):
        # total_uncomp, total_comp = 0, 0

        # Get sizes of files in the zip
        # with zipfile.ZipFile(zip_path) as z:
        #     for info in z.infolist():
        #         if info.is_dir():
        #             continue
        #         # print(f"{info.filename}: uncompressed={info.file_size} bytes, compressed={info.compress_size} bytes")
        #     total_uncomp = sum(i.file_size for i in z.infolist() if not i.is_dir())
        #     # total_comp = sum(i.compress_size for i in z.infolist() if not i.is_dir())
        #     print(f"TOTAL: uncompressed={total_uncomp} bytes, compressed={total_comp} bytes")

        # customer requires to export the compressed size on window
        total_comp_explorer = os.path.getsize(zip_path)

        return total_comp_explorer, total_comp_explorer
    
if __name__ == "__main__":
    if len(sys.argv) != 5:
        print("Usage: pdx.py <configValuePathFile> <odxFilePath> <indexXmlFile> <odxXmlFile>")
        sys.exit(1)

    configValuePathFile = sys.argv[1]
    odxFilePath = sys.argv[2]
    indexXmlFile = sys.argv[3]
    odxXmlFile = sys.argv[4]

    pdx_generator = pdx()
    pdx_generator.generate(configValuePathFile, odxFilePath, indexXmlFile, odxXmlFile)

