#!/bin/sh

SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
cd "$SCRIPT_DIR/.." || exit 1

# Set build type
BUILD_TYPE=Debug

JOBS=${1:-4}

cmake --build build/linux --config "$BUILD_TYPE" --target Atom_Bootstrap -- -j"$JOBS"
cmake --build build/linux --config "$BUILD_TYPE" --target Atom_Component_DebugCamera -- -j"$JOBS"
cmake --build build/linux --config "$BUILD_TYPE" --target Atom_Feature_Common -- -j"$JOBS"
cmake --build build/linux --config "$BUILD_TYPE" --target Atom_Feature_Common.Headless -- -j"$JOBS"
cmake --build build/linux --config "$BUILD_TYPE" --target Atom_RHI.Private -- -j"$JOBS"
cmake --build build/linux --config "$BUILD_TYPE" --target Atom_RHI.Public -- -j"$JOBS"
cmake --build build/linux --config "$BUILD_TYPE" --target Atom_RHI.Reflect -- -j"$JOBS"
cmake --build build/linux --config "$BUILD_TYPE" --target Atom_RHI_DX12.Private -- -j"$JOBS"
cmake --build build/linux --config "$BUILD_TYPE" --target Atom_RHI_Metal.Private -- -j"$JOBS"
cmake --build build/linux --config "$BUILD_TYPE" --target Atom_RHI_Null.Private -- -j"$JOBS"
cmake --build build/linux --config "$BUILD_TYPE" --target Atom_RHI_Vulkan.Private -- -j"$JOBS"
cmake --build build/linux --config "$BUILD_TYPE" --target Atom_RPI.Private -- -j"$JOBS"
cmake --build build/linux --config "$BUILD_TYPE" --target Atom_RPI.Public -- -j"$JOBS"
cmake --build build/linux --config "$BUILD_TYPE" --target AudioSystem -- -j"$JOBS"
cmake --build build/linux --config "$BUILD_TYPE" --target AzCore -- -j"$JOBS"
cmake --build build/linux --config "$BUILD_TYPE" --target AzCoreTestDLL -- -j"$JOBS"
cmake --build build/linux --config "$BUILD_TYPE" --target AzFramework -- -j"$JOBS"
cmake --build build/linux --config "$BUILD_TYPE" --target AzFramework.NativeUI -- -j"$JOBS"
cmake --build build/linux --config "$BUILD_TYPE" --target AzGameFramework -- -j"$JOBS"
cmake --build build/linux --config "$BUILD_TYPE" --target ImGui -- -j"$JOBS"
cmake --build build/linux --config "$BUILD_TYPE" --target ImGui.imguilib -- -j"$JOBS"
cmake --build build/linux --config "$BUILD_TYPE" --target LmbrCentral -- -j"$JOBS"
cmake --build build/linux --config "$BUILD_TYPE" --target Profiler -- -j"$JOBS"
