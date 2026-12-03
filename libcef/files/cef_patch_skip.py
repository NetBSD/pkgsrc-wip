#!/usr/bin/env python3
"""Add 'condition': 'CEF_NETBSD_SKIP' to CEF patches that conflict with
NetBSD pkgsrc patches.  Their changes are applied via zcef_* reconciling
patches instead, so the CEF patcher must skip them to avoid .rej files."""

import sys

SKIP_PATCHES = [
    'gn_config',
    'chrome_runtime',
    'chrome_runtime_views',
    'chrome_browser_dialogs_widget',
    'chrome_browser_policy',
    'crashpad_tp_1995',
    'mac_platform_style_bubble_893292',
]

def main():
    if len(sys.argv) != 2:
        print("usage: cef_patch_skip.py <patch.cfg>", file=sys.stderr)
        sys.exit(1)

    path = sys.argv[1]
    with open(path, 'r') as f:
        content = f.read()

    modified = 0
    for name in SKIP_PATCHES:
        # Handle both "'name': 'x'," (with comma) and "'name': 'x'" (last key, no comma)
        old_comma = "'name': '%s'," % name
        new_comma = "'name': '%s', 'condition': 'CEF_NETBSD_SKIP'," % name
        old_nocomma = "'name': '%s'\n" % name
        new_nocomma = "'name': '%s',\n    'condition': 'CEF_NETBSD_SKIP'\n" % name
        if old_comma in content and new_comma not in content:
            content = content.replace(old_comma, new_comma, 1)
            modified += 1
        elif old_nocomma in content and 'CEF_NETBSD_SKIP' not in content.split(name)[1][:50]:
            content = content.replace(old_nocomma, new_nocomma, 1)
            modified += 1

    with open(path, 'w') as f:
        f.write(content)

    print("cef_patch_skip: marked %d/%d patches for skip" % (modified, len(SKIP_PATCHES)))

if __name__ == '__main__':
    main()
