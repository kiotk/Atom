#
# Copyright (c) Contributors to the Open 3D Engine Project.
# For complete copyright and license terms please see the LICENSE at the root of this distribution.
#
# SPDX-License-Identifier: Apache-2.0 OR MIT
#
#

# Windows
# -MSVC-
# cd .\examples\HelloAtom\
# cmake -B build -S .
# cmake --build build --config Debug
# .\build\Debug\HelloAtom.exe

# -CLANG-
# Open "x64 Native Tools Command Prompt for VS"
# cd .\examples\HelloAtom\
# cmake -B build -S . -G Ninja -DCMAKE_C_COMPILER="C:/Program Files/LLVM/bin/clang.exe" -DCMAKE_CXX_COMPILER="C:/Program Files/LLVM/bin/clang++.exe" -DCMAKE_BUILD_TYPE=Debug
# cmake --build build --config Debug
# .\build\HelloAtom.exe

# Linux
# cd examples/HelloAtom
# cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
# cmake --build build --config Debug
# ./build/HelloAtom

cmake_minimum_required(VERSION 3.24)
project(HelloAtom)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(ATOM_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/../../")

if(WIN32)
    set(LIB_BUILD_DIR "${ATOM_ROOT}/build/windows/lib/debug")
    set(DLL_BUILD_DIR "${ATOM_ROOT}/build/windows/bin/debug")
    set(EXE_DEST_DIR "${CMAKE_CURRENT_BINARY_DIR}")
endif()

if(MSVC)
    set(EXE_DEST_DIR "${CMAKE_CURRENT_BINARY_DIR}/Debug")
endif()

if(UNIX)
    set(BIN_BUILD_DIR "${ATOM_ROOT}/build/linux/bin/debug/")
    set(EXE_DEST_DIR "${CMAKE_CURRENT_BINARY_DIR}")
endif()

add_executable(HelloAtom ./source/main.cpp)

if(WIN32)
    target_include_directories(HelloAtom PRIVATE
        "${ATOM_ROOT}/AtomEngine/Framework/AzCore/Platform/Windows"
        "${ATOM_ROOT}/AtomEngine/Framework/AzCore"

    )
    target_link_libraries(HelloAtom PRIVATE
        "${LIB_BUILD_DIR}/AzCore.lib"
    )
    if(MSVC)
        target_compile_options(HelloAtom PRIVATE
            /permissive-
            /Zc:__cplusplus
            /Zc:preprocessor
        )
    endif()
endif()

if(UNIX)
    target_include_directories(HelloAtom PRIVATE
        "${ATOM_ROOT}/AtomEngine/Framework/AzCore"
        "${ATOM_ROOT}/AtomEngine/Framework/AzCore/Platform/Linux"
    )
    target_link_directories(HelloAtom PRIVATE "${BIN_BUILD_DIR}")
    target_link_libraries(HelloAtom PRIVATE AzCore pthread dl)
    target_compile_options(HelloAtom PRIVATE -Wno-attributes)
endif()

if(WIN32)
    add_custom_command(TARGET HelloAtom POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${DLL_BUILD_DIR}" "${EXE_DEST_DIR}"
        COMMENT "Copying DLLs to output directory...\n"
    )
endif()
