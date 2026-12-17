#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "UTPlayerController.generated.h"

/**
 * AUTPlayerController —— 输入、视角切换热键、叙述句显示钩子。
 * @trace SYS-07 叙述句；SYS-09 联机语音开麦/闭麦。
 */
UCLASS()
class UNTITLED_API AUTPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	AUTPlayerController();
	virtual void BeginPlay() override;

	/** 视角切换：第三人称需消散<=80%。@trace SYS-07 */
	UFUNCTION(BlueprintCallable, Category="View")
	void ToggleView();

	/** 一键闭麦：唯一绝对安全的选项。@trace SYS-09 */
	UFUNCTION(BlueprintCallable, Category="Voice")
	void SetMuted(bool bMuted);

	UFUNCTION(BlueprintImplementableEvent, Category="Narration")
	void ShowNarrationLine(const FString& Line);

	UFUNCTION(BlueprintImplementableEvent, Category="Voice")
	void OnVoicePrivacyPrompt(); // 首次开麦明确告知（合规红线）
};
