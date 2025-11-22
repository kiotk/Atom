@echo off
REM One level above this script
cd /d "%~dp0.."

REM Set build type
set BUILD_TYPE=Debug

set JOBS=%1
if "%JOBS%"=="" set JOBS=4

cmake --build build/windows --config %BUILD_TYPE% --target Atom_Bootstrap -- /m:%JOBS%
cmake --build build/windows --config %BUILD_TYPE% --target Atom_Component_DebugCamera -- /m:%JOBS%
cmake --build build/windows --config %BUILD_TYPE% --target Atom_Feature_Common -- /m:%JOBS%
cmake --build build/windows --config %BUILD_TYPE% --target Atom_Feature_Common.Headless -- /m:%JOBS%
cmake --build build/windows --config %BUILD_TYPE% --target Atom_RHI.Private -- /m:%JOBS%
cmake --build build/windows --config %BUILD_TYPE% --target Atom_RHI.Public -- /m:%JOBS%
cmake --build build/windows --config %BUILD_TYPE% --target Atom_RHI.Reflect -- /m:%JOBS%
cmake --build build/windows --config %BUILD_TYPE% --target Atom_RHI_DX12.Private -- /m:%JOBS%
cmake --build build/windows --config %BUILD_TYPE% --target Atom_RHI_Metal.Private -- /m:%JOBS%
cmake --build build/windows --config %BUILD_TYPE% --target Atom_RHI_Null.Private -- /m:%JOBS%
cmake --build build/windows --config %BUILD_TYPE% --target Atom_RHI_Vulkan.Private -- /m:%JOBS%
cmake --build build/windows --config %BUILD_TYPE% --target Atom_RPI.Private -- /m:%JOBS%
cmake --build build/windows --config %BUILD_TYPE% --target Atom_RPI.Public -- /m:%JOBS%
cmake --build build/windows --config %BUILD_TYPE% --target AudioSystem -- /m:%JOBS%
cmake --build build/windows --config %BUILD_TYPE% --target AzCore -- /m:%JOBS%
cmake --build build/windows --config %BUILD_TYPE% --target AzCoreTestDLL -- /m:%JOBS%
cmake --build build/windows --config %BUILD_TYPE% --target AzFramework -- /m:%JOBS%
cmake --build build/windows --config %BUILD_TYPE% --target AzFramework.NativeUI -- /m:%JOBS%
cmake --build build/windows --config %BUILD_TYPE% --target AzGameFramework -- /m:%JOBS%
cmake --build build/windows --config %BUILD_TYPE% --target ImGui -- /m:%JOBS%
cmake --build build/windows --config %BUILD_TYPE% --target ImGui.imguilib -- /m:%JOBS%
cmake --build build/windows --config %BUILD_TYPE% --target LmbrCentral -- /m:%JOBS%
cmake --build build/windows --config %BUILD_TYPE% --target Profiler -- /m:%JOBS%
