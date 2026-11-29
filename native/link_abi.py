"""Adapt only the reserved host stubs in the pinned OW LLVM ABI."""
import pathlib
import re
import sys

SCALAR = {
    "open": 2, "close": 0, "poll": 0, "mouse_x": 0, "mouse_y": 0,
    "mouse_down": 0, "begin": 1, "rect": 5, "present": 0,
    "pixel": 3, "require": 1,
}

def link(ir):
    for name, count in {**SCALAR, "text": 6}.items():
        name = "owui_" + name
        pattern = rf"^define i32 @{name}\(([^)]*)\) \{{\n.*?^\}}\n"
        matches = list(re.finditer(pattern, ir, re.M | re.S))
        if len(matches) != 1:
            raise ValueError(f"expected exactly one host definition: {name}")
        match = matches[0]
        params = match[1].split(", ") if match[1] else []
        types = [p.split(" ")[0] for p in params]
        expected = ["%ow.string"] + ["i32"] * 5 if name == "owui_text" else ["i32"] * count
        if types != expected:
            raise ValueError(f"unexpected host signature: {name}: {types}")
        if name != "owui_text":
            replacement = f"declare i32 @{name}({', '.join(types)})\n"
        else:
            if "define void @__ow_native_string_release(%ow.string " not in ir:
                raise ValueError("unsupported OW string ownership ABI")
            label = params[0].split(" ")[1]
            args = ", ".join(params[1:])
            replacement = (
                "declare i32 @owui_text_utf8(i8*, i32, i32, i32, i32, i32)\n"
                f"define i32 @owui_text({match[1]}) {{\nentry:\n"
                f"  %data = extractvalue %ow.string {label}, 0\n"
                f"  %result = call i32 @owui_text_utf8(i8* %data, {args})\n"
                f"  call void @__ow_native_string_release(%ow.string {label})\n"
                "  ret i32 %result\n}\n"
            )
        ir = ir[:match.start()] + replacement + ir[match.end():]
    return ir

if __name__ == "__main__":
    source, target = map(pathlib.Path, sys.argv[1:])
    target.write_text(link(source.read_text()))
