@echo off

"C:\Program Files (x86)\WINSCP\WinSCP.com" ^
  /command ^
    "option batch continue" ^
    "option confirm off" ^
    "open %1 -hostkey=* -rawsettings FSProtocol=2 ConsiderDST=0 ProxyMethod=2 ProxyHost=""sftp-v-proxy.szh.internet.bosch.com"" ProxyPort=1080 ProxyUsername=""zme2szh_ftp"" ProxyPassword=""zme2szh%%21%%40"" " ^
    "lcd %2" ^
    "mkdir %3" ^
	"put %4 %3" ^
    "option batch abort" ^
    "exit"

set WINSCP_RESULT=%ERRORLEVEL%
if %WINSCP_RESULT% equ 0 (
  echo Success
) else (
  echo Error
)

exit /b %WINSCP_RESULT%


