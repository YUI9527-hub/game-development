#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "UTTypes.h"
#include "UTGameMode.generated.h"

/**
 * AUTGameMode —— 每章规则与节拍调度。
 * @trace SYS-01 页面空间与翻页转场；SYS-08 软时限自动翻页。
 * 判据：章节级、每页重建的状态放 GameMode；跨页持久数据放 GameInstance。
 */
UCLASS()
class UNTITLED_API AUTGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AUTGameMode();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	/** 本章软时限（秒），0=无时限（序章）。超时书自己往前翻。@trace SYS-08 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Page")
	float SoftTimeLimit = 0.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Page")
	EChapterId Chapter = EChapterId::Prologue;

	/** 目标页的 Level 路径；翻页转场时异步加载。@trace SYS-01 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Page")
	FName NextPageLevel = NAME_None;

	/** 触发翻页转场（1.5s 纸面扫过 + 相机旋转30°）。表现层在蓝图实现，这里只发事件。 */
	UFUNCTION(BlueprintCallable, Category="Page")
	void TriggerPageTurn();

	UFUNCTION(BlueprintPure, Category="Page")
	float GetElapsedTime() const { return Elapsed; }

protected:
	UPROPERTY(BlueprintReadOnly, Category="Page")
	float Elapsed = 0.f;

	UFUNCTION(BlueprintImplementableEvent, Category="Page")
	void OnPageTurnRequested();

	UFUNCTION(BlueprintImplementableEvent, Category="Page")
	void OnSoftTimeExpired();
};
