#!/usr/bin/env python3
"""Audit the LVGL Pro project for design-system drift.

Reports, per file:
  - raw hex colours that are not routed through globals tokens
  - hardcoded font names (should come from globals)
  - interactive components without a pressed style
  - screens without a dark-mode style binding
  - style names referenced but never defined

Exit code 1 when something needs attention, so CI / a pre-commit hook can use it.
"""
import glob
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
HEX = re.compile(r'0x[0-9A-Fa-f]{6,8}\b')
STYLE_REF = re.compile(r'<style\s+name="([^"]+)"')
STYLE_DEF = re.compile(r'<style\s+name="([^"]+)"')
FONT_ATTR = re.compile(r'(?:style_)?text_font="([^"{]+)"')

# Procedural art is data, not design-system drift; the lock screen is intentionally dark-only.
HEX_ALLOWLIST = {"components/bayer_wallpaper.xml", "components/split_curtain_dimmer.xml"}
DARK_EXEMPT = {"screens/screen_lock.xml"}


def load(path):
    with open(path, encoding="utf-8") as f:
        return f.read()


def duplicate_variant_options(root):
    """Two components sharing an option name make a bare option reference ambiguous."""
    owners = {}
    dups = {}
    for path in glob.glob(os.path.join(root, "components", "*.xml")):
        xml = load(path)
        for m in re.finditer(r'<variant\s+name="([^"]+)"\s+options="([^"]+)"', xml):
            for opt in m.group(2).split():
                if opt in owners and owners[opt] != os.path.basename(path):
                    dups.setdefault(opt, {owners[opt]}).add(os.path.basename(path))
                owners[opt] = os.path.basename(path)
    return dups


def main():
    globals_xml = load(os.path.join(ROOT, "globals.xml"))
    global_styles = set(STYLE_DEF.findall(globals_xml))
    fonts = set(re.findall(r'<bin\s+name="([^"]+)"', globals_xml)) | set(
        re.findall(r'<tiny_ttf\s+name="([^"]+)"', globals_xml)
    )

    # The editor's style exporter rejects int|% style props inside <styles>.
    unsafe = []
    for i, line in enumerate(globals_xml.splitlines(), 1):
        if "transform_scale" in line:
            unsafe.append((i, line.strip()))

    dups = duplicate_variant_options(ROOT)
    if dups:
        print("NOTE: shared variant option names (fine for static attrs, risky in expressions):")
        for opt, files in sorted(dups.items()):
            print(f"  {opt}: {', '.join(sorted(files))}")
        print()

    problems = 0
    rows = []
    for path in sorted(glob.glob(os.path.join(ROOT, "components", "*.xml")) + glob.glob(os.path.join(ROOT, "screens", "*.xml"))):
        rel = os.path.relpath(path, ROOT)
        xml = load(path)
        local_styles = set(STYLE_REF.findall(xml))
        unknown = sorted(
            s for s in STYLE_REF.findall(xml) if s not in global_styles and s not in local_styles
        )
        bad_fonts = sorted({f for f in FONT_ATTR.findall(xml) if f not in fonts})
        hexes = HEX.findall(xml)
        interactive = 'extends="lv_button"' in xml
        has_press = "pressed" in xml
        is_screen = rel.startswith("screens")
        has_dark = "subject_theme_dark" in xml

        notes = []
        if unknown:
            notes.append("undefined styles: " + ", ".join(unknown))
        if bad_fonts:
            notes.append("unknown fonts: " + ", ".join(bad_fonts))
        if interactive and not has_press:
            notes.append("no pressed state")
        if is_screen and not has_dark and rel.replace(chr(92), "/") not in DARK_EXEMPT:
            notes.append("no dark binding")
        if len(hexes) > 8 and rel.replace(chr(92), "/") not in HEX_ALLOWLIST:
            notes.append(f"{len(hexes)} raw hex colours")

        rows.append((rel, len(hexes), "; ".join(notes)))
        if unknown or bad_fonts or (interactive and not has_press) or (is_screen and not has_dark and rel.replace(chr(92), '/') not in DARK_EXEMPT) or (len(hexes) > 8 and rel.replace(chr(92), '/') not in HEX_ALLOWLIST):
            problems += 1

    print(f"{'file':44} {'hex':>4}  notes")
    for rel, n, notes in rows:
        print(f"{rel:44} {n:>4}  {notes}")

    if unsafe:
        print("EXPORTER-UNSAFE STYLE PROPS (int|% in globals):")
        for i, line in unsafe:
            print(f"  globals.xml:{i}: {line}")
        print()

    print()
    total_hex = sum(n for _, n, _ in rows)
    print(f"files: {len(rows)}   raw hex: {total_hex}   flagged: {problems}")
    return 1 if (problems or unsafe) else 0


if __name__ == "__main__":
    sys.exit(main())
