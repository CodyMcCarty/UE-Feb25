// Copyright Just Wingin It Games


#include "MyPlayerState.h"

#include "AFeb25/Global/NetLogBPFL.h"
#include "Net/UnrealNetwork.h"


FString RoleToString(ENetRole Role)
{
	switch (Role)
	{
	case ENetRole::ROLE_Authority:
		{
			return FString("Authority");
		}
	case ENetRole::ROLE_SimulatedProxy:
		{
			return FString("SimulatedProxy");
		}
	case ENetRole::ROLE_AutonomousProxy:
		{
			return FString("AutonomousProxy");
		}
	case ENetRole::ROLE_None:
		{
			return FString("RoleNone");
		}
	default:
		{
			return FString("Unknown");
		}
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

void AMyPlayerState::PostInitializeComponents()
{
	Super::PostInitializeComponents();
}


void AMyPlayerState::BeginPlay()
{
	Super::BeginPlay();

	APlayerController* PC = GetPlayerController();
	if (PC && PC->IsLocalController())
	{
		FLinearColor PlayerColorPieId = MakePlayerColorPieId();
		Server_SetPlayerColor(PlayerColorPieId);
	}

	// FVector X(1.1, 1.1, 1.1);
	// bool B = true;
	// float F = 1.1;
	//
	// // LOG_DEBUG_NET("Zero Params");
	// LOG_DEBUG_NET("Params %s %s %f", *X.ToCompactString(), *LexToString(B), F);
}

void AMyPlayerState::SetPlayerColor(FLinearColor NewPlayerColor)
{
	PlayerColor = NewPlayerColor;
	OnRep_PlayerColor();
}


void AMyPlayerState::OnRep_PlayerColor() //FLinearColor PrevPlayerColor
{
	OnPlayerColorChanged.Broadcast(PlayerColor);
}

void AMyPlayerState::Server_SetPlayerColor_Implementation(FLinearColor NewPlayerColor)
{
	SetPlayerColor(NewPlayerColor);
}

FLinearColor AMyPlayerState::MakePlayerColorPieId()
{
	const APlayerController* PC = GetPlayerController();
	ENetRole L_LocalRole = GetLocalRole();
	ENetRole L_RemoteRole = GetRemoteRole();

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


	// int32 PieId = UE::GetPlayInEditorID();
	// ENetRole L_LocalRole = GetLocalRole();
	// ENetRole L_RemoteRole = GetRemoteRole();
	// const AActor* NetOwner = GetNetOwner();
	// FString Msg = FString::Printf(TEXT("NewColor=%s CurrColor=%s"), *NewPlayerColor.ToString(), *PlayerColor.ToString());
	// UE_LOG(LogTemp, Warning, TEXT("%hs | %s | PieId=%d | LocalRole=%s | RemoteRole=%s | NetOwner=%s"),
	// 	__FUNCTION__, *Msg, PieId, *RoleToString(L_LocalRole), *RoleToString(L_RemoteRole), *GetNameSafe(NetOwner))

	return NewPlayerColor;
}
