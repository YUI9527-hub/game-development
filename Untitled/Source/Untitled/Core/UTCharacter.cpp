#include "UTCharacter.h"
#include "UTGameInstance.h"
#include "UTConstants.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Components/DecalComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Engine/World.h"

AUTCharacter::AUTCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	// 胶囊碰撞：第一人称常规；切第三人称时换窄球（SYS-07 避免卡墙）——雏形先保留胶囊
	GetCapsuleComponent()->InitCapsuleSize(34.f, 88.f);

	FirstPersonCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FP_Camera"));
	FirstPersonCamera->SetupAttachment(RootComponent);
	FirstPersonCamera->bUsePawnControlRotation = true;

	ThirdPersonArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("TP_Arm"));
	ThirdPersonArm->SetupAttachment(RootComponent);
	ThirdPersonArm->TargetArmLength = 240.f; // @design SYS-07 身后 2.4m、高 0.3m
	ThirdPersonArm->SocketOffset = FVector(0.f, 0.f, 30.f);
	ThirdPersonArm->bUsePawnControlRotation = true;

	ThirdPersonCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("TP_Camera"));
	ThirdPersonCamera->SetupAttachment(ThirdPersonArm, USpringArmComponent::SocketName);
	ThirdPersonCamera->bUsePawnControlRotation = false;

	// 影子用贴花，不用真实阴影贴图（序章 SYS 影子系统：可被擦/写/光擦除）
	ShadowDecal = CreateDefaultSubobject<UDecalComponent>(TEXT("ShadowDecal"));
	ShadowDecal->SetupAttachment(RootComponent);

	FirstPersonCamera->SetActive(true);
	ThirdPersonCamera->SetActive(false);
}

void AUTCharacter::BeginPlay()
{
	Super::BeginPlay();
}

void AUTCharacter::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	// @trace SYS-06 消散速率：视角驱动。第三人称 +0.2/s，第一人称 -0.5/s
	AUTGameInstance* GI = GetGameInstance<AUTGameInstance>();
	if (!GI) return;
	const float Rate = bIsThirdPerson
		? UTConstants::CorruptionPerSec_ThirdPerson
		: UTConstants::CorruptionPerSec_FirstPerson;
	GI->AddCorruption(Rate * DeltaSeconds);

	// @trace SYS-10 视线落点射线：每帧一次，命中画框判定盒才累积
	FHitResult Hit;
	if (TraceGazeHit(Hit))
	{
		GazeAccum += UTConstants::GazeAccumulatePerSec * DeltaSeconds;
		if (GazeAccum >= 3.f) { /* 蓝图侧发事件：被设定成该条目 @trace 第二章 */ GazeAccum = 0.f; }
	}
	else
	{
		// 移开视线衰减比累积快 1.6 倍 = 公平性 @design D-视线
		GazeAccum = FMath::Max(0.f, GazeAccum - UTConstants::GazeDecayPerSec * DeltaSeconds);
	}
}

void AUTCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	// Enhanced Input 的映射在 BP_Protagonist / BP_UTPlayerController 中绑定（IA_Move / IA_Look / IA_ToggleView）
}

void AUTCharacter::SetThirdPerson(bool bThirdPerson)
{
	AUTGameInstance* GI = GetGameInstance<AUTGameInstance>();
	if (bThirdPerson && GI && GI->Corruption > UTConstants::CorruptionThirdPersonLock)
	{
		return; // @design D06 消散>80% 锁死第三人称，摘镜也回不来
	}
	bIsThirdPerson = bThirdPerson;
	FirstPersonCamera->SetActive(!bThirdPerson);
	ThirdPersonCamera->SetActive(bThirdPerson);
}

void AUTCharacter::SetShadowAlpha(float Alpha)
{
	ShadowAlpha = FMath::Clamp(Alpha, 0.f, 1.f);
	// @trace 无影状态 alpha<40%：蓝图侧据此降饱和15%、脚步-6dB、降对比度
}

bool AUTCharacter::TraceGazeHit(FHitResult& OutHit) const
{
	UCameraComponent* ActiveCam = bIsThirdPerson ? ThirdPersonCamera : FirstPersonCamera;
	if (!ActiveCam || !GetWorld()) return false;
	const FVector Start = ActiveCam->GetComponentLocation();
	const FVector End = Start + ActiveCam->GetForwardVector() * UTConstants::GazeMaxDistance_cm;

	FCollisionQueryParams Params(SCENE_QUERY_STAT(UTGazeTrace), false, this);
	// 命中第一个碰撞体；若是画框判定盒才累积，命中书架/墙/地面不累积（遮挡自动成立）
	return GetWorld()->LineTraceSingleByChannel(OutHit, Start, End, ECC_Visibility, Params);
}

void AUTCharacter::ApplyTraitModifiers(const TArray<ECopyableTrait>& LostTraits)
{
	UCharacterMovementComponent* Move = GetCharacterMovement();
	for (ECopyableTrait T : LostTraits)
	{
		switch (T)
		{
		case ECopyableTrait::Height:
			// 相机 Z-0.2m，交互射线原点下移 0.2m（真的影响够不到的高度）
			FirstPersonCamera->SetRelativeLocation(FVector(0.f, 0.f, -20.f));
			break;
		case ECopyableTrait::Gait:
			Move->MaxWalkSpeed *= 0.7f; // 禁用冲刺在蓝图侧
			break;
		case ECopyableTrait::Breath:
			// 体力上限 ×0.5 + 暗角（蓝图侧）
			break;
		case ECopyableTrait::BodyTemp:
			// 所有输入 +80ms，点烛 2s→3.2s（SYS §6.5 最阴的一条）
			break;
		case ECopyableTrait::Voice:
			// 禁用麦克风上行 + 朗读交互（SYS-09）
			break;
		case ECopyableTrait::Ability:
			// 清空能力栈
			break;
		case ECopyableTrait::Alive:
			// 隐藏第八项：抄到即死，替死娃娃在此拦截一次 @trace SYS §6.5
			break;
		default: break;
		}
	}
}

void AUTCharacter::SetInkDepth(float DepthCm)
{
	InkDepthCm = DepthCm;
	// @design 技术方案 §4.6 深度→速度/起步/转向；这里给雏形分档，实装改为读数据层高度场
	if (InkDepthCm <= 0.f)        ApplyMovementProfile(3.4f, 0.15f, 180.f);
	else if (InkDepthCm <= 30.f)  ApplyMovementProfile(1.9f, 0.35f, 120.f);
	else if (InkDepthCm <= 70.f)  ApplyMovementProfile(1.3f, 0.60f, 80.f);
	else                          ApplyMovementProfile(1.0f, 0.90f, 55.f);
}

void AUTCharacter::ApplyMovementProfile(float Speed, float AccelTime, float TurnRate)
{
	UCharacterMovementComponent* Move = GetCharacterMovement();
	Move->MaxWalkSpeed = Speed;
	Move->MaxAcceleration = AccelTime > 0.f ? Speed / AccelTime : 3000.f;
	Move->RotationRate = FRotator(0.f, TurnRate, 0.f);
}
