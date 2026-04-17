# Each tuple: (target_name, payload_label, partition_type, variant_suffix, output_filename)
_PPJ_FVG4_STATIC_CONFIG_IMAGES = [
    (
        "static_config_j6b_mpc4_1b_b0_v1_0_img",
        "//chipcode/j6b_sdk/hbbin:static_config/static_config_1b.bin",
        "static_config",
        "J6B_MPC4_1B_B0_V1.0",
        "static_config_J6B_MPC4_1B_B0_V1.0.img",
    ),
    (
        "static_config_j6b_mpc4_1bb_b2_v1_0_img",
        "//chipcode/j6b_sdk/hbbin:static_config/static_config_1bb_b2.bin",
        "static_config",
        "J6B_MPC4_1BB_B2_V1.0",
        "static_config_J6B_MPC4_1BB_B2_V1.0.img",
    ),
    (
        "static_config_j6b_mpc4_2b_b0_v1_0_img",
        "//chipcode/j6b_sdk/hbbin:static_config/static_config_2b.bin",
        "static_config",
        "J6B_MPC4_2B_B0_V1.0",
        "static_config_J6B_MPC4_2B_B0_V1.0.img",
    ),
    (
        "static_config_j6b_mpc4_2b_b1_v1_0_img",
        "//chipcode/j6b_sdk/hbbin:static_config/static_config_2b_b1.bin",
        "static_config",
        "J6B_MPC4_2B_B1_V1.0",
        "static_config_J6B_MPC4_2B_B1_V1.0.img",
    ),
    (
        "static_config_j6b_mpc4_2bb_b2_v1_0_img",
        "//chipcode/j6b_sdk/hbbin:static_config/static_config_2bb_b2.bin",
        "static_config",
        "J6B_MPC4_2BB_B2_V1.0",
        "static_config_J6B_MPC4_2BB_B2_V1.0.img",
    ),
    (
        "static_config_j6b_mpc4_2b_b1_svc_v1_0_img",
        "//chipcode/j6b_sdk/hbbin:static_config/static_config_2bb_b1_svc.bin",
        "static_config",
        "J6B_MPC4_2B_B1_SVC_V1.0",
        "static_config_J6B_MPC4_2B_B1_SVC_V1.0.img",
    ),
    (
        "static_config_j6b_mpc4_2bb_b2_svc_v1_0_img",
        "//chipcode/j6b_sdk/hbbin:static_config/static_config_2bb_b2_svc.bin",
        "static_config",
        "J6B_MPC4_2BB_B2_SVC_V1.0",
        "static_config_J6B_MPC4_2BB_B2_SVC_V1.0.img",
    ),
]

_PPJ_FVG4_MCU_IMAGES = [
    (
        "mcu_j6b_mpc4_1b_b0_v1_0_img",
        "//chipcode/j6b_sdk/hbbin:mcubin/mcu_product_debug/J6B_MCU_MPC4_1B_B0_V1.0.bin",
        "MCU",
        "J6B_MPC4_1B_B0_V1.0",
        "MCU_J6B_MPC4_1B_B0_V1.0.img",
    ),
    (
        "mcu_j6b_mpc4_1bb_b2_v1_0_img",
        "//chipcode/j6b_sdk/hbbin:mcubin/mcu_product_debug/J6B_MCU_MPC4_1BB_B2_V1.0.bin",
        "MCU",
        "J6B_MPC4_1BB_B2_V1.0",
        "MCU_J6B_MPC4_1BB_B2_V1.0.img",
    ),
    (
        "mcu_j6b_mpc4_2b_b0_v1_0_img",
        "//chipcode/j6b_sdk/hbbin:mcubin/mcu_product_debug/J6B_MCU_MPC4_2B_B0_V1.0.bin",
        "MCU",
        "J6B_MPC4_2B_B0_V1.0",
        "MCU_J6B_MPC4_2B_B0_V1.0.img",
    ),
    (
        "mcu_j6b_mpc4_2b_b1_v1_0_img",
        "//chipcode/j6b_sdk/hbbin:mcubin/mcu_product_debug/J6B_MCU_MPC4_2B_B0_V1.0.bin",
        "MCU",
        "J6B_MPC4_2B_B1_V1.0",
        "MCU_J6B_MPC4_2B_B1_V1.0.img",
    ),
    (
        "mcu_j6b_mpc4_2bb_b2_v1_0_img",
        "//chipcode/j6b_sdk/hbbin:mcubin/mcu_product_debug/J6B_MCU_MPC4_2BB_B2_V1.0.bin",
        "MCU",
        "J6B_MPC4_2BB_B2_V1.0",
        "MCU_J6B_MPC4_2BB_B2_V1.0.img",
    ),
    (
        "mcu_j6b_mpc4_2b_b1_svc_v1_0_img",
        "//chipcode/j6b_sdk/hbbin:mcubin/mcu_product_debug/J6B_MCU_MPC4_2B_B1_SVC_V1.0.bin",
        "MCU",
        "J6B_MPC4_2B_B1_SVC_V1.0",
        "MCU_J6B_MPC4_2B_B1_SVC_V1.0.img",
    ),
    (
        "mcu_j6b_mpc4_2bb_b2_svc_v1_0_img",
        "//chipcode/j6b_sdk/hbbin:mcubin/mcu_product_debug/J6B_MCU_MPC4_2BB_B2_SVC_V1.0.bin",
        "MCU",
        "J6B_MPC4_2BB_B2_SVC_V1.0",
        "MCU_J6B_MPC4_2BB_B2_SVC_V1.0.img",
    ),
]

def _define_image_genrules(image_defs):
    """For each image variant, generate its partition-config JSON then pack the image."""
    for name, payload, part_type, variant_suffix, output in image_defs:
        config_name = name + "_config"
        config_json = name + "_config.json"

        # Step 1: generate the partition config JSON via gen_part_config.py
        native.genrule(
            name = config_name,
            srcs = [],
            outs = [config_json],
            cmd = "$(execpath //chipcode/j6b_sdk:gen_part_config) {part_type} {variant} 0 $@".format(
                part_type = part_type,
                variant = variant_suffix,
            ),
            tools = ["//chipcode/j6b_sdk:gen_part_config"],
        )

        # Step 2: pack the image using the generated config
        native.genrule(
            name = name,
            srcs = [
                payload,
                ":" + config_name,
            ],
            outs = [output],
            cmd = "$(location :ppj_fvg4_image_packager) $(location {payload}) $(location :{config}) $@".format(
                payload = payload,
                config = config_name,
            ),
            local = 1,
            message = "Packaging {}".format(output),
            tags = ["local"],
            tools = [":ppj_fvg4_image_packager"],
        )

def define_ppj_fvg4_image_targets():
    _define_image_genrules(_PPJ_FVG4_STATIC_CONFIG_IMAGES)
    native.filegroup(
        name = "ppj_fvg4_static_config_images",
        srcs = [":" + name for name, _, _, _, _ in _PPJ_FVG4_STATIC_CONFIG_IMAGES],
    )

    _define_image_genrules(_PPJ_FVG4_MCU_IMAGES)
    native.filegroup(
        name = "ppj_fvg4_mcu_images",
        srcs = [":" + name for name, _, _, _, _ in _PPJ_FVG4_MCU_IMAGES],
    )

    native.filegroup(
        name = "ppj_fvg4_images",
        srcs = [
            ":ppj_fvg4_static_config_images",
            ":ppj_fvg4_mcu_images",
        ],
    )