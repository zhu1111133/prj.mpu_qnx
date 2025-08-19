set -Eeuo pipefail

SCRIPTDIR=$(dirname "$0")

echo "[INFO] Setup Credentials"

cat <<EOL > "${HOME}/.netrc"
machine github.boschdevcloud.com
login ${LOGIN_USER}
password ${GITHUB_TOKEN}
machine artifactory-02.boschdevcloud.com
login ${LOGIN_USER}@bosch.com
password ${ARTIFACTORY02_BDC_TOKEN}
EOL

# Some tools complain about too open permissions
chmod 600 "${HOME}/.netrc"

echo "[INFO] Success :)"