#!/usr/bin/env python3
"""Post-export fixer for LVGL Pro 9.6 C output.

The editor emits, at the start of every screen create function:

    lv_obj_t * screen_home = screen_home;      // self-initialised -> indeterminate

That shadows the real `extern` pointer created by `tuya_home_os_init_gen()` and
leaves the screen empty (white panel on the board, children=0). Removing the
declaration makes the function use the extern pointer, which is what init_gen
allocated.

Run after every Ctrl+E export:

    python tuya_home_os_lvgl/tools/fix_export.py
"""
import glob
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PATTERN = re.compile(r'^[ \t]*lv_obj_t \* (\w+) = \1;\n', re.M)


def main():
    changed = 0
    for path in glob.glob(os.path.join(ROOT, "**", "*_gen.c"), recursive=True):
        with open(path, encoding="utf-8") as f:
            source = f.read()
        fixed = PATTERN.sub("", source)
        if fixed != source:
            with open(path, "w", encoding="utf-8", newline="\n") as f:
                f.write(fixed)
            changed += 1
    print(f"fix_export: removed self-shadowing screen declarations in {changed} file(s)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
