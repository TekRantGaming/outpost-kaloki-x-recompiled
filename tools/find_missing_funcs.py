"""Finds code that is only reached indirectly (data pointers, lis/addi pairs)
and that ReXGlue's analysis did not register as a function, and writes
[functions] entries for the codegen manifest (okx/missing_funcs.toml).

Inputs: the loaded, title updated guest image (OKX_DUMP_IMAGE=<file> in a test
run), and the generated folder (known function starts in
codegen.partition.json, jump table labels in the recomp sources, import thunks
in the init source). Candidates are leads, not proof: each is a code address
that something points at, preceded by an end of function.

python tools/find_missing_funcs.py <image.bin> okx/generated/default okx/missing_funcs.toml
"""
import glob
import json
import os
import re
import struct
import sys

IMAGE_BASE = 0x82000000


def main(image_path, generated, out_path):
    img = open(image_path, "rb").read()

    def word(addr):
        return struct.unpack_from(">I", img, addr - IMAGE_BASE)[0]

    def is_terminator(w):
        if w in (0x4E800020, 0x4E800420):  # blr, bctr
            return True
        if (w >> 26) == 18 and (w & 3) == 0:  # b target
            return True
        return w == 0  # padding

    pch = open(os.path.join(generated, "outpost_kaloki_x_pch.h"), encoding="utf-8").read()
    text_start = int(re.search(r"REX_CODE_BASE (0x[0-9A-Fa-f]+)", pch).group(1), 16)
    text_end = text_start + int(re.search(r"REX_CODE_SIZE (0x[0-9A-Fa-f]+)", pch).group(1), 16)

    known = {int(k, 16) for k in json.load(open(os.path.join(generated, "codegen.partition.json")))["assignments"]}
    labels = set()
    for f in glob.glob(os.path.join(generated, "*_recomp.*.cpp")):
        labels.update(int(m, 16) for m in re.findall(r"^loc_([0-9A-F]{8}):", open(f, encoding="utf-8").read(), re.M))
    init = open(glob.glob(os.path.join(generated, "*_init.cpp"))[0], encoding="utf-8").read()
    thunks = [int(m, 16) for m in re.findall(r"\{ 0x([0-9A-F]{8}), __imp__", init)]
    thunk_start = min(thunks) if thunks else text_end

    def in_text(v):
        return text_start <= v < thunk_start and (v & 3) == 0

    refs = {}
    # 1. Pointers in data (outside the code).
    for a in range(IMAGE_BASE, IMAGE_BASE + len(img) - 3, 4):
        if text_start <= a < text_end:
            continue
        v = word(a)
        if in_text(v):
            refs.setdefault(v, "data ptr @0x%08X" % a)
    # 2. lis rX,hi ; addi/ori rY,rX,lo in code.
    lis = [None] * 32
    for a in range(text_start, text_end, 4):
        w = word(a)
        op, rd, ra = w >> 26, (w >> 21) & 31, (w >> 16) & 31
        if op == 15 and ra == 0:
            lis[rd] = (w & 0xFFFF) << 16
            continue
        if op in (14, 24) and lis[ra] is not None:
            lo = w & 0xFFFF
            v = (lis[ra] + (lo - 0x10000 if lo & 0x8000 else lo)) & 0xFFFFFFFF if op == 14 else lis[ra] | lo
            if in_text(v):
                refs.setdefault(v, "lis/addi @0x%08X" % a)
        if is_terminator(w):
            lis = [None] * 32

    cands = sorted(t for t in refs if t not in known and t not in labels and is_terminator(word(t - 4)) and word(t) != 0)
    starts = sorted(known | set(cands))
    lines = [
        "# Functions only reached indirectly in the title update's code (0.0.2.1), found by",
        "# tools/find_missing_funcs.py in the loaded image. Leads checked by booting and playing.",
        "[functions]",
    ]
    import bisect
    for c in cands:
        i = bisect.bisect_right(starts, c)
        nxt = starts[i] if i < len(starts) else text_end
        end = c
        while end < nxt and word(end) != 0:
            end += 4
        lines.append("0x%08X = { end = 0x%08X }  # %s" % (c, end, refs[c]))
    open(out_path, "w", newline="\n").write("\n".join(lines) + "\n")
    print("known=%d labels=%d code-refs=%d missing=%d thunks from 0x%08X" % (len(known), len(labels), len(refs), len(cands), thunk_start))


if __name__ == "__main__":
    main(*sys.argv[1:4])
