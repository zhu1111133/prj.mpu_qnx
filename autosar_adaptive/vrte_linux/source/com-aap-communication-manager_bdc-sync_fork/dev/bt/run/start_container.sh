#!/usr/bin/env bash
set -euxo pipefail

SCRIPT_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )
# shellcheck source=./container_settings.sh
source "${SCRIPT_DIR}"/container_settings.sh

_() {  
	"${SCRIPT_DIR}"/stop_container.sh
}
trap _ ERR

docker run \
    -it \
    --rm \
    --name bt \
    --privileged \
    -d \
    -e HTTP_PROXY \
    -e HTTPS_PROXY \
    -e http_proxy \
    -e https_proxy \
    -v "$(pwd)"/requirements.txt:/requirements.txt \
    -v "$(pwd)":/workspace \
    -v /dev/kvm:/dev/kvm \
    -p 31337:31337 \
    "${image_name}"

uid=$(id -u)
user="$USER"
docker exec "${container_name}" useradd -m -u "${uid}" "${user}"
netrc=".netrc"
src_netrc_path=~/${netrc}
cp "${src_netrc_path}" _bt
dst_netrc_path="/home/${user}/${netrc}"

docker exec -w /workspace/_bt -it --user "${user}" "${container_name}" cp "${netrc}" "${dst_netrc_path}"

docker exec -w /workspace/_bt -it --user "${user}" "${container_name}" pip3 install -r /requirements.txt \
    --index-url https://pkgs.dev.azure.com/bosch-denso-common/_packaging/python-common/pypi/simple \
    --extra-index-url https://pkgs.dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_packaging/python/pypi/simple/

ssh_config="ssh_config"
src_ssh_config="$(pwd)/dev/${ssh_config}"
cp "${src_ssh_config}" _bt
docker exec -t --user "${user}" "${container_name}" mkdir -p "/home/${user}/.ssh/"
docker exec -w /workspace/_bt -it --user "${user}" "${container_name}" cp "${ssh_config}" "/home/${user}/.ssh/config"
