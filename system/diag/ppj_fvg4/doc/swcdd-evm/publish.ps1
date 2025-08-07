$ErrorActionPreference="Stop"
.\venv\Scripts\Activate.ps1

if ($($args.Count) -lt 2)
{
    echo "Usage: publish.ps1 DOCUPEDIA_ROOT DOCUPEDIA_TOKEN"
	echo "         DOCUPEDIA_ROOT: e.g. Inter+Node+Communication, if document shall be published in https://inside-docupedia.bosch.com/confluence/display/ESPHome/Inter+Node+Communication"
	echo "         DOCUPEDIA_TOKEN: your Personal Access Token from  https://inside-docupedia.bosch.com/confluence/plugins/personalaccesstokens/usertokens.action"

    exit(0)
}
$env:DOCUPEDIA_KEY="ESPHome"
$env:DOCUPEDIA_ROOT="$($args[0])"
$env:DOCUPEDIA_PAT="$($args[1])"

sphinx-build -E -a -b confluence source build