#!/bin/bash
#
#####################################################################################################
#
#                    gen_buildinfo.sh
#
#  Copyright Robert Bosch Car Multimedia GmbH 2019. All rights reserved.
#
#####################################################################################################
MANIFEST_FILE=$(basename -- $(readlink -f .repo/manifest.xml))

pushd .repo/manifests
BUILD_ID="${BUILD_ID:-$(git describe --tags --always --dirty)}"
MANIFESTS_REVISION="${MANIFESTS_REVISION:-$(git rev-parse HEAD)}"
popd
BUILD_TIMESTAMP="${BUILD_TIMESTAMP:-$(date -u +"%Y-%m-%d %H:%M:%S %Z")}"

./tools-bosch-shared/buildinfo/buildinfo.sh add BUILD_ID "$BUILD_ID"
./tools-bosch-shared/buildinfo/buildinfo.sh add VARIANT_BUILD_ID "$BUILD_ID"
#./LINUX/android/vendor/bosch/tools-bosch-shared/buildinfo/buildinfo.sh add APP_BUILD_ID "$APP_BUILD_ID"
#./LINUX/android/vendor/bosch/tools-bosch-shared/buildinfo/buildinfo.sh add BL_BUILD_ID "$BL_BUILD_ID"
./tools-bosch-shared/buildinfo/buildinfo.sh add BM_BUILD_ID "$BM_BUILD_ID"
./tools-bosch-shared/buildinfo/buildinfo.sh add HSM_BUILD_ID "$HSM_BUILD_ID"
./tools-bosch-shared/buildinfo/buildinfo.sh add RC_BUILD_ID "$RC_BUILD_ID"
./tools-bosch-shared/buildinfo/buildinfo.sh add DOMAIN_BUILD_ID "$DOMAIN_BUILD_ID"
./tools-bosch-shared/buildinfo/buildinfo.sh add BUILD_TIMESTAMP "$BUILD_TIMESTAMP"
./tools-bosch-shared/buildinfo/buildinfo.sh add MANIFESTS_REVISION "$MANIFESTS_REVISION"
./tools-bosch-shared/buildinfo/buildinfo.sh add MANIFEST_FILE "$MANIFEST_FILE"
