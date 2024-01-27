#!/bin/bash

conan install . --output-folder=build --build=missing;

cd build;
cmake .. -DCMAKE_TOOLCHAIN_FILE=conan_toolchain.cmake -DCMAKE_BUILD_TYPE=Release;
cmake --build .;
# https://docs.conan.io/2/tutorial/consuming_packages/use_tools_as_conan_packages.html
