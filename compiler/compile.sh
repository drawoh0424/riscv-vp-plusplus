#!/usr/bin/env bash
# Quantize and compile one model in models/<name>/ into NPU instruction binaries.
# The five files the simulator needs end up at:
#   build/<name>/compiler_output/QuantizedSubGraph_*/debug_info/
#
# Usage: ./compile.sh [model]
# Default model is custom-cnn.
# The NDK image must already be loaded:
#   docker load -i docker/ndk-pi2star-cuda11.3.tar.gz

set -euo pipefail

ROOT="$(cd "$(dirname "$0")" && pwd)"
MODEL="${1:-custom-cnn}"
IMAGE="${NDK_IMAGE:-ndk:pi2star-cuda11.3}"
EXPORT="$ROOT/models/$MODEL/export.py"
BUILD_HOST="$ROOT/build/$MODEL"

if [ ! -f "$EXPORT" ]; then
  echo "missing $EXPORT" >&2
  exit 1
fi

if docker info >/dev/null 2>&1; then
  DOCKER=(docker)
  HOST_MOUNT="$ROOT"
else
  DOCKER=(docker.exe)
  HOST_MOUNT="$(wslpath -w "$ROOT" | tr '\\' '/')"
fi

if ! "${DOCKER[@]}" image inspect "$IMAGE" >/dev/null 2>&1; then
  echo "Docker image $IMAGE is not loaded." >&2
  echo "Load it with: docker load -i $ROOT/docker/ndk-pi2star-cuda11.3.tar.gz" >&2
  exit 1
fi

# Paths below are inside the container. compiler/ is mounted at /workspace.
WORK_DIR="/workspace/build/$MODEL"
ONNX="$WORK_DIR/$MODEL.onnx"

"${DOCKER[@]}" run --rm \
  -v "${HOST_MOUNT}:/workspace" \
  "$IMAGE" \
  /bin/bash -lc "
set -euo pipefail
source /opt/conda/etc/profile.d/conda.sh
conda activate base
export PATH=/opt/conda/bin:/root/.ndk_env/onnx2nrt/bin:/root/.ndk_env/dst/bin:\$PATH
export LD_LIBRARY_PATH=/root/.ndk_env/dst/lib:/root/.ndk_env/onnx2nrt/lib:\${LD_LIBRARY_PATH:-}

rm -rf ${WORK_DIR}
mkdir -p ${WORK_DIR}
python /workspace/models/$MODEL/export.py ${ONNX}

nquantizer-cli quantize ${ONNX} -w ${WORK_DIR} -n 8 --device cpu --npu-v1
ncompiler-cli -w ${WORK_DIR} -s True
chown -R $(id -u):$(id -g) ${WORK_DIR}

echo '==== debug_info ===='
find ${WORK_DIR} -path '*/compiler_output/*/debug_info/*' -type f | sort
"

mapfile -t INST_BINS < <(find "$BUILD_HOST/compiler_output" -type f -name inst.rtl.bin | sort)
if [ "${#INST_BINS[@]}" -ne 1 ]; then
  echo "expected one inst.rtl.bin under $BUILD_HOST/compiler_output, found ${#INST_BINS[@]}" >&2
  exit 1
fi
python3 "$ROOT/pack_mram.py" "$(dirname "${INST_BINS[0]}")" -o "$BUILD_HOST/$MODEL.mram.bin"

echo "output directory: $BUILD_HOST"
