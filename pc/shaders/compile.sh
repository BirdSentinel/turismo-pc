#!/bin/sh
# Regenerates the embedded SPIR-V headers (*.spv.h) of the Vulkan renderer.
# Needs glslangValidator (Vulkan SDK, or RenderDoc's plugins/spirv folder):
#   GLSLANG=/path/to/glslangValidator sh pc/shaders/compile.sh
set -e
cd "$(dirname "$0")"
GLSLANG=${GLSLANG:-glslangValidator}
for shader in raster.comp bin.comp bin_ballot.comp present.vert present.frag; do
    name=$(echo "$shader" | tr . _)
    "$GLSLANG" -V --target-env vulkan1.2 --vn "spv_$name" -o "$shader.spv.h" "$shader"
done
