$ErrorActionPreference="Stop"
python.exe -m venv ./venv
.\venv\Scripts\Activate.ps1
python.exe -m pip install pillow
python.exe -m pip install sphinxcontrib-plantuml
python.exe -m pip install sphinx-rtd-theme
python.exe -m pip install sphinxcontrib-confluencebuilder

python.exe -m pip install -r ./requirements.txt
