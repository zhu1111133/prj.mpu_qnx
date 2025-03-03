import os

from utils import *


# script start
if __name__ == "__main__":
    scriptDir = os.path.dirname(os.path.realpath(__file__))
    outputDir = os.path.join(scriptDir, "tmp")
    os.makedirs(outputDir, exist_ok=True)
    
    # Split the rst files
    splitRstFile(
        "tools/sphinx_utils/AUTOSAR_SWS_CommunicationManagement_before_split.rstx",
        "tools/sphinx_utils/tmp",
        2,
        True
        )