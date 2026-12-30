import os
from pathlib import Path
from conan import ConanFile
from conan.tools.cmake import CMake, CMakeToolchain, cmake_layout, CMakeDeps
from conan.tools.build import check_min_cppstd
from conan.tools.microsoft import is_msvc
from conan.tools.files import rmdir, copy, mkdir


class DamnCubeRecipe(ConanFile):
    name = "damn-cube"
    version = "1.0.0"
    description = ""
    settings = "os", "compiler", "build_type", "arch"
    exports_sources = "*", "!build", "!.git", "!.cache", "!readme", "!docs"

    options = {
        "shared": [True, False],
    }
    default_options = {
        "shared": True,
    }

    @property
    def _min_cppstd(self):
        return "17"

    @property
    def binary_dir(self):
        return (
            os.path.join(self.build_folder, str(self.settings.build_type))
            if is_msvc(self)
            else self.build_folder
        )

    def layout(self):
        cmake_layout(self)

    def validate(self):
        if self.settings.compiler.get_safe("cppstd"):
            check_min_cppstd(self, self._min_cppstd)

    def configure(self):
        pass

    def requirements(self):
        self.requires("spdlog/1.17.0", transitive_headers=True, transitive_libs=True)
        self.requires("fmt/12.1.0", override=True, force=True)
        self.requires("joltphysics/5.6.0")
        
    def generate(self):
        deps = CMakeDeps(self)
        deps.generate()

        tc = CMakeToolchain(self)
        tc.cache_variables["BUILD_SHARED_LIBS"] = self.options.shared
        tc.generate()


    def build(self):
        cmake = CMake(self)
        cmake.configure()
        cmake.build()
