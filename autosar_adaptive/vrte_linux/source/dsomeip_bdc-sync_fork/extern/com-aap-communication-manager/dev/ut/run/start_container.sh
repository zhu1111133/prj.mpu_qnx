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
    --name "${container_name}" \
    --privileged \
    -d \
	-e HTTP_PROXY \
	-e HTTPS_PROXY \
	-e http_proxy \
	-e https_proxy \
    -v "$(pwd)"/requirements.txt:/requirements.txt \
    -v "$(pwd)":/_ws \
    -v /dev/kvm:/dev/kvm \
    "${image_name}"

uid="$(id -u)"

docker exec "${container_name}" useradd -m -u "${uid}" "${user}"

netrc=".netrc"
src_netrc_path=~/${netrc}
cp ${src_netrc_path} _ut
dst_netrc_path="/home/${user}/${netrc}"
docker exec -w /_ws/_ut -it --user "${user}" "${container_name}" cp "${netrc}" "${dst_netrc_path}"

docker exec -w /_ws/_ut -it --user "${user}" "${container_name}" pip3 install -r /requirements.txt \
    --index-url "${pip_index_url}" \
    --extra-index-url "${pip_extra_index_url}"
