import os
import subprocess
import sys
from setuptools import setup, Extension
from setuptools.command.build_ext import build_ext

class CMakeBuild(build_ext):
    def run(self):
        # Ensure CMake is installed
        try:
            version = subprocess.check_output(["cmake", "--version"], text=True)
            print("CMake version:", version)        
        except OSError:
            raise RuntimeError("CMake must be installed to build this package")
        # Build each extension
        for ext in self.extensions:
            self.build_extension(ext)

    def build_extension(self, ext):
        extdir = os.path.abspath(os.path.dirname(self.get_ext_fullpath(ext.name)))
        cfg = "Debug" if self.debug else "Release"
        cmake_args = [
            f"-DCMAKE_LIBRARY_OUTPUT_DIRECTORY={extdir}",
            f"-DPYTHON_EXECUTABLE={sys.executable}",
            f"-DCMAKE_BUILD_TYPE={cfg}",
        ]
        build_args = ["--config", cfg]

        # Create build directory
        build_temp = os.path.join(self.build_temp, ext.name)
        os.makedirs(build_temp, exist_ok=True)

        # Run CMake configure
        subprocess.check_call(["cmake", os.path.abspath(".")] + cmake_args, cwd=build_temp)
        # Run CMake build
        subprocess.check_call(["cmake", "--build", "."] + build_args, cwd=build_temp)

# Minimal extension placeholder (CMake handles sources)
ext_modules = [
    Extension("biqbin", sources=[])
]

setup(
    name="biqbin",
    version="0.1",
    ext_modules=ext_modules,
    cmdclass={"build_ext": CMakeBuild},
    zip_safe=False,
    setup_requires=["pybind11>=2.2", "wheel"],
    install_requires=["pybind11>=2.2"],
)
