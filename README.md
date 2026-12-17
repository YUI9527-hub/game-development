# game-development
gam
# game-development

游戏开发学习与实践 — Game development projects, notes and experiments.

## 游戏引擎
- Godot — 开源免费、轻量，GDScript / C#，适合 2D/3D 独立游戏
- Unity — 生态成熟，C# 主力，移动端与独立游戏首选
- Unreal Engine — 画面表现力强，C++，适合写实项目
- Cocos — 主打 2D 与微信小游戏，TypeScript / C++

## 必备基础
- 语言：C++ / C# / Python / JavaScript
- 数学：线性代数、向量矩阵、四元数、基础物理
- 图形学：渲染管线、着色器、光照模型
- 算法：场景管理、A* 寻路、碰撞检测

## 核心系统
游戏循环与状态机 · 物理与碰撞 · 动画系统 · 资源异步加载 · UI/存档/音频

## 实践项目（由易到难）
1. 贪吃蛇 / 俄罗斯方块 — 游戏循环与输入
2. 2D 平台跳跃 — 物理、碰撞、关卡
3. 塔防 — 寻路、波次、数值平衡
4. 3D 第三人称小游戏 — 动画状态机、相机

## 在线资源
- Godot 文档 https://docs.godotengine.org
- Unity Learn https://learn.unity.com
- Unreal 文档 https://dev.epicgames.com/documentation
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
