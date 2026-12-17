#include "UTGhostPerception.h"

UUTGhostPerception::UUTGhostPerception()
{
	PrimaryComponentTick.bCanEverTick = false; // 感知由外部事件驱动，不逐帧轮询
}

bool UUTGhostPerception::FeedSense(FName SenseName, float Weight)
{
	// 只有被启用的感官通道才计入——由具体鬼配置。
	bool bEnabled = false;
	if (SenseName == TEXT("Shadow"))   bEnabled = bUseShadow;
	if (SenseName == TEXT("Incomplete")) bEnabled = bUseIncomplete;
	if (SenseName == TEXT("Gaze"))     bEnabled = bUseGaze;
	if (SenseName == TEXT("Traits"))   bEnabled = bUseTraits;
	if (SenseName == TEXT("Sound"))    bEnabled = bUseSound;

	if (!bEnabled) return CurrentScore >= LockThreshold;

	// @trace SYS-10 记录最强的那一路，供死亡复盘"你违反了哪一条"
	if (Weight > 0.f && SenseName != DominantSense)
	{
		// 简化：谁贡献最大记为谁（实装维护一个 TMap<FName,float> 取最大）
		DominantSense = SenseName;
	}

	CurrentScore += Weight;
	return CurrentScore >= LockThreshold;
}

void UUTGhostPerception::Reset()
{
	CurrentScore = 0.f;
	DominantSense = NAME_None;
}
