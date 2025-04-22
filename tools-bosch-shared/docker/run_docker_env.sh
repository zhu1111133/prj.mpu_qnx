#!/bin/bash
set -e
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" >/dev/null 2>&1 && pwd)"
echo $SCRIPT_DIR
IMAGE_TAG="artifactory-02.boschdevcloud.com/mpc4-docker-temp-local/prj-mpu_qnx:latest"
USER_ID="$(id -u)"
USER_NAME="$(id -un)"
GROUP_ID="$(id -g)"
GROUP_NAME="$(id -gn)"
container_cmd="build.sh $*"

if [ -n "$docker_container_name" ]; then
    echo "docker_container_name::::$docker_container_name"
else
    docker_container_name="${USER_NAME}_container_name_$(openssl rand -hex 3)" 
fi


# docker volume option
OPT_VOLUME=()
[[ -e "${HOME}/.ssh" ]] && OPT_VOLUME+=(-v "${HOME}/.ssh:/home/${USER_NAME}/.ssh")
[[ -e "${HOME}/.gitconfig" ]] && OPT_VOLUME+=(-v "${HOME}/.gitconfig:/home/${USER_NAME}/.gitconfig")
[[ -e "${HOME}/.gitconfig.d" ]] && OPT_VOLUME+=(-v "${HOME}/.gitconfig.d:/home/${USER_NAME}/.gitconfig.d")
[[ -e "${HOME}/.qnx" ]] && OPT_VOLUME+=(-v "${HOME}/.qnx:/home/${USER_NAME}/.qnx")
[[ -e "${HOME}/.flexlmrc" ]] && OPT_VOLUME+=(-v "${HOME}/.flexlmrc:/home/${USER_NAME}/.flexlmrc")
[[ -e "${SCRIPT_DIR}" ]] && OPT_VOLUME+=(-v "${SCRIPT_DIR}:${SCRIPT_DIR}")
[[ -e "/run/pcscd/pcscd.comm" ]] && OPT_VOLUME+=(-v "/run/pcscd/pcscd.comm:/run/pcscd/pcscd.comm")
# docker env option
#--env "USER_NAME=${USER_NAME}"

docker_flags=()
docker_flags+=(--cap-add=SYS_ADMIN --cap-add=MKNOD --cap-add=SYS_PTRACE)
docker_flags+=(--security-opt=apparmor:unconfined)
for d in /dev/loop*; do
    docker_flags+=(--device=$d)
done
docker_flags+=(--device-cgroup-rule='b 7:* rmw')
docker_flags+=(--device-cgroup-rule='b 259:* rmw')
docker_flags+=(-v /dev:/tmp/dev:ro)


OPT_ENV=(
    --env "TERM=xterm-256color"
    --env "USER_ID=${USER_ID}"
    --env "USER_NAME=${USER_NAME}"
    --env "GROUP_ID=${GROUP_ID}"
    --env "GROUP_NAME=${GROUP_NAME}"
)
echo "-u ${USER_ID}:${GROUP_ID}"
#echo "docker run --privileged -it --rm ${docker_flags[@]} -w ${SCRIPT_DIR} ${OPT_ENV[@]} ${OPT_VOLUME[@]} --name ${docker_container_name} ${IMAGE_TAG}"

printf "docker run --privileged -it --rm %s -w %s %s %s --name %s %s\n" "${docker_flags[@]}" "${SCRIPT_DIR}" "${OPT_ENV[@]}" "${OPT_VOLUME[@]}" "${docker_container_name}" "${IMAGE_TAG}"
docker run  --privileged -it --rm  "${docker_flags[@]}"   -w "${SCRIPT_DIR}" "${OPT_ENV[@]}" "${OPT_VOLUME[@]}" --name "${docker_container_name}"  "${IMAGE_TAG}"  



