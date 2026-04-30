load("@rules_cc//cc:defs.bzl", "cc_binary")

cc_binary(
    name = "emmcdvtestapp",
    srcs = ["src/emmctestapp.cpp"],
    copts = ["-std=c++17"],
    linkopts = ["-lpthread"],
    deps = [],
    visibility = ["//visibility:private"],
)
