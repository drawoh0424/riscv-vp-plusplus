"""Export a 3-layer Conv+ReLU network to ONNX for the NPUv1 compiler.

Input is 1x3x32x32. The output path is the first argument, so the ONNX file
lands in compiler/build/ and not next to this script.
"""
import sys
from pathlib import Path

import onnx
import torch
import torch.nn as nn

OPSET = 13
INPUT_SHAPE = (1, 3, 32, 32)
SEED = 2026


class CustomEdgeEnhanceNet(nn.Module):
    """Tiny feature extractor: 3x32x32 -> 4x16x16."""

    def __init__(self):
        super().__init__()
        self.conv_in = nn.Conv2d(3, 8, kernel_size=3, padding=1, bias=True)
        self.conv_mid = nn.Conv2d(8, 16, kernel_size=3, padding=1, bias=True)
        self.conv_out = nn.Conv2d(16, 4, kernel_size=3, stride=2, padding=1, bias=True)
        self.relu = nn.ReLU(inplace=False)

    def forward(self, x):
        x = self.relu(self.conv_in(x))
        x = self.relu(self.conv_mid(x))
        x = self.relu(self.conv_out(x))
        return x


def main():
    if len(sys.argv) != 2:
        raise SystemExit(f"usage: {sys.argv[0]} OUTPUT.onnx")
    out = Path(sys.argv[1])
    out.parent.mkdir(parents=True, exist_ok=True)

    torch.manual_seed(SEED)
    model = CustomEdgeEnhanceNet().eval()
    dummy = torch.randn(*INPUT_SHAPE)
    torch.onnx.export(
        model,
        dummy,
        str(out),
        input_names=["input"],
        output_names=["output"],
        opset_version=OPSET,
    )
    parsed = onnx.load(str(out))
    onnx.checker.check_model(parsed)
    print(f"saved {out}")
    print(f"ir_version={parsed.ir_version} opset={OPSET} seed={SEED}")
    print(f"input={INPUT_SHAPE}  bytes={out.stat().st_size}")
    print("nodes:")
    for node in parsed.graph.node:
        print(f"  {node.op_type} {list(node.input)} -> {list(node.output)}")
    print("initializers:")
    for init in parsed.graph.initializer:
        print(f"  {init.name}  shape={list(init.dims)}")


if __name__ == "__main__":
    main()
