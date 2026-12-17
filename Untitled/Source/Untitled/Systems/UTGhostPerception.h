#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "UTTypes.h"
#include "UTGhostPerception.generated.h"

/**
 * UUTGhostPerception —— 所有鬼共用的感知组件 SYS-10。
 * 四路输入加权求和超过阈值就锁定目标。统一框架的价值：调试时能一次看见"它现在因为哪一路在追我"，
 * 直接支撑"每一次死亡都能复盘违反了哪一句"这条设计铁律。@trace SYS-10
 */
UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class UNTITLED_API UUTGhostPerception : public UActorComponent
{
	GENERATED_BODY()

public:
	UUTGhostPerception();

	/** 哪一路输入在用——由具体鬼配置。橡皮手=影子，补笔人=空缺，十二条目=视线，抄书人=特征。 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Sense")
	bool bUseShadow = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Sense")
	bool bUseIncomplete = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Sense")
	bool bUseGaze = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Sense")
	bool bUseTraits = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Sense")
	bool bUseSound = false;

	/** 锁定阈值：加权和超过即锁定。 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Sense")
	float LockThreshold = 1.f;

	/** 当前加权和（供调试可视化 UI 读）。 */
	UPROPERTY(BlueprintReadOnly, Category="Sense")
	float CurrentScore = 0.f;

	/** 本次锁定主要由哪一路触发——死亡复盘用。@trace 公平性铁律 */
	UPROPERTY(BlueprintReadOnly, Category="Sense")
	FName DominantSense = NAME_None;

	/** 喂入一路信号并返回是否锁定。@trace SYS-10 加权求和 */
	UFUNCTION(BlueprintCallable, Category="Sense")
	bool FeedSense(FName SenseName, float Weight);

	/** 清空记忆（如补笔人目标变"完整"后立刻失去兴趣）。 */
	UFUNCTION(BlueprintCallable, Category="Sense")
	void Reset();
};
