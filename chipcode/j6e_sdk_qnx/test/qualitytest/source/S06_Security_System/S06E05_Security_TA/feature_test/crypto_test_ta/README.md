# TA 使用方法

1. 获取 J6 SDK 提测包
2. 解压提测包以及 platform_sdk
3. 将 crypto_test_ta 代码复制到 `platform_sdk/hbbin/optee/hobot_tee_devkit/ta` 中
4. 修改 `platform_sdk/hbbin/optee/hobot_tee_devkit/ta/Makefile`, TA_DIRS 中添加 crypto_test_ta
5. 使用镜像 `hub.hobot.cc/builder/j6_ci_build:2024060300` 启动 docker 容器
    1. 进入 `platform_sdk`, 运行 `make lunch` 和 `source envsetup.sh`
    2. 进入 `platform_sdk/hbbin/optee/hobot_tee_devkit`, 运行 `./build.sh all`
    3. 编译出的 TA 路径是 `platform_sdk/hbbin/optee/hobot_tee_devkit/out/ta/crypto_test_ta/175b4757-9713-4c5a-a7ec-504858f9153f.ta`
6. 将 TA 复制到开发板的 `/usr/hobot/lib/optee_armtz/` 路径下
