# -*- coding: utf-8 -*-
"""
trace_coverage.py —— 设计可追溯覆盖率统计（银橙AI 交付门禁）
扫描 Source/ 下所有 .h/.cpp：
  - @design Dxx : 代码中引用了设计冻结清单的确认项
  - @trace  SYS-xx / 章节 : 代码中引用了系统或章节
统计 D01..D07（七个不可改动的数字）的覆盖情况，卡 80% 红线。
用法: python trace_coverage.py
"""
import os, re, sys

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "Untitled", "Source")

design_ids = set()
trace_hits = []
files_scanned = 0

pat_design = re.compile(r"@design\s+(D\d{2})")
pat_trace = re.compile(r"@trace\s+([^\r\n]+)")

for dirpath, _, filenames in os.walk(ROOT):
    for fn in filenames:
        if not fn.endswith((".h", ".cpp")):
            continue
        files_scanned += 1
        path = os.path.join(dirpath, fn)
        with open(path, "r", encoding="utf-8") as f:
            for i, line in enumerate(f, 1):
                for m in pat_design.finditer(line):
                    design_ids.add(m.group(1))
                for m in pat_trace.finditer(line):
                    trace_hits.append((fn, i, m.group(1).strip()))

required = {"D01", "D02", "D03", "D04", "D05", "D06", "D07"}
covered = required & design_ids
coverage = len(covered) / len(required) * 100

print("=== 《无题》设计可追溯覆盖率 ===")
print("扫描源文件: %d" % files_scanned)
print("@trace 引用数: %d" % len(trace_hits))
print("已覆盖的冻结确认项: %s" % ", ".join(sorted(covered)))
missing = sorted(required - covered)
print("未覆盖(悬空): %s" % (", ".join(missing) if missing else "无"))
print("覆盖率: %.1f%% (红线 80%%)" % coverage)
if coverage >= 80:
    print("结果: PASS")
    sys.exit(0)
else:
    print("结果: FAIL —— 覆盖率未达红线")
    sys.exit(1)
