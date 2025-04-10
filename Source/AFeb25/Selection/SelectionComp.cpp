// Copyright Just Wingin It Games


#include "SelectionComp.h"

#include "SelectionInterface.h"
#include "AFeb25/Global/GameLog.h"
#include "GameFramework/PlayerState.h"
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
	ensureMsgf(GetOwner()->Implements<USelectionInterface>(), TEXT("%s does not implement SelectionInterface."), *OwnerName);
	ensureMsgf(ISelectionInterface::Execute_GetSelectionComp(GetOwner()), TEXT("%s does not override GetSelectionComp()."), *OwnerName);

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

void USelectionComp::NotifyBeginMarqueeOver(APlayerState* PlayerState)
{
	OnBeginMarqueeOver.Broadcast(PlayerState, SelectingPlayer, this);
}

void USelectionComp::NotifyEndMarqueeOver(APlayerState* PlayerState)
{
	OnEndMarqueeOver.Broadcast(PlayerState, SelectingPlayer, this);
}

void USelectionComp::SetSelectingPlayer(APlayerState* NewPlayerState)
{
	if (NewPlayerState == SelectingPlayer) { return; }
	APlayerState* OldPlayerState = SelectingPlayer;
	SelectingPlayer = NewPlayerState;
	LOG_GAME(Log, "%s's Selecting Player changed to %s from %s ", *GetNameSafe(GetOwner()), *GetNameSafe(SelectingPlayer), *GetNameSafe(OldPlayerState));
	OnRep_SelectingPlayer(OldPlayerState);
}

void USelectionComp::OnRep_SelectingPlayer(APlayerState* PrevPlayer)
{
	if (PrevPlayer == SelectingPlayer) { return; }
	LOG_GAME(Log, "%s's Selecting Player changed to %s from %s ", *GetNameSafe(GetOwner()), *GetNameSafe(SelectingPlayer), *GetNameSafe(PrevPlayer));
	OnSelectingPlayerChanged.Broadcast(SelectingPlayer, PrevPlayer, this);
}

void USelectionComp::Server_SetSelectingPlayer_Implementation(APlayerState* PlayerState)
{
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
