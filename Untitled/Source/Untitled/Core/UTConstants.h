#pragma once

#include "CoreMinimal.h"

/**
 * UTConstants.h
 * 《无题》设计常量的唯一来源（Single Source of Truth）。
 * @trace SYS-00 数据只有一个来源：每个状态只有一个权威变量，视觉/音效/AI 全部读它。
 *
 * 这里锁定游戏策划案 V2.3 §6.11「不可改动的七个数字」中被代码直接引用的部分。
 * 任何改动必须同时改技术方案与关卡案，否则会出现「看起来是 A、判定是 B」的欺骗感。
 * 数值以 // @design Dxx 标注，供 trace 脚本统计覆盖率。
 */
namespace UTConstants
{
	// @design D01 书架 1.1m / 画像 1.2~2.2m —— 视线落点射线的物理前提（第二章掩体）
	constexpr float ShelfHeight_cm = 110.0f;
	constexpr float PortraitMinHeight_cm = 120.0f;
	constexpr float PortraitMaxHeight_cm = 220.0f;

	// @design D02 补笔人涉墨 1.2 / 中墨 1.3 / 深墨 1.0 (m/s) —— 第一章追逐曲线骨架
	constexpr float FillerSpeed_Ink = 1.2f;
	constexpr float FillerSpeed_MidInk = 1.3f;
	constexpr float FillerSpeed_DeepInk = 1.0f;

	// @design D03 断桥中点 3 秒窗口 = 点火 2s + 起步 0.6s（含余量）
	constexpr float IgniteTime_Sec = 2.0f;
	constexpr float BridgeWindow_Sec = 3.0f;
	constexpr float SolidifySpread_Speed = 12.0f; // m/s, SYS §6.4

	// @design D04 墨面波纹衰减 1.8s —— 「墨」与「水」最便宜的区分手段
	constexpr float InkRippleDecay_Sec = 1.8f;

	// @design D05 红烛全程只留一支余量
	constexpr int32 RedCandleReserve = 1;

	// @design D06 人性消散 70% —— 完美结局门槛
	constexpr float CorruptionPerfectEndingCap = 70.0f;
	constexpr float CorruptionThirdPersonLock = 80.0f;

	// @design D07 骰子只掷一次，且在书外
	constexpr int32 DiceRollCount = 1;

	// 视线判定（第二章 @trace SYS-10）
	constexpr float GazeAccumulatePerSec = 1.0f;   // 看满 3 秒触发
	constexpr float GazeDecayPerSec = 1.6f;        // 移开视线恢复更快 = 公平性
	constexpr float GazeMaxDistance_cm = 3000.0f;
	constexpr float GazeBoxInset_cm = 8.0f;

	// 红烛基础燃烧（第三章 SECTION 9.2）
	constexpr float CandleBaseSeconds = 600.0f;
	constexpr float CandleRadius_cm = 300.0f;

	// 人性消散速率（V2.3 §5.9）
	constexpr float CorruptionPerSec_ThirdPerson = 0.2f;
	constexpr float CorruptionPerSec_FirstPerson = -0.5f;
	constexpr float CorruptionPerSec_GhostSight = 0.2f;

	// 背包容积
	constexpr int32 InventorySlots = 20;
	constexpr int32 FixedItemSlots = 5;

	// 页眉 / 名字
	constexpr int32 MaxNameChars = 4;
	constexpr int32 DeathStrikeLimit = 10; // 划满十道 → E7 空白
}
