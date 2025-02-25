import os
import sys
import argparse
import re
from lxml import etree

def find_ko(path):
    os.chdir(path)
    target_list = []
    for root, dirs, files in os.walk(path):
        for file in files:
            if file.endswith('.ko'):
                file_path = os.path.join(root,file)
                print file_path
                rel_path = re.sub('.*/LINUX/android', '.', file_path)
                print rel_path
                if not rel_path.startswith('./external') and rel_path.startswith('./out'):
                    target_list.append(rel_path)
    print("\033[92m>>>>> Totally %s ko files found\033[0m"%(len(target_list)))
    return target_list

def copy_2_dest(src, dest):
    src_prebuilt = os.path.join(src, "prebuilt_msmnile_gvmq_kernel2_intermediates", "out")
    dest_prebuilt = os.path.join(dest, "prebuilt_msmnile_gvmq_kernel2")
    os.chdir(dest_prebuilt)
    if args.buildvarient=="user":
        os.system("rm -rf ./out_user/*")
        os.system("cp -r %s %s/out_user/"%(src_prebuilt, dest_prebuilt))
    else:
        os.system("rm -rf ./out_userdebug/*")
        os.system("cp -r %s %s/out_userdebug/"%(src_prebuilt, dest_prebuilt))
    os.system("git status")

def copy_target(src, dest):
    os.chdir(src)
    if os.path.exists("./prebuilt_msmnile_gvmq_kernel2_intermediates"):
        os.system("./prebuilt_msmnile_gvmq_kernel2_intermediates")
    else:
        os.makedirs("prebuilt_msmnile_gvmq_kernel2_intermediates")
    os.chdir(src + "/out")
    target_ko = find_ko(src)
    for t in target_ko:
        print t
        if os.system("cp --parents -f %s prebuilt_msmnile_gvmq_kernel2_intermediates"%t):
            print("\033[91m>>>>> ERROR: copy ko file failure: %s\033[0m"%t)
            sys.exit(-1)
    print("\033[92m>>>>> SUCCEED: copy ko succeed\033[92m")
    os.chdir(src)
    if os.system("cp -r --parents out/target/product/cheryidc/obj/kernel/msm-5.4/arch/arm64/boot/Image* ./prebuilt_msmnile_gvmq_kernel2_intermediates/"):
        print("\033[91m>>>>> ERROR: copy image failure: %s\033[0m")
        sys.exit(-1)
    if os.system("cp -r --parents out/target/product/cheryidc/obj/kernel/msm-5.4/vmlinux ./prebuilt_msmnile_gvmq_kernel2_intermediates/"):
        print("\033[91m>>>>> ERROR: copy vmlinux failure: %s\033[0m")
        sys.exit(-1)
    print("\033[92m>>>>> SUCCEED: copy image and vmlinux succeed\033[92m")
    copy_2_dest(src, dest)

def get_latest_commit(path):
    xml_path = os.path.join(path, args.version + '_static_manifest.xml')
    tree = etree.parse(xml_path)
    root = tree.getroot()
    for element in root:
        if element.tag == 'project':
            if element.attrib['name'] == 'kernel/msm-5.4':
                latest_commit = element.attrib['revision']
    return latest_commit

def check_kernel_update(path, file, origin_root, target_root):
    current_commit = get_latest_commit(path)
    if os.path.exists(file):
        with open(file, 'a+') as f1:
            f1.seek(0)
            last_commit = f1.readlines()[-1].strip()
            if not current_commit == last_commit:
                f1.write('\n' + current_commit)
                print("\033[92mNew update in kernel/msm-5.4, proceed prebuilt kernel\033[0m")
                copy_target(origin_root, target_root)
            else:
                f1.write('\n' + current_commit)
                print("\033[92mNo update in kernel/msm-5.4, no need to proceed prebuilt kernel\033[0m")
    else:
        with open(file, "a") as f2:
            f2.write('\n' + current_commit)
            print("\033[92mFirst time to prebuilt kernel\033[0m")
            copy_target(origin_root, target_root)


if __name__ == "__main__":

    parser = argparse.ArgumentParser(description="Proceed prebuild kernel")
    parser.add_argument("-v", "--version", type=str, required=True, help='RELEASE_TARGET')
    parser.add_argument("-b", "--buildvarient", type=str,  help='buildvarient')
    parser.add_argument("-o", "--origin", type=str, help="origin maindev directory name")
    parser.add_argument("-t", "--target", type=str, help="target kernel sdk directory name")
    args = parser.parse_args()
    
    cwd = os.getcwd()
    dir = os.path.join(cwd, '')
    kernel_file = os.path.join(dir, 'prebuilt_kernel.txt')
    origin_android_root = os.path.join(cwd, "LINUX", "android")
    target_android_root = os.path.join(cwd, "LINUX", "android")
    print dir
    print origin_android_root
    print target_android_root
    #check_kernel_update(dir, kernel_file, origin_android_root, target_android_root)
    copy_target(origin_android_root, target_android_root)
