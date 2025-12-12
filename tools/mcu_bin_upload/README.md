# Maunual upload of MCU binaries to Artifactory

1. Create folder mcubin and add MCU binaries for manual upload in same folder structure as it shall appear on Artifactory:<br>
e.g. ./mcubin/ppj_dv_variant/20251210/ppj_fvg4_dv or ./mcubin/cpj_nissan/20251210/cpj_nissan or recovery/20251210/<br>
2. Run script:<br>
./tools/mcu_bin_upload/upload_mcu_bin_artifactory.sh<br>
3. Adapt path in build/core/copy_rpu_bin.sh to consume newly uploaded MCU binaries:<br>
build/core/copy_rpu_bin.sh<br>
ARTIFACTORY_BASE_URL_PPJ_DV<br>
ARTIFACTORY_BASE_URL_CPJ_NISSAN<br>
ARTIFACTORY_BASE_URL_RECOVERY<br>