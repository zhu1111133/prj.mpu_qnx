# copy the OTA_PACKAGE_NAME from the OTA_PACKAGE_PATH which is set in the input/config_values_XXX.txt file
projectVariant="$1"
pdxToolInputFolder="input"
pdxToolOutputFolder="output"
indexTemplateFileName="index"
#get the current working directory
currentWorkingDirectory=$(pwd)

# Require a variant
if [ -z "$projectVariant" ]; then
  echo "Usage: $0 <projectVariant> (e.g., L42P, PK2C)" >&2
  exit 2
fi

case "$projectVariant" in
  "L42P") configValuePathFile="cfg/config_values_DFL_L42P.txt" ;;
  "PK2C") configValuePathFile="cfg/config_values_DFL_PK2C.txt" ;;
esac

# extract OTA_PACKAGE_PATH, OTA_PACKAGE_NAME, OTA_PACKAGE_FULL_PATH and DID_F012_OperationalReference, PDX_FORMAT from the config values file
OTA_PACKAGE_PATH=$(grep -oP '(?<=^OTA_PACKAGE_PATH=).+' "$configValuePathFile")
OTA_PACKAGE_NAME=$(grep -oP '(?<=^OTA_PACKAGE_NAME=).+' "$configValuePathFile")
OTA_PACKAGE_FULL_PATH="$OTA_PACKAGE_PATH/$OTA_PACKAGE_NAME"
PDX_NAME=$(grep -oP '(?<=^DID_F012_OperationalReference=).+' "$configValuePathFile")
PDX_PROJECT_FORMAT=$(grep -oP '(?<=^PDX_FORMAT=).+' "$configValuePathFile")
#echo "$OTA_PACKAGE_FULL_PATH"

# copy the OTA package to the pdx tool input folder
# ensure destination exists

if ! mkdir -p "$pdxToolInputFolder"; then
  echo "Error: Cannot create destination folder: $pdxToolInputFolder" >&2
  exit 1
fi

# clean the input folder
echo "Cleaning input folder: $pdxToolInputFolder ..."
if ! rm -rf "$pdxToolInputFolder"/*; then
  echo "Error: Failed to clean input folder: $pdxToolInputFolder" >&2
  exit 1
fi
echo "Cleaned input folder: $pdxToolInputFolder"

#copy all the template files from template folder to the pdx tool input folder
case "$PDX_PROJECT_FORMAT" in
  "NISSAN") templateFilePath="template/nissan" ; odxFilePath="$pdxToolInputFolder" ; odxTemplateFileName="ECUHWNUM" ;;
  "DFL") templateFilePath="template/dfl" ; odxFilePath="$pdxToolInputFolder/ODX_Data" ; odxTemplateFileName="ECUname";
esac

echo "Copying template files to $pdxToolInputFolder ..."
set -- "$templateFilePath"/*
if [ -e "$1" ]; then
  if ! cp -r -- "$templateFilePath"/* "$pdxToolInputFolder"; then
    echo "Error: Failed to copy template files from $templateFilePath to $pdxToolInputFolder" >&2
    exit 1
  fi
  echo "Copied all template files from $templateFilePath to $pdxToolInputFolder"
else
  echo "Warning: No template files found in $templateFilePath" >&2
fi

# copy the OTA package to the pdx tool input folder (fail-fast)
echo "Copying OTA package to $odxFilePath ..."
if [ ! -f "$OTA_PACKAGE_FULL_PATH" ]; then
  echo "Error: OTA package not found: $OTA_PACKAGE_FULL_PATH" >&2
  exit 1
fi
if ! cp -- "$OTA_PACKAGE_FULL_PATH" "$odxFilePath/$OTA_PACKAGE_NAME"; then
  echo "Error: Failed to copy OTA package to $odxFilePath" >&2
  exit 1
fi
echo "Copied $OTA_PACKAGE_FULL_PATH to $odxFilePath"

# change the format odx-f to xml file
mv "$odxFilePath/$odxTemplateFileName.odx-f" "$odxFilePath/$odxTemplateFileName.xml"

# call the pdx generator tool
echo "Running pdx generator ..."
pdxGeneratorToolPath="api/pdx.py"
if ! python3 "$pdxGeneratorToolPath" "$configValuePathFile" "$odxFilePath" "$pdxToolInputFolder/$indexTemplateFileName.xml" "$odxFilePath/$odxTemplateFileName.xml"; then
  echo "Error: PDX generation failed" >&2
  exit 1
fi

# clean up the old xml of odf file in the input folder
rm "$odxFilePath/$odxTemplateFileName.xml"

# get the output pdx file name from config values file
outputPdxFileName=$(grep -oP '(?<=^DID_F012_OperationalReference=).+' "$configValuePathFile")

# ensure output folder exists
if ! mkdir -p "$pdxToolOutputFolder"; then
  echo "Error: Cannot create output folder: $pdxToolOutputFolder" >&2
  exit 1
fi
# clean the output folder
echo "Cleaning output folder: $pdxToolOutputFolder ..."
if ! rm -rf "$pdxToolOutputFolder"/*; then
  echo "Error: Failed to clean output folder: $pdxToolOutputFolder" >&2
  exit 1
fi
echo "Cleaned output folder: $pdxToolOutputFolder"

# change the ota package format file from .zip to .bin
cp "$odxFilePath/$OTA_PACKAGE_NAME" "$odxFilePath/${OTA_PACKAGE_NAME%.zip}.bin"

#clean up the old ota package .zip file
rm "$odxFilePath/$OTA_PACKAGE_NAME"

# zip the contents of the input folder
echo "Creating output PDX file: $pdxToolOutputFolder ..."
cd "$pdxToolInputFolder" || exit 1
if ! zip -r "$PDX_NAME.zip" ./*; then
  echo "Error: Failed to create output PDX file: $pdxToolOutputFolder" >&2
  exit 1
fi
# back to root folder
cd ..

# move and rename the zip file to output folder with .pdx extension
cp "$pdxToolInputFolder/$PDX_NAME.zip" "$pdxToolOutputFolder/$PDX_NAME.pdx"
# clean up the zip file from input folder
rm "$pdxToolInputFolder/$PDX_NAME.zip"

# notify success

echo "Created output PDX file: $PDX_NAME.pdx"
echo "PDX generation completed successfully. Output is in the '$currentWorkingDirectory/$pdxToolOutputFolder/' folder."

exit 0