import json
import argparse
import re
import glob
#python3 extract_id.py 'commit_data*.json' ticketid.txt
def get_tracking_ids_from_file(file_path):
    # 读取文件内容
    with open(file_path, 'r', encoding='utf-8') as file:
        data = json.load(file)

    # 创建一个空列表来存储tracking-ids
    tracking_ids = []

    # 定义一个正则表达式模式来匹配类似MTCHJX-1103的格式
    pattern = re.compile(r'^MTCHJX-\d+$')

    # 遍历数据并提取符合正则表达式模式的tracking-ids
    for key, value in data.items():
        for item in value:
            if 'tracking-ids' in item:
                for tracking_id in item['tracking-ids']:
                    if pattern.match(tracking_id):
                        tracking_ids.append(tracking_id)

    return tracking_ids

def get_tracking_ids(glob_pattern):
    tracking_ids = []
    # 使用glob获取所有匹配的文件
    for file_path in glob.glob(glob_pattern):
        tracking_ids.extend(get_tracking_ids_from_file(file_path))
    return tracking_ids

def write_to_txt_file(tracking_ids, output_file_path):
    # 去重tracking-ids并用逗号分隔写入输出文件
    unique_tracking_ids = list(set(tracking_ids))
    tracking_ids_str = ','.join(unique_tracking_ids)
    with open(output_file_path, 'w', encoding='utf-8') as file:
        file.write(tracking_ids_str)
#python3 extract_id.py 'commit_data*.json' ticketid.txt
if __name__ == "__main__":
    # 创建一个解析器对象
    parser = argparse.ArgumentParser(description='Extract tracking-ids from JSON files.')
    # 添加一个参数用于输入文件路径模式
    parser.add_argument('glob_pattern', type=str, help='Glob pattern to match JSON files.')
    # 添加一个参数用于输出文件路径
    parser.add_argument('output_file_path', type=str, help='Path to the output .txt file.')

    # 解析命令行参数
    args = parser.parse_args()

    # 获取tracking-ids
    tracking_ids = get_tracking_ids(args.glob_pattern)

    # 写入到输出文件
    write_to_txt_file(tracking_ids, args.output_file_path)

    print(f'Tracking IDs written to {args.output_file_path}')
