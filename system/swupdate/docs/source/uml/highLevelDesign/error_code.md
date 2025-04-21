| 序号 | 升级描述                           | 错误码描述                  | 状态码定义 |
|------|-----------------------------------|----------------------------|------------|
| 1    | 升级成功                          | SUCCEED                    | 0          |
| 2    | 空闲状态                          | IDLE                       | 1          |
| 3    | 升级中                            | UPGRADING                  | 2          |
| 4    | 写入成功等待重启                  | WRITEDONE                  | 3          |
| 5    | 常规失败                          | FAILED                     | -1         |
| 13   | 升级失败：升级包路径不存在        | PATH_NOT_EXIST             | -2         |
| 14   | 升级失败：升级包验证失败          | PACKAGE_SIGN_FAILED        | -3         |
| 15   | 升级失败：升级包解压失败          | PACKAGE_UNZIP_FAILED       | -4         |
| 16   | 升级失败：升级存储空间不足        | SPACE_NOT_ENOUGH           | -5         |
| 17   | 升级失败：升级分区切换失败        | SET_PARTITION_FAILED       | -6         |
| 18   | 升级失败：升级包还原失败          | PATCH_FAILED               | -7         |
| 19   | 升级失败：升级状态不满足          | CONDITION_NOT_ENOUGH       | -8         |
| 20   | 升级失败：升级配置信息解析失败    | CONGIF_FAILED              | -9         |
