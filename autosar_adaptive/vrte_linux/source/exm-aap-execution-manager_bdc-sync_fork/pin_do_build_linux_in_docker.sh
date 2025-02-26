#! /bin/bash

TMP_CONTAINER_NAME="tmp_cont_for_compilation"
GIVEN_SDK_PATH=$1
VRTE_MODULE_NAME="exm-aap-execution-manager"
SDK_DIR_IN_DOCKER="/sdk/"
DOCKER_BASE_IMAGE="densovrte.azurecr.io/sdks/vrte_image_no_sdk"
TOOLCHAIN_FILE="opt/linux_toolchain/linux_toolchain_file_ntox86_64"

show_help(){
    echo
    echo " -----------------------------------------------"
    echo "NAME"
    echo "      pin_do_build_linux_in_docker"
    echo
    echo "SYNOPSIS"
    echo "      pin_do_build_linux_in_docker <sdk_path>"
    echo
    echo "DESCRIPTION"
    echo "      Compiles the current project using the ${DOCKER_BASE_IMAGE} and "
    echo "      deploying into ${SDK_DIR_IN_DOCKER} the given SDK."
    echo "      After compiling, the build directory is copied back to the local project."
    echo 
    echo "      getting the docker image:"
    echo "          docker pull densovrte.azurecr.io/sdks/vrte_image_no_sdk"
    echo
    echo "EXAMPLE"
    echo "      ./pin_do_build_linux_in_docker.sh ~/vrte/sdks/sdk_aapf/"
    echo
    echo " -----------------------------------------------"
    exit 0
}

show_invalid_option(){
    echo ""
    echo "Invalid option!"
    show_help
}

# parse options
# Check if correct number of input arguments
if [ $# -ne 1 ]; then
    show_invalid_option
fi

CWD=$( cd "$( dirname "${BASH_SOURCE[0]}" )/" && pwd )
echo "INFO CWD=$CWD"

echo "INFO deleting previous existing build directory..."
rm -rf build

# creating docker container from given docker image 
echo
echo "INFO docker image to be used for containers: " $DOCKER_BASE_IMAGE
echo "INFO creating detached docker container for compilation..."
docker run --name $TMP_CONTAINER_NAME -dit $DOCKER_BASE_IMAGE

echo
echo "INFO copying given sdk: " $GIVEN_SDK_PATH " into container " $TMP_CONTAINER_NAME
docker exec -i $TMP_CONTAINER_NAME /bin/bash -c "mkdir -p ${SDK_DIR_IN_DOCKER}"
docker cp $GIVEN_SDK_PATH/. $TMP_CONTAINER_NAME:/${SDK_DIR_IN_DOCKER}
docker exec -i $TMP_CONTAINER_NAME /bin/bash -c "ls -l ${SDK_DIR_IN_DOCKER}"

echo
echo
echo "INFO copying project into docker container $TMP_CONTAINER_NAME/${VRTE_MODULE_NAME}/ ..."
docker exec -i $TMP_CONTAINER_NAME /bin/bash -c "mkdir -p /${VRTE_MODULE_NAME}/"
docker cp . $TMP_CONTAINER_NAME:/${VRTE_MODULE_NAME}/

echo
echo "INFO modifying " ${SDK_DIR_IN_DOCKER}${TOOLCHAIN_FILE} " by making relative the opt directory."
docker exec -i $TMP_CONTAINER_NAME /bin/bash -c "sed -i 's/\/opt\/vrte/\$ENV{SDK_PATH}\/opt\/vrte/g' ${SDK_DIR_IN_DOCKER}${TOOLCHAIN_FILE}"
echo "INFO printing modified file:"
docker exec -i $TMP_CONTAINER_NAME /bin/bash -c "cat ${SDK_DIR_IN_DOCKER}${TOOLCHAIN_FILE}"

echo
echo
echo "INFO start compiling project..."
docker exec -i $TMP_CONTAINER_NAME /bin/bash -c "source ${SDK_DIR_IN_DOCKER}/env.sh && cd /${VRTE_MODULE_NAME} && ./pin_do_build_linux.sh debug ucmtrigger"

echo "INFO copying build directory back to current project dir..."
docker cp $TMP_CONTAINER_NAME:/${VRTE_MODULE_NAME}/build .

echo "INFO stopping and removing docker container"
docker stop $TMP_CONTAINER_NAME
docker rm $TMP_CONTAINER_NAME

echo 
echo "INFO finilizing script."