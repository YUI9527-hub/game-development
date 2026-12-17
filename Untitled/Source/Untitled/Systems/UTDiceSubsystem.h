#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "UTDiceSubsystem.generated.h"

/**
 * UUTDiceSubsystem —— 鬼骰子 SYS-05。
 * @trace SYS-05 提交—揭示(commit-reveal)：开局锁种子+公布哈希，读档/改本地存档都无法改变下一次点数。
 * 判据：需要跨关卡存活、且必须防篡改 → GameInstanceSubsystem + 服务端权威种子（雏形用本地种子，联机换服务端）。
 */
UCLASS()
class UNTITLED_API UUTDiceSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	/** 开局调用一次：生成种子并算哈希，之后不可改。@trace SYS-05 */
	UFUNCTION(BlueprintCallable, Category="Dice")
	void LockSeed(int32 InSeed);

	/** 公布给玩家的哈希（字符串）。@trace SYS-05 玩家可验证但无法预测 */
	UFUNCTION(BlueprintPure, Category="Dice")
	FString GetSeedHash() const { return SeedHash; }

	/** 掷骰：由 锁定的种子 + 掷骰计数 决定，返回 00-99 的两位编号。@trace SYS-05 */
	UFUNCTION(BlueprintCallable, Category="Dice")
	int32 RollDice();

	/** 白烛偏移：不改结果，改权重（雏形用偏置近似，实装查权重表）。@trace SYS-05 */
	UFUNCTION(BlueprintCallable, Category="Dice")
	void SetWhiteCandleBias(bool bOn) { bWhiteCandleBias = bOn; }

	/** 新手保护：第一次掷骰固定落第07篇。@trace V2.3 §5.6 */
	UFUNCTION(BlueprintPure, Category="Dice")
	bool IsFirstRoll() const { return RollCount == 0; }

private:
	int32 Seed = 0;
	int32 RollCount = 0;
	FString SeedHash;
	bool bWhiteCandleBias = false;

	static FString HashSeed(int32 InSeed);
};
