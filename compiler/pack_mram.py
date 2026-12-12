#!/usr/bin/env python3
"""Pack a compiler debug_info directory into an MRAM image for sw/npu/main.

The image is what npu32-vp loads at 0x60000000. Its descriptor matches
runtime_task_desc_t in sw/npu/main.c, including the checksum.
"""

import argparse
import struct
import sys
from pathlib import Path

MRAM_BASE = 0x60000000
IO_ADDR = MRAM_BASE + 0x10000
ALIGN = 0x1000
MAGIC = 0x4E505554  # "NPUT"
VERSION = 3
DESC_BYTES = 19 * 4

ELEM_BYTES = {
    "int8": 1,
    "uint8": 1,
    "int16": 2,
    "uint16": 2,
    "int32": 4,
    "uint32": 4,
    "float32": 4,
    "float": 4,
}


def align_up(value, alignment=ALIGN):
    return (value + alignment - 1) & ~(alignment - 1)


def checksum(words):
    """Same mix as runtime_desc_checksum, over every word except the last."""
    mixed = 0x9E3779B9
    for word in words[:-1]:
        mixed ^= (
            word + 0x7F4A7C15 + ((mixed << 6) & 0xFFFFFFFF) + (mixed >> 2)
        ) & 0xFFFFFFFF
        mixed &= 0xFFFFFFFF
    return mixed


def parse_info(text):
    scalars = {}
    sections = {"input_info": [], "output_info": []}
    section = None
    tensor = None
    in_shape = False

    for raw in text.splitlines():
        if not raw.strip() or raw.lstrip().startswith("#"):
            continue
        indent = len(raw) - len(raw.lstrip(" "))
        line = raw.strip()

        if indent == 0 and line.endswith(":") and not line.startswith("-"):
            key = line[:-1]
            section = key if key in sections else None
            tensor = None
            in_shape = False
            continue

        if section is None and ":" in line and indent == 0:
            key, value = line.split(":", 1)
            scalars[key.strip()] = int(value.strip())
            continue

        if section is None:
            continue

        if line.startswith("- name:"):
            tensor = {"name": line.split(":", 1)[1].strip(), "shape": []}
            sections[section].append(tensor)
            in_shape = False
            continue
        if tensor is None:
            continue
        if line == "shape:":
            in_shape = True
            continue
        if in_shape and line.startswith("- "):
            tensor["shape"].append(int(line[2:].strip()))
            continue
        in_shape = False
        if line.startswith("type:"):
            tensor["type"] = line.split(":", 1)[1].strip()
        elif line.startswith("addr:"):
            tensor["addr"] = int(line.split(":", 1)[1].strip())

    return scalars, sections["input_info"], sections["output_info"]


def read_exact(path):
    data = path.read_bytes()
    if not data:
        raise SystemExit(f"{path} is empty")
    return data


def tensor_bytes(tensor):
    if "shape" not in tensor or "type" not in tensor or "addr" not in tensor:
        raise SystemExit(f"tensor {tensor.get('name', '?')} is missing shape, type, or addr")
    elem = ELEM_BYTES.get(tensor["type"])
    if elem is None:
        raise SystemExit(f"unsupported tensor type {tensor['type']}")
    count = 1
    for dim in tensor["shape"]:
        count *= dim
    return count * elem


def pack(debug_dir, output):
    debug_dir = debug_dir.resolve()
    info_path = debug_dir / "info.yaml"
    scalars, inputs, outputs = parse_info(info_path.read_text())
    if not inputs or not outputs:
        raise SystemExit(f"{info_path} has no input_info or output_info")

    if "total_ddr_size" in scalars:
        io_size = scalars["total_ddr_size"]
    elif "total_io_size" in scalars:
        io_size = scalars["total_io_size"]
    else:
        raise SystemExit(f"{info_path} has neither total_ddr_size nor total_io_size")

    inst = read_exact(debug_dir / "inst.rtl.bin")
    weight = read_exact(debug_dir / "wgt.rtl.bin")
    feature_in = read_exact(debug_dir / "fmp.in.rtl.bin")
    expected = read_exact(debug_dir / "fmp.out.rtl.bin")

    in0 = inputs[0]
    out0 = outputs[0]
    if in0["addr"] + len(feature_in) > io_size:
        raise SystemExit("fmp.in.rtl.bin does not fit at input addr inside the IO region")
    output_bytes = tensor_bytes(out0)
    if out0["addr"] >= io_size or output_bytes > io_size - out0["addr"]:
        raise SystemExit("output tensor does not fit inside the IO region")
    if len(expected) <= out0["addr"]:
        raise SystemExit("fmp.out.rtl.bin is smaller than the output offset")
    output_size = min(output_bytes, len(expected) - out0["addr"], io_size - out0["addr"])
    if output_size == 0:
        raise SystemExit("output compare size is zero")

    inst_addr = align_up(IO_ADDR + io_size)
    weight_addr = align_up(inst_addr + len(inst))
    expected_addr = align_up(weight_addr + len(weight))
    image_end = expected_addr + len(expected)
    image_size = image_end - MRAM_BASE

    image = bytearray(image_size)
    io_off = IO_ADDR - MRAM_BASE
    image[io_off + in0["addr"] : io_off + in0["addr"] + len(feature_in)] = feature_in

    def place(addr, blob):
        off = addr - MRAM_BASE
        image[off : off + len(blob)] = blob

    place(inst_addr, inst)
    place(weight_addr, weight)
    place(expected_addr, expected)

    words = [
        MAGIC,
        VERSION,
        DESC_BYTES,
        IO_ADDR,
        IO_ADDR + out0["addr"],
        io_size,
        inst_addr,
        weight_addr,
        len(inst),
        len(weight),
        in0["addr"],
        expected_addr,
        out0["addr"],
        output_size,
        align_up(image_end),  # dbg_addr, unused
        0,  # dbg_size
        0,  # prof_size
        image_size,
        0,
    ]
    words[-1] = checksum(words)
    place(MRAM_BASE, struct.pack("<" + "I" * len(words), *words))

    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_bytes(image)
    print(f"wrote {output} ({len(image)} bytes)")
    print(f"io=0x{IO_ADDR:08x} size={io_size} inst=0x{inst_addr:08x} weight=0x{weight_addr:08x}")
    print(f"golden=0x{expected_addr:08x} output_offset={out0['addr']} output_bytes={output_size}")


def main():
    parser = argparse.ArgumentParser(description="Pack NPU debug_info into an MRAM image")
    parser.add_argument("debug_dir", type=Path, help="directory containing info.yaml and the four .bin files")
    parser.add_argument("-o", "--output", type=Path, required=True, help="MRAM image to write")
    args = parser.parse_args()
    try:
        pack(args.debug_dir, args.output)
    except FileNotFoundError as exc:
        raise SystemExit(f"missing {exc.filename}") from exc


if __name__ == "__main__":
    sys.exit(main())
