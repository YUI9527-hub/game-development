#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "UTTypes.h"
#include "UTGameInstance.generated.h"

/**
 * AUTGameInstance —— 跨关卡持久状态的唯一权威。
 * @trace SYS-02/06/08 名字、死亡、消散、墨污、骰子债、背包、埋点全部在此。
 * 判据：翻页 = 切换 Level Instance（SYS-01），任何跨页都要活下来的数据不能放 GameMode。
 */
UCLASS()
class UNTITLED_API AUTGameInstance : public UGameInstance
{
	GENERATED_BODY()

public:
	AUTGameInstance();

	// ---------- 名字系统 SYS-02 ----------
	UPROPERTY(BlueprintReadOnly, Category="Name") FString CurrentName;
	UPROPERTY(BlueprintReadOnly, Category="Name") TArray<FString> NameHistory;

	/** 取名：拒绝与上一次完全相同的名字。@trace SYS-02 重名拒绝 = 一次字符串比对 + 0.6s 动画（动画在蓝图层） */
	UFUNCTION(BlueprintCallable, Category="Name")
	bool TrySetName(const FString& InName, FString& OutReason);

	// ---------- 消散 / 墨污 双通道 SYS-06 ----------
	UPROPERTY(BlueprintReadOnly, Category="Corruption") float Corruption = 0.f; // 人性消散 0-100
	UPROPERTY(BlueprintReadOnly, Category="Corruption") float InkStain = 10.f;  // 墨污 0-100

	UFUNCTION(BlueprintCallable, Category="Corruption")
	void AddCorruption(float Delta);

	UFUNCTION(BlueprintCallable, Category="Corruption")
	void AddInkStain(float Delta);

	UFUNCTION(BlueprintPure, Category="Corruption")
	ECorruptionBand GetCorruptionBand() const;

	/** 完美结局三重门槛之一：消散 <= 70%。@trace D06 */
	UFUNCTION(BlueprintPure, Category="Ending")
	bool CanSignTrueEnding() const { return Corruption <= UTConstants::CorruptionPerfectEndingCap; }

	// ---------- 死亡 / 重写 SYS-08 ----------
	UPROPERTY(BlueprintReadOnly, Category="Death") int32 DeathCount = 0;

	/** 死亡：划一道斜线，名字进历史。重写种子 = 章节ID+死亡次数，保证可复现。@trace SYS-08 */
	UFUNCTION(BlueprintCallable, Category="Death")
	void RegisterDeath();

	UFUNCTION(BlueprintPure, Category="Death")
	int32 GetRewriteSeed(EChapterId Chapter) const;

	// ---------- 骰子债 SYS-05 ----------
	UPROPERTY(BlueprintReadOnly, Category="Dice") bool bHasDice = false;
	UPROPERTY(BlueprintReadOnly, Category="Dice") bool bDiceDebt = false;

	UFUNCTION(BlueprintCallable, Category="Dice") void PickUpDice();

	// ---------- 背包 SYS-04 ----------
	UPROPERTY(BlueprintReadOnly, Category="Inventory") TArray<FUTItemStack> Inventory;

	UFUNCTION(BlueprintCallable, Category="Inventory")
	bool AddItem(FName ItemId, int32 Slots, int32 Count = 1, bool bCanDrop = true);

	UFUNCTION(BlueprintPure, Category="Inventory")
	int32 UsedSlots() const;

	// ---------- 存档 SYS-08 ----------
	UPROPERTY(BlueprintReadOnly, Category="Save") FUTSaveSnapshot CurrentSnapshot;

	UFUNCTION(BlueprintCallable, Category="Save") void SaveCheckpoint(EChapterId Chapter, int32 BookmarkId);
	UFUNCTION(BlueprintCallable, Category="Save") bool LoadCheckpoint();

	// ---------- 埋点 / 暗线 ----------
	UPROPERTY(BlueprintReadOnly, Category="Clue") TArray<FName> FoundClues;
	UPROPERTY(BlueprintReadOnly, Category="Clue") TArray<FName> ReadAnnotations;

	UFUNCTION(BlueprintCallable, Category="Clue") void MarkClueFound(FName ClueId);

private:
	static FString NormalizeName(const FString& InName);
};
