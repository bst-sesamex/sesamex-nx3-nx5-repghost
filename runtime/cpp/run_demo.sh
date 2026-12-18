#!/bin/sh
set -e

SCRIPT_DIR=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
cd "$SCRIPT_DIR"

detect_platform() {
    if [ -n "${BST_PLATFORM:-}" ]; then
        echo "$BST_PLATFORM" | tr '[:upper:]' '[:lower:]'
        return
    fi
    _info=""
    for _f in /proc/device-tree/compatible /proc/device-tree/model /etc/os-release; do
        [ -r "$_f" ] && _info="$_info $(tr '\000' ' ' < "$_f" 2>/dev/null || true)"
    done
    _info="$_info $(uname -a 2>/dev/null || true)"
    case "$(printf '%s' "$_info" | tr '[:upper:]' '[:lower:]')" in
        *a1000*) echo "a1000" ;;
        *)       echo "c1200" ;;
    esac
}

PLATFORM=""
if [ "${1:-}" = "a1000" ] || [ "${1:-}" = "-A1000" ] || [ "${1:-}" = "-a1000" ]; then
    PLATFORM="a1000"; shift
elif [ "${1:-}" = "c1200" ] || [ "${1:-}" = "-C1200" ] || [ "${1:-}" = "-c1200" ]; then
    PLATFORM="c1200"; shift
else
    PLATFORM=$(detect_platform)
fi

BIN=""
for cand in \
    "$SCRIPT_DIR/../prebuild/repghost-$PLATFORM" \
    "$SCRIPT_DIR/repghost-$PLATFORM" \
    "$SCRIPT_DIR/build-$PLATFORM/repghost"; do
    if [ -x "$cand" ]; then
        BIN="$cand"
        break
    fi
done
if [ -z "$BIN" ]; then
    echo "repghost-$PLATFORM binary not found. Run ./build.sh $PLATFORM in SDK container first." >&2
    exit 1
fi

MODEL_ROOT="$SCRIPT_DIR/../../model/$PLATFORM"
IMG="$SCRIPT_DIR/../../test_data/bus.jpg"
mkdir -p "$SCRIPT_DIR/output"

if [ "${1:-}" = "--all" ]; then
    for v in repghost_0_5x repghost_0_58x repghost_0_8x repghost_1_0x repghost_1_11x repghost_1_3x repghost_1_5x repghost_2_0x; do
        echo "============== Running RepGhost ($v, $PLATFORM) =============="
        "$BIN" -i "$IMG" -m "$MODEL_ROOT/${v}-$PLATFORM" -o "$SCRIPT_DIR/output/bus_${v}.jpg" -w 5 -n 20
    done
else
    VARIANT="${1:-repghost_1_0x}"
    echo "============== Running RepGhost ($VARIANT, $PLATFORM) =============="
    "$BIN" -i "$IMG" -m "$MODEL_ROOT/${VARIANT}-$PLATFORM" -o "$SCRIPT_DIR/output/bus_cls.jpg" -w 5 -n 20
fi
