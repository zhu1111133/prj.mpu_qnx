#!/bin/bash
set -ex
IMAGE_TAG="xc-ct-cn-docker.rb-cmbinex-szh-p1.apac.bosch.com/platform-adcc/platform-adcc_osd7:latest"
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" >/dev/null 2>&1 && pwd)"
PROJ_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." >/dev/null 2>&1 && pwd)"

# Output the value of DOCK
echo "DOCK is set to: $DOCK"
USER_ID="$(id -u)"
USER_NAME="$(id -un)"
GROUP_ID="$(id -g)"
GROUP_NAME="$(id -gn)"
container_cmd="$1 $*"
# docker volume option
OPT_VOLUME=()
[[ -e "${HOME}/.ssh" ]] && OPT_VOLUME+=(-v "${HOME}/.ssh:/home/${USER_NAME}/.ssh")
[[ -e "${HOME}/.gitconfig" ]] && OPT_VOLUME+=(-v "${HOME}/.gitconfig:/home/${USER_NAME}/.gitconfig")
[[ -e "${HOME}/.gitconfig.d" ]] && OPT_VOLUME+=(-v "${HOME}/.gitconfig.d:/home/${USER_NAME}/.gitconfig.d")
[[ -e "${HOME}/.qnx" ]] && OPT_VOLUME+=(-v "${HOME}/.qnx:/home/${USER_NAME}/.qnx")
[[ -e "${HOME}/.flexlmrc" ]] && OPT_VOLUME+=(-v "${HOME}/.flexlmrc:/home/${USER_NAME}/.flexlmrc")
[[ -e "${SCRIPT_DIR}" ]] && OPT_VOLUME+=(-v "${SCRIPT_DIR}:${SCRIPT_DIR}")
[[ -e "${PROJ_DIR}" ]] && OPT_VOLUME+=(-v "${PROJ_DIR}:${PROJ_DIR}")

# docker env option
OPT_ENV=(
    --env "TERM=xterm-256color"
    --env "USER_ID=${USER_ID}"
    --env "USER_NAME=${USER_NAME}"
    --env "GROUP_ID=${GROUP_ID}"
    --env "GROUP_NAME=${GROUP_NAME}"
)
# detailed explanation of parameters
function help_msg()
{
    echo "Usage: build_docker.sh build.sh -v userdebug -P "
    echo "Available parameters:"
}

docker_flags=()
docker_flags+=(--cap-add=SYS_ADMIN --cap-add=MKNOD --cap-add=SYS_PTRACE)
docker_flags+=(--security-opt=apparmor:unconfined)
for d in /dev/loop*; do
    docker_flags+=(--device=$d)
done
docker_flags+=(--device-cgroup-rule='b 7:* rmw')
docker_flags+=(--device-cgroup-rule='b 259:* rmw')
docker_flags+=(-v /dev:/tmp/dev:ro)

function docker_image_check()
{   
    docker --version || {
        echo "docker not found! Please contact admin to install docker.io!"
        exit 1
    }
    if ! docker inspect ${IMAGE_TAG} &> /dev/null; then
        if ! docker pull ${IMAGE_TAG} &> /dev/null; then
            echo -e "Docker image: ${IMAGE_TAG} does not exist!"
            exit 1
        fi
        echo "Use local docker image \"${IMAGE_TAG}!\""
    fi   
}
#docker_image_check
docker run -it --rm "${docker_flags[@]}" --hostname "build_env_in_container" -u "${USER_ID}:${GROUP_ID}" -w "${SCRIPT_DIR}" "${OPT_ENV[@]}" "${OPT_VOLUME[@]}" "${IMAGE_TAG}" "$@"
