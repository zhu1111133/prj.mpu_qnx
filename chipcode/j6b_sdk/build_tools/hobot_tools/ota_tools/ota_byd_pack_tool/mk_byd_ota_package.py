#!/usr/bin/env python3
import argparse
import hashlib
import os
import re
import shutil
import sys
import zipfile


TARGET_PRIMARY_ZIP_NAME = "MPC_APP.zip"


def parse_args():
    parser = argparse.ArgumentParser(
        description=(
            "Create BYD package UDiskUpgrade_MPC4.zip with template Sign.json/Config.xml "
            "and Bosch container zip files"
        )
    )
    parser.add_argument(
        "-c",
        "--container-dir",
        required=True,
        help="Bosch container directory (for example: ota_pack_out/ota_bosch_containers)",
    )
    parser.add_argument(
        "-t",
        "--template-dir",
        required=True,
        help="Template directory containing Sign.json and Config.xml (for example: ota_byd_pack_tool/UDiskUpgrade_MPC4)",
    )
    parser.add_argument(
        "-o",
        "--output",
        required=True,
        help="Output UDiskUpgrade_MPC4.zip path",
    )
    return parser.parse_args()


def collect_container_zips(container_dir):
    zip_files = {}
    for root, _, files in os.walk(container_dir):
        for name in files:
            if name.lower().endswith(".zip"):
                full_path = os.path.join(root, name)
                arc_name = os.path.basename(full_path)
                if arc_name in zip_files:
                    raise RuntimeError(
                        f"duplicated zip name under container dir: {arc_name}"
                    )
                zip_files[arc_name] = full_path
    return sorted(zip_files.items(), key=lambda x: x[0])


def calc_md5(file_path):
    md5 = hashlib.md5()
    with open(file_path, "rb") as fp:
        while True:
            chunk = fp.read(1024 * 1024)
            if not chunk:
                break
            md5.update(chunk)
    return md5.hexdigest()


def choose_primary_zip(container_zips):
    if not container_zips:
        raise FileNotFoundError("no zip file found under container directory")

    # If there is only one zip, always use it regardless of file name.
    if len(container_zips) == 1:
        arc, src = container_zips[0]
        return 0, arc, src

    # If there are multiple zip files, prefer the legacy default name.
    for index, (arc, src) in enumerate(container_zips):
        if arc == "update_enc_signed.zip":
            return index, arc, src

    raise RuntimeError(
        "multiple zip files found, but update_enc_signed.zip is missing; "
        "keep only one zip file or include update_enc_signed.zip"
    )


def prepare_primary_zip_copy(container_zips, primary_zip_index, primary_zip_name, primary_zip_path):
    if primary_zip_name == TARGET_PRIMARY_ZIP_NAME:
        return container_zips, primary_zip_name, primary_zip_path

    copied_primary_zip_path = os.path.join(
        os.path.dirname(primary_zip_path), TARGET_PRIMARY_ZIP_NAME
    )
    if os.path.exists(copied_primary_zip_path):
        raise RuntimeError(
            f"target zip already exists, can not create primary zip copy: {copied_primary_zip_path}"
        )

    shutil.copy2(primary_zip_path, copied_primary_zip_path)
    container_zips[primary_zip_index] = (TARGET_PRIMARY_ZIP_NAME, copied_primary_zip_path)

    return (
        sorted(container_zips, key=lambda x: x[0]),
        TARGET_PRIMARY_ZIP_NAME,
        copied_primary_zip_path,
    )


def build_config_xml_content(config_xml_path, zip_filename, zip_md5):
    with open(config_xml_path, "r", encoding="utf-8") as fp:
        content = fp.read()

    filepath_value = f"/ota/bsw/{zip_filename}"

    content, cnt_path = re.subn(
        r"(<FilePath\s+Used=\"true\">)(.*?)(</FilePath>)",
        lambda m: f"{m.group(1)}{filepath_value}{m.group(3)}",
        content,
        count=1,
        flags=re.DOTALL,
    )
    if cnt_path != 1:
        raise RuntimeError("Config.xml update failed: can not find <FilePath Used=\"true\"> element")

    content, cnt_md5 = re.subn(
        r"(<MD5\s+FileName=\")(.*?)(\"\s+Used=\"true\">)(.*?)(</MD5>)",
        lambda m: f"{m.group(1)}{zip_filename}{m.group(3)}{zip_md5}{m.group(5)}",
        content,
        count=1,
        flags=re.DOTALL,
    )
    if cnt_md5 != 1:
        raise RuntimeError("Config.xml update failed: can not find <MD5 ... Used=\"true\"> element")

    return content


def validate_inputs(args):
    if not os.path.isdir(args.container_dir):
        raise FileNotFoundError(f"container directory not found: {args.container_dir}")
    if not os.path.isdir(args.template_dir):
        raise FileNotFoundError(f"template directory not found: {args.template_dir}")


def get_template_files(template_dir):
    sign_json = os.path.join(template_dir, "Sign.json")
    config_xml = os.path.join(template_dir, "Config.xml")

    if not os.path.isfile(sign_json):
        raise FileNotFoundError(f"Sign.json not found in template dir: {sign_json}")
    if not os.path.isfile(config_xml):
        raise FileNotFoundError(f"Config.xml not found in template dir: {config_xml}")

    return sign_json, config_xml


def main():
    args = parse_args()

    try:
        validate_inputs(args)

        output_dir = os.path.dirname(os.path.abspath(args.output))
        os.makedirs(output_dir, exist_ok=True)

        container_zips = collect_container_zips(args.container_dir)
        sign_json, config_xml = get_template_files(args.template_dir)

        primary_zip_index, primary_zip_name, primary_zip_path = choose_primary_zip(container_zips)
        container_zips, primary_zip_name, primary_zip_path = prepare_primary_zip_copy(
            container_zips, primary_zip_index, primary_zip_name, primary_zip_path
        )
        primary_zip_md5 = calc_md5(primary_zip_path)
        config_xml_content = build_config_xml_content(
            config_xml, primary_zip_name, primary_zip_md5
        )

        with zipfile.ZipFile(args.output, "w", compression=zipfile.ZIP_DEFLATED) as zipf:
            zipf.write(sign_json, "Sign.json")
            zipf.writestr("Config.xml", config_xml_content)

            for arc, src in container_zips:
                zipf.write(src, arc)

        print(f"[SUCCESS] Generated package: {args.output}")
        print("Included entries:")
        print("  - Sign.json")
        print("  - Config.xml")
        print(f"Config.xml fields updated with zip: {primary_zip_name}")
        print(f"Config.xml MD5 updated to: {primary_zip_md5}")
        for arc, _ in container_zips:
            print(f"  - {arc}")
        return 0

    except Exception as exc:
        print(f"[ERROR]: {exc}", file=sys.stderr)
        return 1


if __name__ == "__main__":
    sys.exit(main())