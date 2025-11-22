# Windows
# -MSVC-
# cd .\examples\Triangle\
# cmake -B build -S . -DATOM_CONFIG=Debug
# cmake --build build --config Debug
# .\build\Debug\Triangle.exe

# -CLANG-
# Open "x64 Native Tools Command Prompt for VS"
# cd .\examples\Triangle\
# cmake -B build -S . -G Ninja -DCMAKE_C_COMPILER="C:/Program Files/LLVM/bin/clang.exe" -DCMAKE_CXX_COMPILER="C:/Program Files/LLVM/bin/clang++.exe" -DCMAKE_BUILD_TYPE=Debug
# cmake --build build --config Debug
# .\build\Triangle.exe

# Linux
# cd examples/Triangle
# cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug -DATOM_CONFIG=Debug -DCMAKE_C_COMPILER=clang -DCMAKE_CXX_COMPILER=clang++
# cmake --build build --config Debug
# ./build/Triangle

cmake_minimum_required(VERSION 3.24)

set(CMAKE_CONFIGURATION_TYPES Debug Release RelWithDebInfo MinSizeRel Profile CACHE STRING "" FORCE)

project(Triangle)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(ATOM_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/../../")

set(ATOM_CONFIG "Debug" CACHE STRING "Atom build configuration (Debug, Release, Profile)")
set_property(CACHE ATOM_CONFIG PROPERTY STRINGS Debug Release Profile)
string(TOLOWER "${ATOM_CONFIG}" ATOM_CONFIG_LOWER)

if(WIN32)
    set(LIB_BUILD_DIR "${ATOM_ROOT}/build/windows/lib/${ATOM_CONFIG_LOWER}")
    set(DLL_BUILD_DIR "${ATOM_ROOT}/build/windows/bin/${ATOM_CONFIG_LOWER}")
    set(EXE_DEST_DIR "${CMAKE_CURRENT_BINARY_DIR}/$<CONFIG>")
endif()

if(UNIX)
    if(NOT CMAKE_BUILD_TYPE)
        set(CMAKE_BUILD_TYPE Debug CACHE STRING "Choose build type" FORCE)
    endif()
    set(LIB_BUILD_DIR "${ATOM_ROOT}/build/linux/lib/${ATOM_CONFIG_LOWER}")
    set(BIN_BUILD_DIR "${ATOM_ROOT}/build/linux/bin/${ATOM_CONFIG_LOWER}")
    set(EXE_DEST_DIR "${CMAKE_CURRENT_BINARY_DIR}")
endif()

add_executable(Triangle
    ./source/main.cpp
)

if(WIN32)
    target_include_directories(Triangle PRIVATE
        "${ATOM_ROOT}/3rdParty/packages/RapidJSON-1.1.0-rev1-multiplatform/RapidJSON/include"
        "${ATOM_ROOT}/AtomEngine/Framework/AzCore"
        "${ATOM_ROOT}/AtomEngine/Framework/AzCore/Platform/Windows"
        "${ATOM_ROOT}/AtomEngine/Framework/AzFramework"
        "${ATOM_ROOT}/AtomEngine/Framework/AzGameFramework"
        "${ATOM_ROOT}/AtomEngine/Framework/AtomCore"
        "${ATOM_ROOT}/Atom/Bootstrap/Code/Include"
        "${ATOM_ROOT}/Atom/AtomCore/Code/Include"
        "${ATOM_ROOT}/Atom/RPI/Code/Include"
        "${ATOM_ROOT}/Atom/RHI/Code/Include"
        "${ATOM_ROOT}/Atom/Feature/Common/Code/Include"
    )
    target_link_libraries(Triangle PRIVATE
        "${LIB_BUILD_DIR}/AzCore.lib"
        "${LIB_BUILD_DIR}/AzFramework.lib"
        "${LIB_BUILD_DIR}/AzFramework.NativeUI.lib"
        "${LIB_BUILD_DIR}/AzGameFramework.lib"
        "${LIB_BUILD_DIR}/AtomCore.lib"
        "${LIB_BUILD_DIR}/Atom_RHI.Public.lib"
        "${LIB_BUILD_DIR}/Atom_RHI.Reflect.lib"
        "${LIB_BUILD_DIR}/Atom_RPI.Public.lib"
        "${LIB_BUILD_DIR}/Atom_Bootstrap.lib"
        "${LIB_BUILD_DIR}/Atom_Feature_Common.Public.lib"
    )
    if(MSVC)
        target_compile_definitions(Triangle PRIVATE
            _ENABLE_EXTENDED_ALIGNED_STORAGE
        )
        target_compile_options(Triangle PRIVATE
            /permissive-
            /Zc:__cplusplus
            /Zc:preprocessor
            /wd5105
            /FS
        )
    endif()
endif()

if(UNIX)
    target_include_directories(Triangle PRIVATE
        "${ATOM_ROOT}/3rdParty/packages/RapidJSON-1.1.0-rev1-multiplatform/RapidJSON/include"
        "${ATOM_ROOT}/AtomEngine/Framework/AzCore"
        "${ATOM_ROOT}/AtomEngine/Framework/AzCore/Platform/Linux"
        "${ATOM_ROOT}/AtomEngine/Framework/AzFramework"
        "${ATOM_ROOT}/AtomEngine/Framework/AzGameFramework"
        "${ATOM_ROOT}/AtomEngine/Framework/AtomCore"
        "${ATOM_ROOT}/Atom/Bootstrap/Code/Include"
        "${ATOM_ROOT}/Atom/AtomCore/Code/Include"
        "${ATOM_ROOT}/Atom/RPI/Code/Include"
        "${ATOM_ROOT}/Atom/RHI/Code/Include"
        "${ATOM_ROOT}/Atom/Feature/Common/Code/Include"
    )
    target_link_directories(Triangle PRIVATE "${BIN_BUILD_DIR}")
    target_link_libraries(Triangle PRIVATE
        AzCore
        AzFramework
        AzFramework.NativeUI
        "${LIB_BUILD_DIR}/libAzGameFramework.a"
        "${LIB_BUILD_DIR}/libAtomCore.a"
        Atom_RHI.Public
        Atom_RHI.Reflect
        Atom_RPI.Public
        Atom_Bootstrap
        Atom_Feature_Common.Public
        pthread
        dl
    )
    target_compile_options(Triangle PRIVATE -Wno-attributes)
endif()

if(WIN32)
    foreach(DLL_NAME
        Atom_Bootstrap.dll
        Atom_Component_DebugCamera.dll
        Atom_Feature_Common.dll
        Atom_Feature_Common.Public.dll
        Atom_Feature_Common.Headless.dll
        Atom_RHI.Private.dll
        Atom_RHI.Public.dll
        Atom_RHI.Reflect.dll
        Atom_RHI_DX12.Private.dll
        Atom_RHI_Metal.Private.dll
        Atom_RHI_Null.Private.dll
        Atom_RHI_Vulkan.Private.dll
        Atom_RPI.Private.dll
        Atom_RPI.Public.dll
        AzCore.dll
        AzFramework.dll
        AzFramework.NativeUI.dll
        ImGui.dll
        ImGui.imguilib.dll
        LmbrCentral.dll
        Profiler.dll
    )
        add_custom_command(TARGET Triangle POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${DLL_BUILD_DIR}/${DLL_NAME}"
                "${EXE_DEST_DIR}/${DLL_NAME}"
        )
    endforeach()
endif()
