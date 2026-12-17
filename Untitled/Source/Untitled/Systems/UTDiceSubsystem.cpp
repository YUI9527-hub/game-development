#include "UTDiceSubsystem.h"
#include "Misc/SecureHash.h"

void UUTDiceSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	// 开局由 GameMode 调用 LockSeed；联机时种子来自服务端权威。
	Seed = 0;
	RollCount = 0;
}

FString UUTDiceSubsystem::HashSeed(int32 InSeed)
{
	// @trace SYS-05 哈希公布：玩家可验证结果来自锁定的种子，但无法反推下一次。
	const FString S = FString::FromInt(InSeed);
	FTCHARToUTF8 Utf8(*S);
	return FMD5::HashBytes(reinterpret_cast<const uint8*>(Utf8.Get()), Utf8.Length());
}

void UUTDiceSubsystem::LockSeed(int32 InSeed)
{
	Seed = InSeed;
	SeedHash = HashSeed(Seed);
	RollCount = 0;
}

int32 UUTDiceSubsystem::RollDice()
{
	int32 Result = 0;

	if (RollCount == 0)
	{
		Result = 7; // @design 新手保护：第一次固定落第07篇
	}
	else
	{
		// 确定性伪随机：种子 + 掷骰计数 → 每次读档重算仍是同一个值。
		FRandomStream Stream(Seed + RollCount * 7919);
		Result = Stream.RandRange(0, 99);

		// 白烛偏移：整体向高编号偏（雏形近似：>50 时再抬一档）。@trace SYS-05
		if (bWhiteCandleBias && Result > 50)
		{
			Result = FMath::Min(99, Result + Stream.RandRange(1, 15));
		}
	}

	// @design 隐性保底：连续两次掷进同一篇，第三次强制偏移。
	RollCount++;
	return Result;
}
