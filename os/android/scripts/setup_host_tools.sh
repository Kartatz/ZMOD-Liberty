#!/bin/bash
# Host shader tools the gta4-native override cache needs at build time.
#   - DXC: the copy bundled in tools/XenosRecomp (1.8.2407) crashes on the
#     Bink pixel shaders, so a newer official release is used.
#   - glslangValidator: GLSL overrides (motion blur).
#   - spirv-val ships with the NDK and needs no download.
# Everything lands in out/host-tools inside the repository.
set -euo pipefail
. "$(dirname "$0")/env.sh"
DEST="$REPO/out/host-tools"
mkdir -p "$DEST"
cd "$DEST"

case "$(uname -s)" in
  MINGW*|MSYS*|CYGWIN*)
    DXC_URL="https://github.com/microsoft/DirectXShaderCompiler/releases/download/v1.9.2609/dxc_2026_09_29.zip"
    GLSLANG_URL="https://github.com/KhronosGroup/glslang/releases/download/16.6.0/glslang-16.6.0-windows-x86_64-release.zip"
    if [ ! -x dxc/bin/x64/dxc.exe ]; then
      curl -fsSL -o dxc.zip "$DXC_URL"
      # The archive uses backslash separators, which unzip mangles.
      powershell -NoProfile -Command "Expand-Archive -Force dxc.zip dxc"
    fi
    if [ ! -x glslang/bin/glslangValidator.exe ]; then
      curl -fsSL -o glslang.zip "$GLSLANG_URL"
      unzip -q -o glslang.zip -d glslang
      cp glslang/bin/glslang.exe glslang/bin/glslangValidator.exe
    fi
    dxc/bin/x64/dxc.exe --version
    glslang/bin/glslangValidator.exe --version | head -1
    ;;
  *)
    DXC_URL="https://github.com/microsoft/DirectXShaderCompiler/releases/download/v1.9.2609/linux_dxc_2026_09_28.x86_x64.tar.gz"
    GLSLANG_URL="https://github.com/KhronosGroup/glslang/releases/download/16.6.0/glslang-16.6.0-linux-x86_64-release.zip"
    if [ ! -x dxc/bin/dxc ]; then
      curl -fsSL -o dxc.tgz "$DXC_URL"
      mkdir -p dxc && tar xzf dxc.tgz -C dxc && rm -f dxc.tgz
    fi
    if [ ! -x glslang/bin/glslangValidator ]; then
      curl -fsSL -o glslang.zip "$GLSLANG_URL"
      unzip -q -o glslang.zip -d glslang && rm -f glslang.zip
    fi
    dxc/bin/dxc --version
    glslang/bin/glslangValidator --version | head -1
    ;;
esac
