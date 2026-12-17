#include "UTPlayerController.h"
#include "UTCharacter.h"
#include "UTGameInstance.h"

AUTPlayerController::AUTPlayerController()
{
	bShowMouseCursor = false;
}

void AUTPlayerController::BeginPlay()
{
	Super::BeginPlay();
	// @trace SYS-09 首次开麦隐私告知：蓝图侧在检测到麦克风权限时调用 OnVoicePrivacyPrompt。
}

void AUTPlayerController::ToggleView()
{
	AUTCharacter* C = Cast<AUTCharacter>(GetPawn());
	if (!C) return;
	C->SetThirdPerson(!C->IsThirdPerson());
}

void AUTPlayerController::SetMuted(bool bMuted)
{
	// @trace SYS-09 闭麦：既不听队友也不听模仿。语音链路在 Phase-2 接入。
}
