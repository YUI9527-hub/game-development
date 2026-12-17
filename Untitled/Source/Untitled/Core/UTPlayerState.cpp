#include "UTPlayerState.h"
#include "Net/UnrealNetwork.h"

void AUTPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(AUTPlayerState, BookName);
	DOREPLIFETIME(AUTPlayerState, Corruption);
	DOREPLIFETIME(AUTPlayerState, bDiceDebt);
	DOREPLIFETIME(AUTPlayerState, bIsDowned);
	DOREPLIFETIME(AUTPlayerState, DownedTimer);
	DOREPLIFETIME(AUTPlayerState, LostTraits);
}
