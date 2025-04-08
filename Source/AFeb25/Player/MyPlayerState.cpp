// Copyright Just Wingin It Games


#include "MyPlayerState.h"

#include "AFeb25/Global/GameLog.h"
#include "Net/UnrealNetwork.h"

namespace PStateHelpers
{
	static FLinearColor MakePlayerColorPieId()
	{
		FLinearColor NewPlayerColor(FMath::FRand(), FMath::FRand(), FMath::FRand(), 1.f);
#if WITH_EDITOR
		int32 PieId = UE::GetPlayInEditorID();
		switch (PieId)
		{
		case 0: NewPlayerColor = FLinearColor::Red;
			break;
		case 1: NewPlayerColor = FLinearColor::Green;
			break;
		case 2: NewPlayerColor = FLinearColor::Blue;
			break;
		default: NewPlayerColor = FLinearColor::Yellow;
		}
#endif

		return NewPlayerColor;
	}
}

AMyPlayerState::AMyPlayerState()
{
}

void AMyPlayerState::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AMyPlayerState, PlayerColor);
}

void AMyPlayerState::BeginPlay()
{
	Super::BeginPlay();

	const APlayerController* PC = GetPlayerController();
	if (PC && PC->IsLocalController())
	{
		const FLinearColor PlayerColorPieId = PStateHelpers::MakePlayerColorPieId();
		SetPlayerColor(PlayerColorPieId);
	}
}

void AMyPlayerState::SetPlayerColor(const FLinearColor& NewPlayerColor)
{
	if (NewPlayerColor.Equals(PlayerColor)) { return;}
	
	if (!HasAuthority())
	{
		Server_SetPlayerColor(NewPlayerColor);
		// return; //~ comment to Predicatively set the color on the client.
	}

	const FLinearColor OldColor = PlayerColor;
	PlayerColor = NewPlayerColor;
	LOG_GAME(Log, "NewColor=%s", *NewPlayerColor.ToString());
	OnRep_PlayerColor(OldColor);
}

void AMyPlayerState::Server_SetPlayerColor_Implementation(const FLinearColor& NewPlayerColor)
{
	SetPlayerColor(NewPlayerColor);
}

void AMyPlayerState::OnRep_PlayerColor(const FLinearColor& OldPlayerColor)
{
	OnPlayerColorChanged.Broadcast(PlayerColor);
}
