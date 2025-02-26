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

BUILD_CONTAINER_RUN_ARGS=(
	-it
	--rm
	--name "${container_name}"
    -d
	-v "$(pwd)"/requirements.txt:/requirements.txt
	-v "$(pwd)":/_ws
	-e CONAN_LOGIN_USERNAME # host prerequisite
	-e CONAN_PASSWORD # host prerequisite
	-e LM_LICENSE_FILE # host prerequisite
	-e QNXLM_LICENSE_FILE # host prerequisite
	-e AI_LICENSE # host prerequisite for running Astree SCA
)

if [ "${REUSE_CONAN_CACHE}" = true ]
then
	docker run \
		"${BUILD_CONTAINER_RUN_ARGS[@]}" \
		-v ~/.conan:/home/"${user}"/.conan \
		${image_name}
else
	docker run \
		"${BUILD_CONTAINER_RUN_ARGS[@]}" \
		${image_name}
fi # REUSE_CONAN_CACHE

uid="$(id -u)"
gid="$(id -g)"
group="${user}"

docker exec "${container_name}" groupadd -g "${gid}" "${user}"
docker exec "${container_name}" useradd -m -u "${uid}" -g "${gid}" "${user}"

if [ "${REUSE_CONAN_CACHE}" = true ]
then
	# As directory had already been created by sharing the conan cache, we adjust the rights and copy default content.
	docker exec "${container_name}" cp -r /etc/skel/. /home/"${user}"/
	docker exec "${container_name}" chown -R "${user}":"${group}" /home/"${user}"
fi # REUSE_CONAN_CACHE

IN_DOCKER="docker exec -w /_ws -it --user ${user} ${container_name}"

# Copy host prerequisites to container.
# Could be mounted, but safer to copy these to prevent data loss.

copy_to_container() { # src, dst
	src="$1"
	dst="$2"
	cp "$src" .
	file_name=$(basename "$src")
	$IN_DOCKER cp "$file_name" "$dst"
	rm "$file_name"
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
	$IN_DOCKER conan config install https://bosch-denso-common@dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_git/conan-config --type git --args "-b develop-vrte"
fi # REUSE_CONAN_CACHE

$IN_DOCKER pip3 install -r /requirements.txt \
    --index-url https://pkgs.dev.azure.com/bosch-denso-common/_packaging/python-common/pypi/simple \
    --extra-index-url https://pkgs.dev.azure.com/bosch-denso-common/VRTE-Infrastructure/_packaging/python/pypi/simple/
