$ErrorActionPreference="Stop"

.\venv\Scripts\Activate.ps1

sphinx-build -b html source build

Invoke-Item ./build/index.html