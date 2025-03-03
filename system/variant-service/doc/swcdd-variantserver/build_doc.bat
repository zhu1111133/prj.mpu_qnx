
@ECHO OFF

REM PIP Installations
pip install pillow > nul 2>&1
pip install sphinxcontrib-plantuml > nul 2>&1
pip install sphinx-rtd-theme > nul 2>&1
pip install sphinxcontrib-confluencebuilder > nul 2>&1

REM Documentation Builder
sphinx-build -b html source build

REM -- Open html Documentation
start "" "file://%cd:\=/%/build/index.html" > nul 2>&1
