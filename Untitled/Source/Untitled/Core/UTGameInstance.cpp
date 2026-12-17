#include "UTGameInstance.h"
#include "UTConstants.h"

AUTGameInstance::AUTGameInstance()
{
	CurrentName = TEXT("陈蓦然"); // @design S1 开场预填；真名"陈默"一次都不上页眉
	Corruption = 0.f;
	InkStain = 10.f; // 从墨里爬出来
}

FString AUTGameInstance::NormalizeName(const FString& InName)
{
	FString N = InName;
	N.TrimStartAndEndInline();
	// @trace SYS-02 大小写/全半角归一化后比较（此处做基础 Trim，全半角在蓝图输入法层处理）
	return N;
}

bool AUTGameInstance::TrySetName(const FString& InName, FString& OutReason)
{
	const FString N = NormalizeName(InName);
	if (N.IsEmpty())
	{
		OutReason = TEXT("名字不能为空");
		return false;
	}
	if (N.Len() > UTConstants::MaxNameChars)
	{
		OutReason = TEXT("最多四个字"); // @design 名字系统限制 1-4 字 + 基础过滤
		return false;
	}
	// 书会拒绝重复：与"上一次"相同即拒绝。@trace SYS-02
	if (NameHistory.Num() > 0 && NameHistory.Last() == N)
	{
		OutReason = TEXT("这个名字已经死了");
		return false;
	}
	CurrentName = N;
	OutReason = TEXT("");
	return true;
}

void AUTGameInstance::AddCorruption(float Delta)
{
	Corruption = FMath::Clamp(Corruption + Delta, 0.f, 100.f);
}

void AUTGameInstance::AddInkStain(float Delta)
{
	InkStain = FMath::Clamp(InkStain + Delta, 0.f, 100.f);
}

ECorruptionBand AUTGameInstance::GetCorruptionBand() const
{
	if (Corruption >= 100.f) return ECorruptionBand::BecomeChapter;
	if (Corruption >= 80.f)  return ECorruptionBand::FullWriting;
	if (Corruption >= 70.f)  return ECorruptionBand::NameBleeding;
	if (Corruption >= 50.f)  return ECorruptionBand::NameFading;
	if (Corruption >= 30.f)  return ECorruptionBand::EdgeYellow;
	return ECorruptionBand::Normal;
}

void AUTGameInstance::RegisterDeath()
{
	if (!CurrentName.IsEmpty())
	{
		NameHistory.Add(CurrentName); // 划掉一个名字，永久留在页眉
	}
	DeathCount++;
	InkStain = FMath::Max(InkStain, 10.f);
}

int32 AUTGameInstance::GetRewriteSeed(EChapterId Chapter) const
{
	// @trace SYS-08 章节ID + 死亡次数 作为种子 → 同一次死亡结果可复现
	return HashCombine(GetTypeHash(static_cast<uint8>(Chapter)), GetTypeHash(DeathCount));
}

void AUTGameInstance::PickUpDice()
{
	if (bHasDice) return;
	bHasDice = true;
	bDiceDebt = true; // @design D07 用过就欠下每天一次的债；这里建模为"捡即欠债"（序章后每章结算掷一次）
}

bool AUTGameInstance::AddItem(FName ItemId, int32 Slots, int32 Count, bool bCanDrop)
{
	if (UsedSlots() + Slots > UTConstants::InventorySlots) return false;
	FUTItemStack Stack;
	Stack.ItemId = ItemId;
	Stack.Slots = Slots;
	Stack.Count = Count;
	Stack.bCanDrop = bCanDrop;
	Inventory.Add(Stack);
	return true;
}

int32 AUTGameInstance::UsedSlots() const
{
	int32 Sum = 0;
	for (const FUTItemStack& S : Inventory) Sum += S.Slots;
	return Sum;
}

void AUTGameInstance::SaveCheckpoint(EChapterId Chapter, int32 BookmarkId)
{
	CurrentSnapshot.Chapter = Chapter;
	CurrentSnapshot.BookmarkId = BookmarkId;
	CurrentSnapshot.CurrentName = CurrentName;
	CurrentSnapshot.NameHistory = NameHistory;
	CurrentSnapshot.DeathCount = DeathCount;
	CurrentSnapshot.Corruption = Corruption;
	CurrentSnapshot.InkStain = InkStain;
	CurrentSnapshot.Inventory = Inventory;
	CurrentSnapshot.bHasDice = bHasDice;
	CurrentSnapshot.bDiceDebt = bDiceDebt;
	CurrentSnapshot.ReadAnnotations = ReadAnnotations;
	CurrentSnapshot.FoundClues = FoundClues;
}

bool AUTGameInstance::LoadCheckpoint()
{
	CurrentName = CurrentSnapshot.CurrentName;
	NameHistory = CurrentSnapshot.NameHistory;
	DeathCount = CurrentSnapshot.DeathCount;
	Corruption = CurrentSnapshot.Corruption;
	InkStain = CurrentSnapshot.InkStain;
	Inventory = CurrentSnapshot.Inventory;
	bHasDice = CurrentSnapshot.bHasDice;
	bDiceDebt = CurrentSnapshot.bDiceDebt;
	ReadAnnotations = CurrentSnapshot.ReadAnnotations;
	FoundClues = CurrentSnapshot.FoundClues;
	// @trace SYS-08 重写硬约束：已读批注保持已读、已开门保持开、已拿道具不重生（后两者由关卡层读快照恢复）
	return true;
}

void AUTGameInstance::MarkClueFound(FName ClueId)
{
	if (!FoundClues.Contains(ClueId)) FoundClues.Add(ClueId);
}
