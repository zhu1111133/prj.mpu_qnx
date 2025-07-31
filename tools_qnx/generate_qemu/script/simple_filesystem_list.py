
#!/usr/bin/env python3
# This file uses functions from simple_filesystem_list.py and adds a function to generate an RFS file for QNX.
import subprocess
import os
from pathlib import Path
def run_command(command, base_path="."):
    """Execute shell command and return output lines"""
    try:
        result = subprocess.run(
            command, shell=True, capture_output=True, text=True, cwd=base_path
        )
        return [line.strip() for line in result.stdout.strip().split('\n') if line.strip()]
    except Exception as e:
        print(f"Error running command '{command}': {e}")
        return []
def prepend_parent(base_path, found_path):
    """
    Prepend the base directory name to the found relative path.
    For example, if base_path resolves to .../opt and found_path is "app/secm",
    the result will be "/opt/app/secm".
    """
    base_dir = Path(base_path).resolve()
    # Use the base name (e.g. "opt"); prepend a slash.
    parent_prefix = f"/{base_dir.name}"
    if not found_path or found_path == ".":
        return parent_prefix
    else:
        return os.path.join(parent_prefix, found_path)
def list_directories(base_path="."):
    """List all directories with parent prepended"""
    print("=== DANH SÁCH THƯ MỤC ===")
    dirs = run_command("find . -type d | sort", base_path)
    for d in dirs:
        if d != '.':
            clean_path = d.lstrip('./')
            print(prepend_parent(base_path, clean_path))
    print(f"\nTổng số thư mục: {len(dirs) - 1}")
    return dirs
def list_regular_files(base_path="."):
    """List all regular files with parent prepended"""
    print("\n=== DANH SÁCH FILE THẬT ===")
    files = run_command("find . -type f | sort", base_path)
    for f in files:
        clean_path = f.lstrip('./')
        print(prepend_parent(base_path, clean_path))
    print(f"\nTổng số file thật: {len(files)}")
    return files
def list_symbolic_links(base_path="."):
    """List all symbolic links with their targets and parent prepended"""
    print("\n=== DANH SÁCH SYMBOLIC LINKS ===")
    symlinks = run_command("find . -type l -ls", base_path)
    if not symlinks:
        print("Không có symbolic link nào.")
        return []
    count = 0
    for line in symlinks:
        if ' -> ' in line:
            parts = line.split(' -> ')
            if len(parts) == 2:
                path_part = parts[0].split()[-1]
                target = parts[1]
                clean_path = path_part.lstrip('./')
                print(f"{prepend_parent(base_path, clean_path)} -> {target}")
                count += 1
    print(f"\nTổng số symbolic links: {count}")
    return symlinks
def save_to_text_file(base_path=".", output_file="filesystem_list.txt"):
    """Save results to text file (with parent prepended)"""
    with open(output_file, 'w', encoding='utf-8') as f:
        f.write("PHÂN TÍCH CẤU TRÚC THƯ MỤC VÀ FILE\n")
        f.write("=" * 50 + "\n")
        f.write(f"Thư mục gốc: {os.path.abspath(base_path)}\n")
        f.write("=" * 50 + "\n\n")
        
        # Directories
        f.write("=== DANH SÁCH THƯ MỤC ===\n")
        dirs = run_command("find . -type d | sort", base_path)
        for d in dirs:
            if d != '.':
                clean_path = d.lstrip('./')
                f.write(f"{prepend_parent(base_path, clean_path)}\n")
        f.write(f"\nTổng số thư mục: {len(dirs) - 1}\n\n")
        
        # Regular files
        f.write("=== DANH SÁCH FILE THẬT ===\n")
        files = run_command("find . -type f | sort", base_path)
        for file in files:
            clean_path = file.lstrip('./')
            f.write(f"{prepend_parent(base_path, clean_path)}\n")
        f.write(f"\nTổng số file thật: {len(files)}\n\n")
        
        # Symbolic links
        f.write("=== DANH SÁCH SYMBOLIC LINKS ===\n")
        symlinks = run_command("find . -type l -ls", base_path)
        count = 0
        for line in symlinks:
            if ' -> ' in line:
                parts = line.split(' -> ')
                if len(parts) == 2:
                    path_part = parts[0].split()[-1]
                    target = parts[1]
                    clean_path = path_part.lstrip('./')
                    f.write(f"{prepend_parent(base_path, clean_path)} -> {target}\n")
                    count += 1
        f.write(f"\nTổng số symbolic links: {count}\n")
def absolute_deploy_path(base_path, found_path):
    """
    Return the absolute path of a file in the deploy tree.
    For example, if base_path is the deploy root (resolved) and found_path is "vrte/ara-timesync/bin/rb-tsyncd-6.2.4",
    the result will be something like:
    ~/git_repos/prj.mpu_qnx/chipcode/j6e_sdk_qnx/out/debug-qnx-64/target/deploy/opt/vrte/ara-timesync/bin/rb-tsyncd-6.2.4
    """
    base = Path(base_path).resolve()
    return str((base / found_path).resolve())
def generate_rfs_file(base_path=".", output_file="system.rfs"):
    """
    Generate an RFS file for QNX.
    
    For directories, this writes lines like:
      [uid=0 gid=0 dperms=755 type=dir] /opt/app
    
    For regular files, it writes lines like:
      [uid=0   gid=0   perms=0555] /opt/vrte/ara-timesync/bin/rb-tsyncd-6.2.4 = obsolute of /opt/vrte/ara-timesync/bin/rb-tsyncd-6.2.4
    
    For symbolic links, it writes lines like:
      [type=link] /opt/vrte/usr/lib/libbacktrace.so = /opt/vrte/usr/lib/libbacktrace.so.1
    """
    base_path = Path(base_path).resolve()
    with open(output_file, 'w', encoding='utf-8') as f:
        f.write("# QNX RFS File Generated by systembuild.py\n")
        
        # Write directories
        dirs = run_command("find . -type d | sort", base_path)
        for d in dirs:
            if d != ".":
                clean_path = d.lstrip("./")
                rfs_path = prepend_parent(base_path, clean_path)
                f.write(f"[uid=0 gid=0 dperms=755 type=dir] {rfs_path}\n")
        
        # Write regular files
        files = run_command("find . -type f | sort", base_path)
        for file in files:
            clean_path = file.lstrip("./")
            rfs_path = prepend_parent(base_path, clean_path)
            abs_path = absolute_deploy_path(base_path, clean_path)
            f.write(f"[uid=0   gid=0   perms=0555] {rfs_path} = {abs_path}\n")        
        # Write symbolic links
        symlinks = run_command("find . -type l -ls", base_path)
        for line in symlinks:
            if ' -> ' in line:
                parts = line.split(" -> ")
                if len(parts) == 2:
                    link_path = parts[0].split()[-1].lstrip("./")
                    target = parts[1].strip()
                    # If target is relative, join with the symlink's directory.
                    target_path_obj = Path(target)
                    if not target_path_obj.is_absolute():
                        symlink_dir = Path(link_path).parent
                        combined_target = symlink_dir.joinpath(target).as_posix()
                    else:
                        combined_target = target
                    rfs_link = prepend_parent(base_path, link_path)
                    f.write(f"[type=link] {rfs_link} = {prepend_parent(base_path, combined_target)}\n")
    print(f"RFS file generated: {Path(output_file).absolute()}")
def main():
    """Main function"""
    import argparse
    parser = argparse.ArgumentParser(description="List filesystem structure and generate RFS file for QNX")
    parser.add_argument("--path", "-p", default=".", 
                        help="Base path to analyze (default: current directory)")
    parser.add_argument("--output", "-o", help="Save output to text file")
    parser.add_argument("--rfs-output", help="Generate RFS file for QNX")
    parser.add_argument("--dirs-only", action="store_true", help="Only list directories")
    parser.add_argument("--files-only", action="store_true", help="Only list regular files")
    parser.add_argument("--links-only", action="store_true", help="Only list symbolic links")
    args = parser.parse_args()
    
    # Validate path
    target_path = Path(args.path).resolve()
    if not target_path.exists():
        print(f"Error: Path '{args.path}' does not exist!")
        return 1
    if not target_path.is_dir():
        print(f"Error: Path '{args.path}' is not a directory!")
        return 1
    
    print("PHÂN TÍCH CẤU TRÚC THƯ MỤC VÀ FILE")
    print("=" * 50)
    print(f"Thư mục gốc: {target_path}")
    print("=" * 50)
    
    if args.dirs_only:
        list_directories(args.path)
    elif args.files_only:
        list_regular_files(args.path)
    elif args.links_only:
        list_symbolic_links(args.path)
    else:
        list_directories(args.path)
        list_regular_files(args.path)
        list_symbolic_links(args.path)
    
    if args.output:
        save_to_text_file(args.path, args.output)
        print(f"\nKết quả đã được lưu vào: {Path(args.output).absolute()}")
    
    if args.rfs_output:
        generate_rfs_file(args.path, args.rfs_output)
    
    print("\n" + "=" * 50)
    print("HOÀN THÀNH!")
    return 0
if __name__ == "__main__":
    exit(main())
