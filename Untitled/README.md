# 《无题》Untitled

UE 5.4 第一人称规则怪谈解谜恐怖游戏工程雏形。

- 引擎：Unreal Engine 5.4（技术方案全集 §1.2）
- 平台：PC / Steam（键鼠 + 手柄）
- 项目形态：C++ 项目
- 美术：程序化占位母题优先，正式素材待确认（见 `docs/01_美术素材待确认清单.md`）

## 目录

```
Untitled/
├── Untitled.uproject
├── Config/            # 渲染基线、输入、GameMode 配置
└── Source/Untitled/
    ├── Core/          # Gameplay Framework + 设计常量 + 共享类型
    │   ├── UTConstants.h       设计常量唯一来源（七个不可改动的数字）
    │   ├── UTTypes.h           枚举 / 存档结构
    │   ├── UTGameInstance.*    跨页持久数据（名字/消散/墨污/背包/骰子债/埋点）
    │   ├── UTGameMode.*        章节规则 / 软时限 / 翻页调度
    │   ├── UTCharacter.*       移动阻力 / 视线射线 / 影子 / 视角
    │   ├── UTPlayerController.* 输入 / 视角热键 / 语音
    │   └── UTPlayerState.*     联机公开状态
    └── Systems/
        ├── UTDiceSubsystem.*   鬼骰子 commit-reveal（防读档刷）
        └── UTGhostPerception.* 鬼的感官框架（四路加权）
```

## 首次构建（需 UE5.4 + MSVC）

1. 右键 `Untitled.uproject` → Generate Visual Studio project files
2. 打开 `Untitled.sln`，编译 `UntitledEditor`（Development Editor / Win64）
3. 打开编辑器，验证 `BP_GameMode` 子类是否指向本工程的 C++ 类

> 本机开发环境自检：Git 可用；**未安装 UE5.4 与 MSVC**，故本仓库源码尚未经过 UBT 编译验证。

## 设计可追溯

```bash
python trace_coverage.py   # 需任意 Python3
```

统计 `@design`/`@trace` 覆盖率，红线 80%。当前：100%（7/7），无悬空编号。

## 文档

- `docs/00_工程总览与冻结清单.md` — 前提锁定表、冻结确认项、蓝图/C++ 落点表、Gameplay Framework 落位
- `docs/01_美术素材待确认清单.md` — Q1–Q12 美术需求
