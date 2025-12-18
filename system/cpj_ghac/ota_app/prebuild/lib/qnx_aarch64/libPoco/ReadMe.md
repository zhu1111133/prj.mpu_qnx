# build

``` shell
build_for_qnx_aarch64_poco_prebuild.sh
```
# strip

```shell
    ntoaarch64-objcopy --strip-debug ./libPocoFoundation.a
    ntoaarch64-objcopy --strip-debug ./libPocoJSON.a
    ntoaarch64-objcopy --strip-debug ./libPocoNet.a
    ntoaarch64-objcopy --strip-debug ./libPocoXML.a
    ntoaarch64-objcopy --strip-debug ./libPocoUtil.a
    ntoaarch64-objcopy --strip-debug ./libPocoZip.a

```
