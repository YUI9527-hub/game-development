#include "UTGameMode.h"
#include "UTGameInstance.h"
#include "Engine/World.h"

AUTGameMode::AUTGameMode()
{
	PrimaryActorTick.bCanEverTick = true;
	// @trace Gameplay Framework 落位：Pawn/Controller/HUD/PlayerState 均指向本作实现
	DefaultPawnClass = nullptr;      // 在蓝图子类 BP_GameMode 里指定 BP_Protagonist
	PlayerControllerClass = nullptr; // 指定 BP_UTPlayerController
	PlayerStateClass = nullptr;      // 指定 BP_UTPlayerState（联机）
}

void AUTGameMode::BeginPlay()
{
	Super::BeginPlay();
	Elapsed = 0.f;
}

void AUTGameMode::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	Elapsed += DeltaSeconds;

	if (SoftTimeLimit > 0.f && Elapsed >= SoftTimeLimit)
	{
		// @trace SYS-08 超时书自己往前翻，玩家被推过一段，漏掉的可选内容永久失去
		OnSoftTimeExpired();
		SoftTimeLimit = 0.f; // 只触发一次
	}
}

void AUTGameMode::TriggerPageTurn()
{
	// @trace SYS-01 转场第一帧就发起异步加载；目标页未就绪则黑屏多盖 0.5s（蓝图侧实现）
	OnPageTurnRequested();
}
