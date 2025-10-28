from setuptools import setup, Extension
import pybind11
import sysconfig
import subprocess
import sys
import os

# Detect Python include and link flags
python_includes = subprocess.check_output(["python3-config", "--includes"]).decode().strip().split()
python_ldflags = subprocess.check_output(["python3-config", "--ldflags"]).decode().strip().split()
python_libs = subprocess.check_output(["python3-config", "--libs"]).decode().strip().split()

# Compiler flags
cpp_flags = [
    "-O3", "-fexceptions", "-fPIC", "-fno-common", "-ffast-math", "-fvisibility=hidden",
    "-Wall", "-W", "-pedantic"
]

# Linker flags
link_args = python_ldflags + python_libs + ["-lopenblas", "-lm", "-Wl,--no-undefined"]

# Include directories
include_dirs = [
    "include",
    "include/data_getter",
    pybind11.get_include(),
] + python_includes

# 🧩 1. biqbin.so
biqbin_ext = Extension(
    "biqbin",
    sources=[
        "src/biqbin.cpp",
        "src/heuristic.cpp",
        "src/wrapper.cpp",
        "src/data_getter/data_getter.cpp",
        "src/data_getter/data_getter_wrapper.cpp",
    ],
    include_dirs=include_dirs,
    extra_compile_args=cpp_flags,
    extra_link_args=link_args,
    language="c++",
)

# 🧩 2. data_getter.so
data_getter_ext = Extension(
    "data_getter",
    sources=[
        "src/data_getter/data_getter.cpp",
        "src/data_getter/data_getter_wrapper.cpp",
    ],
    include_dirs=include_dirs,
    extra_compile_args=cpp_flags,
    extra_link_args=link_args,
    language="c++",
)

# 🔧 Setup configuration
setup(
    name="biqbin",
    version="0.1",
    author="Rudolfovoorg",
    ext_modules=[biqbin_ext, data_getter_ext],
)
