# Windows
# -MSVC-
# cd .\examples\HelloLua\
# cmake -B build -S .
# cmake --build build --config Debug
# .\build\Debug\HelloLua.exe

# -CLANG-
# Open "x64 Native Tools Command Prompt for VS"
# cd .\examples\HelloLua\
# cmake -B build -S . -G Ninja -DCMAKE_C_COMPILER="C:/Program Files/LLVM/bin/clang.exe" -DCMAKE_CXX_COMPILER="C:/Program Files/LLVM/bin/clang++.exe" -DCMAKE_BUILD_TYPE=Debug
# cmake --build build --config Debug
# .\build\HelloLua.exe

# Linux
# cd examples/HelloLua
# cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
# cmake --build build --config Debug
# ./build/HelloLua

cmake_minimum_required(VERSION 3.24)
project(HelloLua)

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

add_executable(HelloLua ./source/main.cpp)

if(WIN32)
    target_include_directories(HelloLua PRIVATE
        "${ATOM_ROOT}/AtomEngine/Framework/AzCore"
        "${ATOM_ROOT}/AtomEngine/Framework/AzCore/Platform/Windows"
        "${ATOM_ROOT}/3rdParty/packages/RapidJSON-1.1.0-rev1-multiplatform/RapidJSON/include"
    )
    target_link_libraries(HelloLua PRIVATE
        "${LIB_BUILD_DIR}/AzCore.lib"
    )
    if(MSVC)
        target_compile_definitions(HelloLua PRIVATE
            _ENABLE_EXTENDED_ALIGNED_STORAGE
        )
        target_compile_options(HelloLua PRIVATE
            /permissive-
            /Zc:__cplusplus
            /Zc:preprocessor
        )
    endif()
endif()

if(UNIX)
    target_include_directories(HelloLua PRIVATE
        "${ATOM_ROOT}/AtomEngine/Framework/AzCore"
        "${ATOM_ROOT}/AtomEngine/Framework/AzCore/Platform/Linux"
        "${ATOM_ROOT}/3rdParty/packages/RapidJSON-1.1.0-rev1-multiplatform/RapidJSON/include"
    )
    target_link_directories(HelloLua PRIVATE "${BIN_BUILD_DIR}")
    target_link_libraries(HelloLua PRIVATE AzCore pthread dl)
    target_compile_options(HelloLua PRIVATE -Wno-attributes)
endif()

if(WIN32)
    add_custom_command(TARGET HelloLua POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${DLL_BUILD_DIR}" "${EXE_DEST_DIR}"
        COMMENT "Copying DLLs to output directory...\n"
    )
endif()
