#!/bin/bash

. core-utils.sh

cd $(dirname $0)

current_path=`pwd`
relative_path=${current_path#${ROOT_PATH}/}
export OUT_DIR="${OUTPUT_BUILD_DIR}/${relative_path}"
echo "${OUT_DIR} out of source build"
mkdir -p ${OUT_DIR}

export BUILD_OPTIONS="-experimental"

if [ -d $OUT_DIR/ ]; then
    sudo rm -rf $OUT_DIR/
fi

set -e -o pipefail
vrteb.sh install -o $OUT_DIR  -s $(pwd) $BUILD_OPTIONS -a $VRTEB_ARCH --c -DCMAKE_C_COMPILER_LAUNCHER=ccache -DCMAKE_CXX_COMPILER_LAUNCHER=ccache --cb

if [[ "$RB_BUILD_TYPE" == "release" || "$RB_BUILD_TYPE" == "debug" ]]; then
    BIN_DIR="$OUT_DIR/_bin_$VRTEB_ARCH"
    FLATCFG_BACKUP="$OUT_DIR/_flatcfg_cmake_backup"

    echo "Installing VRTE target files to $BIN_DIR/"
    echo "VRTE Target package: $VRTE_TARGET_ROOT"

    # 1. Back up CMake-generated flatcfg files (content only)
    sudo rm -rf "$FLATCFG_BACKUP"
    mkdir -p "$FLATCFG_BACKUP"
    (cd "$BIN_DIR" && find . -name "*_flatcfg.bin" -exec cp --parents {} "$FLATCFG_BACKUP/" \;)

    # 2. Remove only the VRTE subtree so tar recreates it with archive ownership.
    #    Leave other staged content such as opt/app intact.
    sudo rm -rf "$BIN_DIR/opt/vrte"
    mkdir -p "$BIN_DIR"

    # 3. Extract VRTE vendor tar with archive UID/GID and permissions
    sudo tar --same-owner --numeric-owner --same-permissions \
        --exclude='usr' --exclude='boot' \
        -xvpf "$VRTE_TARGET_ROOT/vrte-targetpackage.tar.gz" -C "$BIN_DIR/"

    # 4. Restore CMake flatcfg content, then apply archive UID/GID + permissions
    (cd "$FLATCFG_BACKUP" && find . -name "*_flatcfg.bin" | while IFS= read -r f; do
        target="$BIN_DIR/$f"
        if [ -f "$target" ]; then
            # Save archive ownership and permissions from the freshly extracted file
            owner=$(stat -c '%u:%g' "$target")
            perms=$(stat -c '%a' "$target")
            # Replace content with CMake-generated version
            sudo cp "$FLATCFG_BACKUP/$f" "$target"
            # Re-apply archive UID/GID and permissions
            sudo chown "$owner" "$target"
            sudo chmod "$perms" "$target"
        fi
    done)

    sudo rm -rf "$FLATCFG_BACKUP"
fi


