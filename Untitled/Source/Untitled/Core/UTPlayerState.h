#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "UTTypes.h"
#include "UTPlayerState.generated.h"

/**
 * AUTPlayerState —— 联机时每个玩家的公开可同步状态。
 * @trace SYS-09 判据：需要同步给别人的状态放 PlayerState；只在本地的累积值（如每个画框的注视进度）放本地。
 */
UCLASS()
class UNTITLED_API AUTPlayerState : public APlayerState
{
	GENERATED_BODY()

public:
	UPROPERTY(Replicated, BlueprintReadOnly, Category="Net") FString BookName;
	UPROPERTY(Replicated, BlueprintReadOnly, Category="Net") float Corruption = 0.f;
	UPROPERTY(Replicated, BlueprintReadOnly, Category="Net") bool bDiceDebt = false;
	UPROPERTY(Replicated, BlueprintReadOnly, Category="Net") bool bIsDowned = false;
	UPROPERTY(Replicated, BlueprintReadOnly, Category="Net") float DownedTimer = 0.f;

	/** 被抄走的特征（第三章联机：声音被抄→系统静音麦克风）。@trace SYS §6.8 */
	UPROPERTY(Replicated, BlueprintReadOnly, Category="Net") TArray<ECopyableTrait> LostTraits;

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
};
