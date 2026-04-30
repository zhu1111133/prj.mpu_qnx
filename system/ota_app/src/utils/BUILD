load("@rules_cc//cc:defs.bzl", "cc_library")

cc_library(
    name = "hexparser",
    srcs = [
        "hexparser/hexfileparse.cpp",
        "hexparser/hexfileparseintel.cpp",
    ],
    hdrs = [
        "hexparser/hexfileparse.hpp",
        "hexparser/hexfileparseintel.hpp",
        "type/typesdefine.hpp",
        "debug/monkey.hpp",
    ],
    includes = [
        "hexparser",
        "type",
        "debug",
    ],
    copts = ["-std=c++17"],
    visibility = ["//visibility:private"],
)
