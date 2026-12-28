param(
  [ValidateSet("arm64-v8a","armeabi-v7a","all")][string]$Abi = "arm64-v8a",
  [string]$BuildRoot = "build",
  [string]$AndroidPlatform = "android-28",
  [string]$NdkHome = "",
  [string]$Generator = "Ninja"
)
$ErrorActionPreference = "Stop"
$root = Resolve-Path (Join-Path (Split-Path -Parent $MyInvocation.MyCommand.Path) "..")
function Resolve-Ndk {
  if ($NdkHome -and (Test-Path $NdkHome)) { return (Resolve-Path $NdkHome).Path }
  if ($env:ANDROID_HOME -and (Test-Path (Join-Path $env:ANDROID_HOME "ndk/28.2.13676358"))) { return (Join-Path $env:ANDROID_HOME "ndk/28.2.13676358") }
  if ($env:ANDROID_NDK_HOME -and (Test-Path $env:ANDROID_NDK_HOME)) { return $env:ANDROID_NDK_HOME }
  throw "Android NDK not found"
}
function Build-One([string]$targetAbi) {
  $ndk = Resolve-Ndk
  $configBuild = Join-Path $root "$BuildRoot-config"
  cmake -S $root -B $configBuild -G $Generator
  cmake --build $configBuild --target levi_generate_config
  $configDir = (Resolve-Path (Join-Path $configBuild "generated-config")).Path -replace "\\","/"
  $build = Join-Path $root "$BuildRoot-$targetAbi"
  cmake -S $root -B $build -G $Generator -DCMAKE_TOOLCHAIN_FILE="$(Join-Path $ndk 'build/cmake/android.toolchain.cmake')" -DANDROID_ABI="$targetAbi" -DANDROID_PLATFORM="$AndroidPlatform" -DANDROID_STL="c++_shared" -DLEVI_PACKAGE_CONFIG_DIR="$configDir"
  cmake --build $build --target levi_package
}
if ($Abi -eq "all") { Build-One "arm64-v8a"; Build-One "armeabi-v7a" } else { Build-One $Abi }
