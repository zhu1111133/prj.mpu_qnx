call ../../init_tools.bat
call tini -useEnv:cdg.de python=latest
:: Generate rst files for all folders unter pytest/QT
python dia_convert_to_rst.py ../pytest/QT/
