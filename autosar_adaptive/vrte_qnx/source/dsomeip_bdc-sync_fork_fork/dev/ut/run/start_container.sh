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
  -e USER \
  -e USERNAME \
  -e PIP_INDEX_URL \
  -e PIP_EXTRA_INDEX_URL \
  -e BT_BUILD_DOCKER_IMAGE \
  -e HTTP_PROXY \
  -e HTTPS_PROXY \
  -e http_proxy \
  -e https_proxy \
  -v "$(pwd)"/requirements.txt:/requirements.txt \
  -v "$(pwd)":"${DOCKER_WS_PATH}" \
  -v $HOME/.conan/data:$HOME/.conan/data \
  -v /dev/kvm:/dev/kvm \
  "${image_name}"

uid="$(id -u)"
gid="$(id -g)"
group="${user}"

docker exec "${container_name}" groupadd -g "${gid}" "${user}"
docker exec "${container_name}" useradd -m -u "${uid}" -g "${gid}" "${user}"
docker exec "${container_name}" chown -R "${user}":"${group}" /home/"${user}"

group_id=$(getent group kvm | cut -d: -f3)
docker exec "${container_name}" addgroup kvm --gid $group_id
docker exec "${container_name}" usermod -aG kvm ${user}

IN_DOCKER="docker exec -w ${DOCKER_WS_PATH} -it --user ${user} ${container_name}"

netrc=".netrc"
src_netrc_path=~/${netrc}
dst_netrc_path="/home/${user}/${netrc}"

docker cp "${src_netrc_path}" "${container_name}":"${dst_netrc_path}"

${IN_DOCKER} pip3 install -r /requirements.txt \
  --index-url "${pip_index_url}" \
  --extra-index-url "${pip_extra_index_url}"

ssh_config="ssh_config"
src_ssh_config="$(pwd)/dev/${ssh_config}"
${IN_DOCKER} mkdir -p /home/"${user}"/.ssh
docker cp "${src_ssh_config}" "${container_name}":/home/"${user}"/.ssh/config
