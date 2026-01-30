#!/usr/bin/env python3
import os
import sys
import zstandard as zstd
from concurrent.futures import ThreadPoolExecutor, as_completed


def compress_img_to_zst(img_file_path, output_directory):
    """压缩 .img 文件到 .img.zst 文件，并保存到指定输出目录"""
    # 获取文件名和扩展名
    img_filename = os.path.basename(img_file_path)
    zst_file_path = os.path.join(output_directory, img_filename + '.zst')

    # 检查 .img 文件是否存在
    if not os.path.exists(img_file_path):
        print(f"文件不存在: {img_file_path}")
        return

    # 获取 .img 文件的修改时间
    img_mtime = os.path.getmtime(img_file_path)

    # 如果对应的 .zst 文件已经存在，比较修改时间
    if os.path.exists(zst_file_path):
        zst_mtime = os.path.getmtime(zst_file_path)
        # 如果 .img 文件没有更新，则不需要压缩
        if img_mtime <= zst_mtime:
            # print(f"{zst_file_path} 已是最新，无需更新")
            return

    # .img 文件较新或 .zst 文件不存在，进行压缩
    # print(f"压缩 {img_file_path} 到 {zst_file_path}")
    with open(img_file_path, 'rb') as img_file:
        with open(zst_file_path, 'wb') as zst_file:
            compressor = zstd.ZstdCompressor()
            compressor.copy_stream(img_file, zst_file)
    # print(f"压缩完成: {zst_file_path}")


def compress_all_imgs_in_directory(directory, output_directory):
    """遍历目录，压缩所有 .img 文件，使用多线程，输出到指定目录"""
    # 如果输出目录不存在，则创建
    if not os.path.exists(output_directory):
        os.makedirs(output_directory)

    # 创建线程池，最大线程数设置为 CPU 核心数（可根据需求调整）
    with ThreadPoolExecutor() as executor:
        futures = []

        # 遍历目录，找到所有的 .img 文件
        for root, dirs, files in os.walk(directory):
            for file in files:
                if file.endswith('.img'):
                    img_file_path = os.path.join(root, file)
                    # 提交压缩任务到线程池，并传递输出目录
                    futures.append(executor.submit(compress_img_to_zst,
                                                   img_file_path,
                                                   output_directory))

        # 等待所有任务完成
        for future in as_completed(futures):
            future.result()  # 获取返回值，捕获异常（如果有的话）


if __name__ == '__main__':
    # 调用函数，替换成你要扫描的目录路径和输出目录路径
    if len(sys.argv) != 3:
        print("invalid argv")
        sys.exit()
    directory_path = sys.argv[1]
    output_directory_path = sys.argv[2]
    compress_all_imgs_in_directory(directory_path, output_directory_path)
