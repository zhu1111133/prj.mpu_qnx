set CURRENT_FILE_DIR=%~dp0

python %CURRENT_FILE_DIR%\\fix_eol.py %* || exit /b
