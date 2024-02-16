load(
    "//bazel:build_defs.bzl",
    "UPB_DEFAULT_COPTS",
    "UPB_DEFAULT_CPPOPTS",
)

<<<<<<< HEAD   (30b6a7 Revert "Add bionic vm_sockets header")
# begin:github_only
load("@rules_pkg//:mappings.bzl", "pkg_files")
# end:github_only

cc_library(
    name = "internal",
    srcs = [
        "internal/base92.c",
    ],
    hdrs = [
        "internal/base92.h",
        "internal/decoder.h",
        "internal/modifiers.h",
        "internal/wire_constants.h",
    ],
    copts = UPB_DEFAULT_COPTS,
    visibility = ["//:__subpackages__"],
    deps = [
        "//:base",
        "//:port",
    ],
)

cc_library(
    name = "mini_descriptor",
    srcs = [
        "build_enum.c",
        "decode.c",
        "link.c",
    ],
    hdrs = [
        "build_enum.h",
        "decode.h",
        "link.h",
    ],
    copts = UPB_DEFAULT_COPTS,
    visibility = ["//:friends"],
    deps = [
        ":internal",
        "//:base",
        "//:mem",
        "//:mini_table_internal",
        "//:port",
        "//upb/mini_table",
    ],
)

cc_library(
    name = "encode_internal",
    srcs = [
        "internal/encode.c",
    ],
    hdrs = [
        "internal/encode.h",
        "internal/encode.hpp",
    ],
    copts = UPB_DEFAULT_COPTS,
    visibility = ["//:__subpackages__"],
    deps = [
        ":internal",
        "//:base",
        "//:port",
    ],
)

cc_test(
    name = "encode_test",
    srcs = ["internal/encode_test.cc"],
    copts = UPB_DEFAULT_CPPOPTS,
    deps = [
        ":encode_internal",
        ":internal",
        ":mini_descriptor",
        "@com_google_absl//absl/container:flat_hash_set",
        "//:upb",
        "//:message_accessors_internal",
        "//:mini_table",
        "@com_google_googletest//:gtest_main",
        "@com_google_protobuf//:protobuf",
    ],
)

# begin:github_only
filegroup(
    name = "cmake_files",
    srcs = glob(
        [
            "**/*.c",
            "**/*.h",
        ],
    ),
    visibility = ["//cmake:__pkg__"],
)

pkg_files(
    name = "source_files",
    srcs = glob(
        [
            "**/*.c",
            "**/*.h",
        ],
        exclude = ["internal/**"],
    ),
    prefix = "upb/mini_descriptor",
    visibility = ["//python/dist:__pkg__"],
)

pkg_files(
    name = "internal_source_files",
    srcs = glob(
        [
            "internal/*.c",
            "internal/*.h",
        ],
        exclude = ["encode_test.cc"],
    ),
    prefix = "upb/mini_descriptor/internal",
    visibility = ["//python/dist:__pkg__"],
=======
cc_library(
    name = "mini_descriptor",
    srcs = [
        "build_enum.c",
        "decode.c",
        "link.c",
    ],
    hdrs = [
        "build_enum.h",
        "decode.h",
        "link.h",
    ],
    copts = UPB_DEFAULT_COPTS,
    visibility = ["//visibility:public"],
    deps = [
        ":internal",
        "//upb:base",
        "//upb:mem",
        "//upb:mini_table",
        "//upb:mini_table_internal",
        "//upb:port",
    ],
)

cc_library(
    name = "internal",
    srcs = [
        "internal/base92.c",
        "internal/encode.c",
    ],
    hdrs = [
        "internal/base92.h",
        "internal/decoder.h",
        "internal/encode.h",
        "internal/encode.hpp",
        "internal/modifiers.h",
        "internal/wire_constants.h",
    ],
    copts = UPB_DEFAULT_COPTS,
    visibility = ["//visibility:public"],
    deps = [
        "//upb:base",
        "//upb:base_internal",
        "//upb:port",
    ],
)

cc_test(
    name = "encode_test",
    srcs = ["internal/encode_test.cc"],
    copts = UPB_DEFAULT_CPPOPTS,
    deps = [
        ":internal",
        ":mini_descriptor",
        "//:protobuf",
        "@com_google_googletest//:gtest_main",
        "//upb:base",
        "//upb:mem",
        "//upb:message_accessors_internal",
        "//upb:mini_table",
        "//upb:wire",
        "@com_google_absl//absl/container:flat_hash_set",
    ],
)

# begin:github_only
filegroup(
    name = "source_files",
    srcs = glob(
        [
            "**/*.c",
            "**/*.h",
        ],
    ),
    visibility = [
        "//upb/cmake:__pkg__",
        "//python/dist:__pkg__",
    ]
>>>>>>> BRANCH (517456 [Release] Bump version to 1.61.1 (on v1.61.x branch) (#35888)
)
# end:github_only
