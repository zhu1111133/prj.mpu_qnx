import os
import shutil
import argparse
MAX_SYMLINK_DEPTH = 10  # Maximum allowed symlink depth

def resolve_symlink(src):
    """Resolve symlink to its absolute path."""
    link_target = os.readlink(src)
    # Resolve relative symlinks to absolute paths
    if not os.path.isabs(link_target):
        link_target = os.path.join(os.path.dirname(src), link_target)
    return os.path.abspath(link_target)

def copy_with_symlink(src, dst, visited_symlinks, current_depth=0):
    # If the source is a symlink, resolve the target
    if os.path.islink(src):
        link_target = resolve_symlink(src)

        # Skip symlinks that point to themselves or form loops
        if link_target == os.path.abspath(src):
            print(f"Skipping self-referential symlink: {src} -> {link_target}")
            return

        # Skip symlinks pointing to the parent directory or redundant paths (like glm/glm -> glm)
        if os.path.commonpath([link_target, os.path.dirname(src)]) == os.path.abspath(src):
            print(f"Skipping redundant symlink: {src} -> {link_target}")
            return

        # Prevent infinite symlink recursion by checking depth and if we've already visited this target
        if link_target in visited_symlinks:
            print(f"Skipping recursive symlink: {src} -> {link_target}")
            return
        if current_depth > MAX_SYMLINK_DEPTH:
            print(f"Skipping too deep symlink: {src} -> {link_target}")
            return

        # Mark the symlink target as visited
        visited_symlinks.add(link_target)

        # If the symlink points to a file inside the source directory, keep the symlink
        if os.path.commonpath([src, link_target]) == os.path.commonpath([src, src_dir]):
            os.symlink(link_target, dst)
        else:
            # If the symlink points outside the source folder, copy the actual file or directory
            if os.path.isdir(link_target):
                shutil.copytree(link_target, dst)  # Copy directory if the symlink points to one
            else:
                shutil.copy(link_target, dst)  # Copy file if the symlink points to a file
    elif os.path.isdir(src):
        # If it's a directory (not a symlink), use copytree
        shutil.copytree(src, dst, ignore_dangling_symlinks=True)
    else:
        # Otherwise, it's a regular file, use shutil.copy
        shutil.copy(src, dst)
def get_absolute_path(src_dir):
    if os.path.islink(src_dir):
        src_resolved_path = os.readlink(src_dir)
        src_abolute_path = os.path.abspath(src_resolved_path)
        return src_abolute_path
    else:
        src_abolute_path = os.path.abspath(src_dir)
        return src_abolute_path
def copy_folder(src_dir, dst_dir):
    # Ensure the target directory exists
    os.makedirs(dst_dir, exist_ok=True)

    # Set of visited symlinks to avoid infinite recursion
    visited_symlinks = set()

    # Iterate through the source directory
    for item in os.listdir(src_dir):
        src_item = os.path.join(src_dir, item)
        dst_item = os.path.join(dst_dir, item)
        print(src_item)
        # Handle directories and files
        if os.path.isdir(src_item):
            # Skip symlinks pointing to the parent directory or redundant paths (like glm/glm -> glm)
            # whether it is link
            if os.path.islink(src_item):#glm/glm
                # get the linked path
                resolved_path = os.readlink(src_item)
                print(os.path.dirname(os.path.abspath(src_item)))
                print(os.path.abspath(resolved_path))
                print(get_absolute_path(os.path.dirname(os.path.abspath(src_item))))
                if os.path.abspath(resolved_path) == get_absolute_path(os.path.dirname(os.path.abspath(src_item))):
                    print(f"{src_item} {resolved_path} is     softlink，direct to {dst_item}")
                    continue
                else:
                    print(f"{src_item} {resolved_path} wrong dirct to {resolved_path}")
            else:
                print(f"{src_item} 不是一个软连接")

            copy_folder(src_item, dst_item)  # Recursively copy directories
            
        else:
            copy_with_symlink(src_item, dst_item, visited_symlinks)  # Handle files and symlinks

# Source directory
src_dir = '/home/zme2szh/workspace/rb-platform-adcc-j6-1230-qnx-v0.3.0-maindev_all/chipcode/j6e_sdk/out/debug-gcc_12.2-64/hbrootfs/include/'

# Destination directory
dst_dir = os.path.expanduser('~/workspace/rb-platform-adcc-j6-1230-qnx-v0.3.0-maindev_all/tools-bosch-proprietary/conanfile/hr_j6dvb_system/new')

if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="copy bsw 修改文件")
    parser.add_argument(
        "--source",
        default="/home/zme2szh/workspace/rb-platform-adcc-j6-1230-qnx-v0.3.0-maindev_all/chipcode/j6e_sdk/out/debug-gcc_12.2-64/hbrootfs/include",
        help="source path"
    )
    parser.add_argument(
        "--dest",
        default="/home/zme2szh/workspace/rb-platform-adcc-j6-1230-qnx-v0.3.0-maindev_all/tools-bosch-proprietary/conanfile/hr_j6dvb_system/new/",
        help="dest path"
    )

    args = parser.parse_args()
    if os.path.exists(args.dest):
        shutil.rmtree(args.dest)
        print(f"{args.dest} 已删除")
    os.makedirs(args.dest)
    print(f"{args.dest} 已重建为空目录")
    copy_folder(args.source, args.dest)
    print(f'Folder {src_dir} has been successfully copied to {dst_dir}')


#python copybswoutput.py
#python copybswoutput.py --source /home/zme2szh/workspace/rb-platform-adcc-j6-1230-qnx-v0.3.0-maindev_all/chipcode/j6e_sdk/out/debug-gcc_12.2-64/hbrootfs/include --dest /home/zme2szh/workspace/rb-platform-adcc-j6-1230-qnx-v0.3.0-maindev_all/tools-bosch-proprietary/conanfile/hr_j6dvb_system/new/
