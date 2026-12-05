# -*- coding: utf-8 -*-
"""
MCS_cppGame 图标合规检查

用法:
    python assets/check_icon.py

检查项:
    1. assets/icon.ico 存在且能打开
    2. 尺寸是否齐全 (16/24/32/48/64/128/256)
    3. 是否包含 256x256（资源管理器大图标必需）
    4. assets/icon.png 是否为方形且不小于 256
    5. src/app.rc 里引用的 ico 路径是否真实存在
    6. Game.exe 是否比 icon.ico 新（旧了说明改完图标没重编）

任何一项不通过，退出码为 1（可用于 CI）。
"""
import os
import sys

# Windows 控制台默认 GBK，强制切到 UTF-8 避免中文乱码
if sys.platform == "win32":
    try:
        import ctypes
        ctypes.windll.kernel32.SetConsoleOutputCP(65001)
        ctypes.windll.kernel32.SetConsoleCP(65001)
    except Exception:
        pass
try:
    sys.stdout.reconfigure(encoding="utf-8")
    sys.stderr.reconfigure(encoding="utf-8")
except Exception:
    pass

try:
    from PIL import Image
except ImportError:
    print("[FAIL] 缺少 Pillow，先执行: python -m pip install pillow")
    sys.exit(1)

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ICO = os.path.join(ROOT, "assets", "icon.ico")
PNG = os.path.join(ROOT, "assets", "icon.png")
RC = os.path.join(ROOT, "src", "app.rc")
EXE = os.path.join(ROOT, "src", "Game.exe")

REQUIRED = [16, 24, 32, 48, 64, 128, 256]

ok_count = 0
fail_count = 0
warn_count = 0


def ok(msg):
    global ok_count
    ok_count += 1
    print("  [OK]   " + msg)


def fail(msg):
    global fail_count
    fail_count += 1
    print("  [FAIL] " + msg)


def warn(msg):
    global warn_count
    warn_count += 1
    print("  [WARN] " + msg)


def check_ico():
    print("\n[1] assets/icon.ico")
    if not os.path.isfile(ICO):
        fail("文件不存在: " + ICO)
        return None
    ok("文件存在，{:,} 字节".format(os.path.getsize(ICO)))

    try:
        im = Image.open(ICO)
        im.load()
    except Exception as e:
        fail("无法作为 ICO 打开: {}".format(e))
        return None

    sizes = sorted(set(im.info.get("sizes") or []))
    if not sizes:
        fail("读不到尺寸信息，可能不是合法 ICO")
        return None
    ok("含 {} 个尺寸: {}".format(len(sizes), ", ".join("{}x{}".format(w, h) for w, h in sizes)))
    return sizes


def check_sizes(sizes):
    print("\n[2] 尺寸完整性")
    have = {w for w, h in sizes if w == h}
    missing = [s for s in REQUIRED if s not in have]
    if missing:
        fail("缺少尺寸: " + ", ".join(str(s) for s in missing))
    else:
        ok("推荐的 7 个尺寸齐全: " + ", ".join(str(s) for s in REQUIRED))

    if 256 in have:
        ok("包含 256x256（资源管理器大图标不会糊）")
    else:
        fail("缺少 256x256 —— Windows 大图标视图会模糊")

    if 16 in have:
        ok("包含 16x16（任务栏标题栏）")
    else:
        warn("缺少 16x16，标题栏可能用其他尺寸缩放")


def check_png():
    print("\n[3] assets/icon.png（README 用）")
    if not os.path.isfile(PNG):
        fail("文件不存在: " + PNG)
        return
    im = Image.open(PNG)
    w, h = im.size
    if w != h:
        fail("不是方形: {}x{}".format(w, h))
    else:
        ok("方形 {}x{}".format(w, h))
    if w < 256:
        warn("尺寸偏小（建议 >= 256，README 里会模糊）")


def check_rc():
    print("\n[4] src/app.rc 图标引用")
    if not os.path.isfile(RC):
        fail("app.rc 不存在")
        return
    ref = None
    with open(RC, "r", encoding="utf-8", errors="ignore") as f:
        for line in f:
            s = line.strip()
            if s.upper().startswith("IDI_ICON") and "ICON" in s.upper() and '"' in s:
                ref = s.split('"')[1]
                break
    if not ref:
        fail("没在 app.rc 里找到 ICON 引用")
        return
    ok("引用路径: " + ref)

    target = os.path.normpath(os.path.join(os.path.dirname(RC), ref))
    if os.path.isfile(target):
        ok("解析到真实文件: " + target)
    else:
        fail("路径解析失败，指向不存在的文件: " + target)

    if "VS_VERSION_INFO" in open(RC, encoding="utf-8", errors="ignore").read():
        warn("app.rc 用了 VS_VERSION_INFO 命名写法，windres 会静默丢弃版本信息，应改为 1 VERSIONINFO")


def check_exe():
    print("\n[5] Game.exe 是否需要重编")
    if not os.path.isfile(EXE):
        warn("Game.exe 还没编译过（gitignore 忽略，属正常）")
        return
    t_ico = os.path.getmtime(ICO)
    t_exe = os.path.getmtime(EXE)
    if t_exe < t_ico:
        warn("icon.ico 比 Game.exe 新 —— 按 Ctrl+Shift+B 重新编译才会生效")
    else:
        ok("Game.exe 比 icon.ico 新，图标已包含在程序里")


def main():
    print("=" * 58)
    print(" MCS_cppGame 图标检查  ·  " + ROOT)
    print("=" * 58)
    sizes = check_ico()
    if sizes:
        check_sizes(sizes)
    check_png()
    check_rc()
    check_exe()

    print("\n" + "=" * 58)
    print(" 通过 {} 项 / 警告 {} 项 / 失败 {} 项".format(ok_count, warn_count, fail_count))
    print("=" * 58)
    return 1 if fail_count else 0


if __name__ == "__main__":
    sys.exit(main())
