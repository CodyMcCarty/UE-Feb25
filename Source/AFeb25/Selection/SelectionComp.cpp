// Copyright Just Wingin It Games


#include "SelectionComp.h"

#include "SelectionInterface.h"
#include "AFeb25/Global/GameLog.h"
#include "AFeb25/Global/NetLogBPFL.h"
#include "GameFramework/PlayerState.h"
#include "Kismet/GameplayStatics.h"
#include "Net/UnrealNetwork.h"


USelectionComp::USelectionComp(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
	SetIsReplicatedByDefault(true);
	bAutoActivate = true;
	bWantsInitializeComponent = true;
}

void USelectionComp::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(USelectionComp, SelectingPlayer);
}

void USelectionComp::InitializeComponent()
{
	Super::InitializeComponent();

	const FString OwnerName = GetNameSafe(GetOwner());
	ensureMsgf(GetOwner()->Implements<USelectionInterface>(), TEXT("%s does not implement SelectionInterface."), *GetNameSafe(GetOwner()));
	ensureMsgf(ISelectionInterface::Execute_GetSelectionComp(GetOwner()), TEXT("%s does not override GetSelectionComp()."), *GetNameSafe(GetOwner()));

	if (NameAppellation.IsEmptyOrWhitespace() || NameAppellation.EqualTo(FText()))
	{
		FString Name = OwnerName;
		int32 i;
		if (Name.FindChar('_', i))
		{
			Name = Name.RightChop(i + 1);
		}
		i = Name.Find("_C_UAID", ESearchCase::CaseSensitive);
		if (i > 1)
		{
			Name = Name.Left(i);
		}
		NameAppellation = FText::FromString(Name);
	}
}

void USelectionComp::BeginPlay()
{
	Super::BeginPlay();
}

void USelectionComp::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

// void USelectionComp::NotifySelected(APlayerState* PlayerState) 
// {
// 	if (PlayerState == SelectingPlayer) { return; }
// 	LOG_DEBUG_NET(GetOwner(), "from %s", *GetNameSafe(PlayerState));
// 	OnSelected.Broadcast(PlayerState, SelectingPlayer);
// }
//
// void USelectionComp::NotifyDeselected(APlayerState* PlayerState) 
// {
// 	LOG_DEBUG_NET(GetOwner(), "from %s", *GetNameSafe(PlayerState));
// 	OnDeselected.Broadcast(PlayerState, SelectingPlayer);
// }

void USelectionComp::NotifyBeginMarqueeOver(APlayerState* PlayerState)
{
	// LOG_DEBUG_NET(GetOwner(), "from %s", *GetNameSafe(PlayerState));
	OnBeginMarqueeOver.Broadcast(PlayerState, SelectingPlayer);
}

void USelectionComp::NotifyEndMarqueeOver(APlayerState* PlayerState)
{
	// LOG_DEBUG_NET(GetOwner(), "from %s", *GetNameSafe(PlayerState));
	OnEndMarqueeOver.Broadcast(PlayerState, SelectingPlayer);
}

void USelectionComp::SetSelectingPlayer(APlayerState* NewPlayerState)
{
	if (NewPlayerState == SelectingPlayer) { return; }
	// LOG_DEBUG_NET(GetOwner(), "from %s", *GetNameSafe(SelectingPlayer));
	APlayerState* OldPlayerState = SelectingPlayer;
	SelectingPlayer = NewPlayerState;
	LOG_GAME(Log, "%s's Selecting Player changed to %s from %s ", *GetNameSafe(GetOwner()), *GetNameSafe(SelectingPlayer), *GetNameSafe(OldPlayerState));
	OnRep_SelectingPlayer(OldPlayerState);

	/*
	if (!HasAuthority())
	{
		LOG_DEBUG_NET(GetOwner(), "%s does NOT have auth", *GetNameSafe(NewPlayerState));
		Server_SetSelectingPlayer(NewPlayerState);
	}
	else
	{
		LOG_DEBUG_NET(GetOwner(), "%s does have auth", *GetNameSafe(NewPlayerState));
		APlayerState* PrevPlayer = SelectingPlayer;
		SelectingPlayer = NewPlayerState;
		LOG_GAME(Log, "SelectingPlayer Changed. Is=%s, Was=%s", *GetNameSafe(SelectingPlayer), *GetNameSafe(PrevPlayer));
		OnRep_SelectingPlayer(PrevPlayer);
	}
	*/

	/*
	if (HasAuthority())
	{
		if (SelectingPlayer == NewPlayerState) { return; }
		APlayerState* PrevPlayer = SelectingPlayer;
		SelectingPlayer = NewPlayerState;
		LOG_GAME(Log, "SelectingPlayer Changed. Is=%s, Was=%s", *GetNameSafe(SelectingPlayer), *GetNameSafe(PrevPlayer));
		OnRep_SelectingPlayer(PrevPlayer);
	}
	else
	{
		Server_SetSelectingPlayer(NewPlayerState);
	}
	*/
}

void USelectionComp::OnRep_SelectingPlayer(APlayerState* PrevPlayer)
{
	// LOG_DEBUG_NET(GetOwner(), "from %s", *GetNameSafe(SelectingPlayer));
	if (PrevPlayer == SelectingPlayer) { return; }
	LOG_GAME(Log, "%s's Selecting Player changed to %s from %s ", *GetNameSafe(GetOwner()), *GetNameSafe(SelectingPlayer), *GetNameSafe(PrevPlayer));
	OnSelectingPlayerChanged.Broadcast(SelectingPlayer, PrevPlayer);

	if (SelectingPlayer)
	{
		APlayerController* PC = SelectingPlayer->GetPlayerController();
		if (PC && PC->IsLocalPlayerController())
		{
			OnSelected.Broadcast(SelectingPlayer, PrevPlayer);
		}
	}
	else
	{
		OnDeselected.Broadcast(nullptr, PrevPlayer);
	}
}

void USelectionComp::Server_SetSelectingPlayer_Implementation(APlayerState* PlayerState)
{
	LOG_DEBUG_NET(GetOwner(), "from %s", *GetNameSafe(PlayerState));
	SetSelectingPlayer(PlayerState);
}

USelectionComp* USelectionComp::GetSelectionComp(const AActor* FromActor)
{
	if (IsValid(FromActor) && FromActor->Implements<USelectionInterface>())
	{
		return ISelectionInterface::Execute_GetSelectionComp(FromActor);
	}
	return nullptr;
}
