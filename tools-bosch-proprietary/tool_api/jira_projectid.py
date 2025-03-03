import requests
from requests.auth import HTTPBasicAuth
import json
import requests

# Jira 实例域名
domain = "rb-tracker.bosch.com/tracker08"
# API端点
url = f"https:/{domain}/rest/api/2/projects/"
print(url)
#url = "https://rb-tracker.bosch.com/tracker08/projects/MTCHJX/issues?startIndex=50"
#url = "https://rb-tracker.bosch.com/rest/api/2/permissions/check"

# 用户邮箱和API令牌
email = "ZME2SZH"
api_token = "MTg5NjYyOTk2NDc1OnJ+RlNRtK+wdsFpTJgQ0PddvJmt"

# 发送HTTP GET请求

response = requests.request("GET", url, headers={"Authorization":"Bearer MTg5NjYyOTk2NDc1OnJ+RlNRtK+wdsFpTJgQ0PddvJmt" })
# 检查响应状态码
if response.status_code == 200:
    projects = response.json()
    # 输出所有项目的ID和名称
    for project in projects:
        print(f"Project ID: {project['id']}, Project Name: {project['name']}")
else:
    print(f"Failed to get projects, status code: {response.status_code}")

