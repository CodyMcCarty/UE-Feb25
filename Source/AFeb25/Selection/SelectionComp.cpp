// Copyright Just Wingin It Games


#include "SelectionComp.h"

#include "Net/UnrealNetwork.h"


USelectionComp::USelectionComp(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
	SetIsReplicatedByDefault(true);
}

void USelectionComp::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(USelectionComp, SelectingPlayer);
}

void USelectionComp::BeginPlay()
{
	Super::BeginPlay();
}

void USelectionComp::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

void USelectionComp::SetSelectingPlayer(APlayerState* NewPlayerState)
{
	if (HasAuthority())
	{
		if (SelectingPlayer == NewPlayerState) { return; }
		APlayerState* PrevPlayer = SelectingPlayer;
		SelectingPlayer = NewPlayerState;
		OnRep_SelectingPlayer(PrevPlayer);
	}
	else
	{
		Server_SetSelectingPlayer(NewPlayerState);
	}
}

void USelectionComp::OnRep_SelectingPlayer(APlayerState* PrevPlayer)
{
	OnSelectingPlayerChanged.Broadcast(SelectingPlayer, PrevPlayer);
}

void USelectionComp::Server_SetSelectingPlayer_Implementation(APlayerState* PlayerState)
{
	SetSelectingPlayer(PlayerState);
}
