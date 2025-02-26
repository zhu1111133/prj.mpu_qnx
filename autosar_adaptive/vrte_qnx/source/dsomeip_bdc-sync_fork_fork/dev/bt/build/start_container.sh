#!/usr/bin/env bash
set -euxo pipefail

SCRIPT_DIR=$( cd -- "$( dirname -- "${BASH_SOURCE[0]}" )" &> /dev/null && pwd )
# shellcheck source=./container_settings.sh
source "${SCRIPT_DIR}"/container_settings.sh

_() {  
  "${SCRIPT_DIR}"/stop_container.sh
}
trap _ ERR

set +u
REUSE_CONAN_CACHE="${REUSE_CONAN_CACHE:-true}" # host prerequisite
set -u

if [ "${REUSE_CONAN_CACHE}" = true ]
then
  echo "Reusing the hosts Conan dir: ~/.conan"
fi

VRTE_FS_CACHE_DIR="$(realpath ~/.vrte_fs_cache)"
mkdir -p "${VRTE_FS_CACHE_DIR}"
CCACHE_DIR="$(realpath ~/.ccache)" 
mkdir -p "${CCACHE_DIR}"

BUILD_CONTAINER_RUN_ARGS=(
  -it
  --rm
  --name "${container_name}"
  -d
  -v "${VRTE_FS_CACHE_DIR}":"${VRTE_FS_CACHE_DIR}"
  -v "${CCACHE_DIR}":"${CCACHE_DIR}"
  -v "$(pwd)"/requirements.txt:/requirements.txt
  -v "$(pwd)":"${DOCKER_WS_PATH}"
  -v ~/cov-analysis-linux64-2023.3.0:/cov-analysis-linux64-2023.3.0
  -e USER
  -e USERNAME
  -e PIP_INDEX_URL
  -e PIP_EXTRA_INDEX_URL
  -e BT_BUILD_DOCKER_IMAGE
  -e HTTP_PROXY
  -e HTTPS_PROXY
  -e http_proxy
  -e https_proxy
  -e AI_LICENSE
  -e LM_LICENSE_FILE
  -e CONAN_LOGIN_USERNAME # host prerequisite
  -e CONAN_PASSWORD # host prerequisite
  -e LM_LICENSE_FILE # host prerequisite
  -e QNXLM_LICENSE_FILE # host prerequisite
  -e CMAKE_CXX_COMPILER_LAUNCHER=ccache
  -e VRTE_FS_CACHE_DIR="${VRTE_FS_CACHE_DIR}"
)

if [ "${REUSE_CONAN_CACHE}" = true ]
then
  docker run \
    "${BUILD_CONTAINER_RUN_ARGS[@]}" \
    -v ~/.conan:/home/"${user}"/.conan \
    "${image_name}"
else
  docker run \
    "${BUILD_CONTAINER_RUN_ARGS[@]}" \
    "${image_name}"
fi # REUSE_CONAN_CACHE

uid="$(id -u)"
gid="$(id -g)"
group="${user}"

docker exec "${container_name}" groupadd -g "${gid}" "${user}"
docker exec "${container_name}" useradd -m -u "${uid}" -g "${gid}" "${user}"
docker exec "${container_name}" apt-get update
docker exec "${container_name}" apt --fix-broken install -y
docker exec "${container_name}" apt-get install -y curl
docker exec "${container_name}" apt-get install -y --no-install-recommends libegl1

if [ "${REUSE_CONAN_CACHE}" = true ]
then
  # As directory had already been created by sharing the conan cache, we adjust the rights and copy default content.
  docker exec "${container_name}" cp -r /etc/skel/. /home/"${user}"/
  docker exec "${container_name}" chown -R "${user}":"${group}" /home/"${user}"
fi # REUSE_CONAN_CACHE

IN_DOCKER="docker exec -w "${DOCKER_WS_PATH}" -it --user ${user} ${container_name}"

# Copy host prerequisites to container.
# Could be mounted, but safer to copy these to prevent data loss.

copy_to_container() { # src, dst
  src="$1"
  dst="$2"
  docker cp "${src}" "${container_name}":"${dst}"
}

netrc=".netrc"
src_path=~/${netrc} # host prerequisite
dst_path="/home/${user}/${netrc}"
copy_to_container "$src_path" "$dst_path"

gitconfig=".gitconfig"
src_path=~/${gitconfig} # host prerequisite
dst_path="/home/${user}/${gitconfig}"
copy_to_container "$src_path" "$dst_path"

git_credentials=".git-credentials"
src_path=~/${git_credentials} # host prerequisite
dst_path="/home/${user}/${git_credentials}"
copy_to_container "$src_path" "$dst_path"

# QNX license
tar -C ~ -cvf /tmp/qnx.tar .qnx # host prerequisite ~/.qnx
copy_to_container /tmp/qnx.tar "/home/${user}/qnx.tar"
$IN_DOCKER tar -C "/home/${user}" -xvf "/home/${user}/qnx.tar"

# End host prerequisites

if [ "${REUSE_CONAN_CACHE}" != true ]
then
  $IN_DOCKER conan config install ${CONAN_CONFIG_REPO} --type git --args "-b ${CONAN_CONFIG_REPO_BRANCH}"
fi # REUSE_CONAN_CACHE

$IN_DOCKER pip3 install -r /requirements.txt \
  --index-url "${pip_index_url}" \
  --extra-index-url "${pip_extra_index_url}"

$IN_DOCKER bash -c "echo \"export PATH=/home/${user}/.local/bin\"':$PATH' >> /home/${user}/.bashrc"
