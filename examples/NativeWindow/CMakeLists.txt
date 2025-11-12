# Windows
# -MSVC-
# cd .\examples\NativeWindow\
# cmake -B build -S .
# cmake --build build --config Debug
# .\build\Debug\NativeWindow.exe

# -CLANG-
# Open "x64 Native Tools Command Prompt for VS"
# cd .\examples\NativeWindow\
# cmake -B build -S . -G Ninja -DCMAKE_C_COMPILER="C:/Program Files/LLVM/bin/clang.exe" -DCMAKE_CXX_COMPILER="C:/Program Files/LLVM/bin/clang++.exe" -DCMAKE_BUILD_TYPE=Debug
# cmake --build build --config Debug
# .\build\NativeWindow.exe

# Linux
# cd examples/NativeWindow
# cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
# cmake --build build --config Debug
# ./build/NativeWindow

cmake_minimum_required(VERSION 3.24)
project(NativeWindow)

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
    set(LIB_BUILD_DIR "${ATOM_ROOT}/build/linux/lib/debug")
    set(BIN_BUILD_DIR "${ATOM_ROOT}/build/linux/bin/debug/")
    set(EXE_DEST_DIR "${CMAKE_CURRENT_BINARY_DIR}")
endif()

add_executable(NativeWindow
    ./source/main.cpp
)

if(WIN32)
    target_include_directories(NativeWindow PRIVATE
        "${ATOM_ROOT}/3rdParty/packages/RapidJSON-1.1.0-rev1-multiplatform/RapidJSON/include"
        "${ATOM_ROOT}/AtomEngine/Framework/AzCore"
        "${ATOM_ROOT}/AtomEngine/Framework/AzCore/Platform/Windows"
        "${ATOM_ROOT}/AtomEngine/Framework/AzFramework"
        "${ATOM_ROOT}/AtomEngine/Framework/AzGameFramework"
    )
    target_link_libraries(NativeWindow PRIVATE
        "${LIB_BUILD_DIR}/AzCore.lib"
        "${LIB_BUILD_DIR}/AzFramework.lib"
        "${LIB_BUILD_DIR}/AzGameFramework.lib"
        "${LIB_BUILD_DIR}/AzFramework.NativeUI.lib"
    )
    if(MSVC)
        target_compile_definitions(NativeWindow PRIVATE
            _ENABLE_EXTENDED_ALIGNED_STORAGE
        )
        target_compile_options(NativeWindow PRIVATE
            /permissive-
            /Zc:__cplusplus
            /Zc:preprocessor
            /wd5105
        )
    endif()
endif()

if(UNIX)
    target_include_directories(NativeWindow PRIVATE
        "${ATOM_ROOT}/3rdParty/packages/RapidJSON-1.1.0-rev1-multiplatform/RapidJSON/include"
        "${ATOM_ROOT}/AtomEngine/Framework/AzCore"
        "${ATOM_ROOT}/AtomEngine/Framework/AzCore/Platform/Linux"
        "${ATOM_ROOT}/AtomEngine/Framework/AzFramework"
        "${ATOM_ROOT}/AtomEngine/Framework/AzGameFramework"
    )
    target_link_libraries(NativeWindow PRIVATE
        "${BIN_BUILD_DIR}/libAzCore.so"
        "${BIN_BUILD_DIR}/libAzFramework.so"
        "${LIB_BUILD_DIR}/libAzGameFramework.a"
        "${BIN_BUILD_DIR}/libAzFramework.NativeUI.so"
        pthread
        dl
    )
    target_compile_options(NativeWindow PRIVATE -Wno-attributes)
endif()

if(WIN32)
    add_custom_command(TARGET NativeWindow POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${DLL_BUILD_DIR}" "${EXE_DEST_DIR}"
        COMMENT "Copying DLLs to output directory...\n"
    )
endif()
