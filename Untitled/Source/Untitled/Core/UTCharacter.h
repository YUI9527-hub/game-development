#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "UTTypes.h"
#include "UTCharacter.generated.h"

class UCameraComponent;
class USpringArmComponent;
class UDecalComponent;

/**
 * AUTCharacter —— 玩家角色（"我"/"他"）。
 * @trace SYS-07 视角与叙述句；SYS-06 消散驱动视角锁；SYS-10 视线落点射线；
 *        序章影子贴花 SYS-03；第三章特征系统（7 flags + Modifier 栈）。
 *
 * 判据：逐帧（视线射线/移动阻力/消散累加）与复用（所有章节同一套）→ 落 C++。
 */
UCLASS()
class UNTITLED_API AUTCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AUTCharacter();
	virtual void Tick(float DeltaSeconds) override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

	// ---- 相机 SYS-07 ----
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera")
	UCameraComponent* FirstPersonCamera;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera")
	USpringArmComponent* ThirdPersonArm;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera")
	UCameraComponent* ThirdPersonCamera;

	/** 切视角：消散>80% 时锁死第三人称。@trace SYS-07 / @design D06 */
	UFUNCTION(BlueprintCallable, Category="Camera")
	void SetThirdPerson(bool bThirdPerson);

	UFUNCTION(BlueprintPure, Category="Camera")
	bool IsThirdPerson() const { return bIsThirdPerson; }

	// ---- 影子贴花（序章 SYS 影子系统）----
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Shadow")
	UDecalComponent* ShadowDecal;

	/** 无影状态：alpha<40% → 降饱和15%、脚步-6dB。@trace 序章影子系统 */
	UFUNCTION(BlueprintCallable, Category="Shadow")
	void SetShadowAlpha(float Alpha);

	UFUNCTION(BlueprintPure, Category="Shadow")
	float GetShadowAlpha() const { return ShadowAlpha; }

	// ---- 视线落点射线 SYS-10（第二章十二条目判定）----
	/** 每帧从相机中心发一条射线；命中画框判定盒才累积。@trace SYS §5.2落点不用朝向 */
	UFUNCTION(BlueprintCallable, Category="Gaze")
	bool TraceGazeHit(FHitResult& OutHit) const;

	// ---- 特征系统（第三章）----
	/** 任一特征被抄走 → 压入 Modifier 栈；清除=从栈移除，无需单独撤销逻辑。@trace SYS §6.5 */
	UFUNCTION(BlueprintCallable, Category="Traits")
	void ApplyTraitModifiers(const TArray<ECopyableTrait>& LostTraits);

	// ---- 移动阻力（第一章墨池 SYS §4.6）----
	/** 深度→速度/起步/转向，判定只读高度场数据层。@trace 技术方案 §4.3 双层架构 */
	UFUNCTION(BlueprintCallable, Category="Movement")
	void SetInkDepth(float DepthCm);

protected:
	virtual void BeginPlay() override;

private:
	bool bIsThirdPerson = false;
	float ShadowAlpha = 1.f;
	float InkDepthCm = 0.f;
	float GazeAccum = 0.f;

	void ApplyMovementProfile(float Speed, float AccelTime, float TurnRate);
};
