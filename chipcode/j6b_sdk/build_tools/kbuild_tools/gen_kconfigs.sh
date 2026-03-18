#!/bin/bash -e

function append_line()
{
	line=${1}
	file=${2}
	echo -e "${line}" >> "${file}"
}

function handle_vendor()
{
	local vendor_dir=${1}
	while read -r project_dir
	do
		project_name_dir="${project_dir#${vendor_dir}/*}"
		project_name="${project_name_dir%%/*}"
		project_kconfig_f="${GEN_KCONFIG_DIR}/${project_name}_Kconfig"
		project_kconfig_f_rel=$(realpath --relative-base=${HR_TOP_DIR} ${project_kconfig_f})
		# Write to vendor_kconfig_f
		append_line "menu \"${project_name}\"\n" "${vendor_kconfig_f}"
		append_line "source \"${project_kconfig_f_rel}\"\n" "${vendor_kconfig_f}"
		# Write to project_kconfig_f
		touch "${project_kconfig_f}"
		project_dir_rel=$(realpath --relative-base=${HR_TOP_DIR} ${project_dir})
		append_line "source \"${project_dir_rel}/kconfigs/project_Kconfig\"\n" "${project_kconfig_f}"
		append_line "source \"${project_dir_rel}/kconfigs/src_dir_Kconfig\"\n" "${project_kconfig_f}"
		append_line "source \"${project_dir_rel}/kconfigs/board_Kconfig\"\n" "${project_kconfig_f}"
		append_line "source \"${project_dir_rel}/kconfigs/toolchain_Kconfig\"\n" "${project_kconfig_f}"
		append_line "source \"${project_dir_rel}/kconfigs/partition_Kconfig\"\n" "${project_kconfig_f}"
		append_line "source \"${project_dir_rel}/kconfigs/out_dir_Kconfig\"\n" "${project_kconfig_f}"
		append_line "source \"${project_dir_rel}/kconfigs/package_Kconfig\"\n" "${project_kconfig_f}"
		append_line "source \"${project_dir_rel}/kconfigs/sample_Kconfig\"\n" "${project_kconfig_f}"
		local bosh_kconfig_file="${project_dir_rel}/kconfigs/bosch_${RB_CUSTOMER_NAME}_Kconfig"
		if [ -f "${bosh_kconfig_file}" ]; then
			append_line "source \"${project_dir_rel}/kconfigs/bosch_${RB_CUSTOMER_NAME}_Kconfig\"\n" "${project_kconfig_f}"
			echo "bosh_kconfig_file: ${bosh_kconfig_file} exist, append to ${project_kconfig_f}"
		else
			echo "Warning: ${bosh_kconfig_file} not exist!!!"
		fi
		if [ -e "${HR_TOP_DIR}/test/qualitytest/IntegrationTest_Kconfig" ]; then
			append_line "source \"test/qualitytest/IntegrationTest_Kconfig\"\n" "${project_kconfig_f}"
		fi
		if [ -e "${HR_TOP_DIR}/test/qualitytest/QualificationTest_Kconfig" ]; then
			append_line "source \"test/qualitytest/QualificationTest_Kconfig\"\n" "${project_kconfig_f}"
		fi
		if [ -e "${HR_TOP_DIR}/debian/kconfig/debian_Kconfig" ]; then
			append_line "source \"debian/kconfig/debian_Kconfig\"\n" "${project_kconfig_f}"
		fi
	done  <<< $(ls -d ${vendor_dir}/${CHIP_DIR}/)
	append_line "endmenu\n" "${vendor_kconfig_f}"
}

HR_TOP_DIR=$(pwd)
HR_DEVICE_DIR="${HR_TOP_DIR}/device"
GEN_KCONFIG_DIR="${HR_TOP_DIR}/out/generated_kconfigs"
VENDOR_KCONFIG_MAIN_F="${GEN_KCONFIG_DIR}/vendor_Kconfig"

if [ -d "${GEN_KCONFIG_DIR}" ]; then
	rm -rf "${GEN_KCONFIG_DIR}"
fi

mkdir -p "${GEN_KCONFIG_DIR}"
touch "${VENDOR_KCONFIG_MAIN_F}"

source ${HR_TOP_DIR}/out/.env
ls -d ${HR_DEVICE_DIR}/*/ | while read -r vendor_dir
do
	if [[ "${vendor_dir}" == *"common"* ]]; then
		continue
	fi
	vendor_name_dir="${vendor_dir#${HR_DEVICE_DIR}/*}"
	vendor_name="${vendor_name_dir%%/*}"
	vendor_kconfig_f="${GEN_KCONFIG_DIR}/${vendor_name}_Kconfig"
	append_line "menu \"${vendor_name}\"\n" "${VENDOR_KCONFIG_MAIN_F}"
	vendor_kconfig_f_rel=$(realpath --relative-base=${HR_TOP_DIR} ${vendor_kconfig_f})
	append_line "source \"${vendor_kconfig_f_rel}\"\n" "${VENDOR_KCONFIG_MAIN_F}"
	append_line "endmenu\n" "${VENDOR_KCONFIG_MAIN_F}"
	handle_vendor "${vendor_dir}"
done
