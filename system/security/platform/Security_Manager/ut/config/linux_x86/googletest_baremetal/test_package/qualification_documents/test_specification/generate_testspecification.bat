rem Generator Script for Doxygen
rem Output: HTML and XML files in "html" folder
call _install_TCC_doxygen.bat
set path=C:\TCC\Tools\doxygen\1.9.1_WIN64\bin;%path%
doxygen Doxyfile