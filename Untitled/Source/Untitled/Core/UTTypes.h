#pragma once

#include "CoreMinimal.h"
#include "UTTypes.generated.h"

/** 人性消散的视觉/机制分档，驱动 SYS-06 与页眉表现。 */
UENUM(BlueprintType)
enum class ECorruptionBand : uint8
{
	Normal        UMETA(DisplayName="0-30% 正常"),
	EdgeYellow    UMETA(DisplayName="30-50% 边缘泛黄"),
	NameFading    UMETA(DisplayName="50-70% 名字变淡"),
	NameBleeding  UMETA(DisplayName="70-80% 名字洇开/完美结局关闭"),
	FullWriting   UMETA(DisplayName="80-100% 锁死第三人称"),
	BecomeChapter UMETA(DisplayName="100% 成为本章主角")
};

/** 章节 ID，与关卡案的五章一一对应。 */
UENUM(BlueprintType)
enum class EChapterId : uint8
{
	Prologue   UMETA(DisplayName="序章 扉页"),
	Ch1_Ink    UMETA(DisplayName="第一章 墨池"),
	Ch2_Who    UMETA(DisplayName="第二章 人物志"),
	Ch3_Draft  UMETA(DisplayName="第三章 废稿间"),
	Ch4_Copyright UMETA(DisplayName="第四章 版权页"),
	Outside    UMETA(DisplayName="书外")
};

/** 七类可抄走的特征（第三章抄书人），顺序固定=可预测=公平。 */
UENUM(BlueprintType)
enum class ECopyableTrait : uint8
{
	Height, Gait, Breath, BodyTemp, Wound, Voice, Ability, Alive /* 隐藏第八项：抄到即死 */
};

/** 四种笔迹，@trace SYS-03：可信度只用于内部查表，不显示给玩家。 */
UENUM(BlueprintType)
enum class EHandwriting : uint8
{
	Pencil        UMETA(DisplayName="铅笔字-前任读者甲-可靠但零碎"),
	Ballpoint     UMETA(DisplayName="圆珠笔字-前任读者乙-过半是错的"),
	RedPen        UMETA(DisplayName="红笔字-前任读者丙-只写日期和别往下读"),
	BlueBlackInk  UMETA(DisplayName="蓝黑墨水-研究员-唯一绝对可信")
};

/** 道具数据资产基类数据（背包是定长数组，道具是数据不是独立类）。@trace SYS-04 */
USTRUCT(BlueprintType)
struct FUTItemStack
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite, EditAnywhere) FName ItemId = NAME_None;
	UPROPERTY(BlueprintReadWrite, EditAnywhere) int32 Count = 1;
	UPROPERTY(BlueprintReadWrite, EditAnywhere) bool bCanDrop = true;
	UPROPERTY(BlueprintReadWrite, EditAnywhere) int32 Slots = 1;
};

/** 存档快照：只在书签处写。@trace SYS-08 死亡重写以 章节ID+死亡次数 为种子。 */
USTRUCT(BlueprintType)
struct FUTSaveSnapshot
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite) EChapterId Chapter = EChapterId::Prologue;
	UPROPERTY(BlueprintReadWrite) int32 BookmarkId = 0;
	UPROPERTY(BlueprintReadWrite) FString CurrentName;
	UPROPERTY(BlueprintReadWrite) TArray<FString> NameHistory;
	UPROPERTY(BlueprintReadWrite) int32 DeathCount = 0;
	UPROPERTY(BlueprintReadWrite) float Corruption = 0.f;
	UPROPERTY(BlueprintReadWrite) float InkStain = 10.f; // 从墨里爬出来
	UPROPERTY(BlueprintReadWrite) TArray<FUTItemStack> Inventory;
	UPROPERTY(BlueprintReadWrite) bool bHasDice = false;
	UPROPERTY(BlueprintReadWrite) bool bDiceDebt = false;
	UPROPERTY(BlueprintReadWrite) TArray<FName> ReadAnnotations;
	UPROPERTY(BlueprintReadWrite) TArray<FName> FoundClues;
};
