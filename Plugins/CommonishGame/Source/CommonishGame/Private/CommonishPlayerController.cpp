// Copyright Just Wingin It Games


#include "CommonishPlayerController.h"

#include "CommonishLocalPlayer.h"

ACommonishPlayerController::ACommonishPlayerController(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

void ACommonishPlayerController::ReceivedPlayer()
{
	Super::ReceivedPlayer();

	if (UCommonishLocalPlayer* LocalPlayer = Cast<UCommonishLocalPlayer>(Player))
	{
		LocalPlayer->OnPlayerControllerSet.Broadcast(LocalPlayer, this);

		if (PlayerState)
		{
			LocalPlayer->OnPlayerStateSet.Broadcast(LocalPlayer, PlayerState);
		}
	}
}

void ACommonishPlayerController::SetPawn(APawn* InPawn)
{
	Super::SetPawn(InPawn);

	if (UCommonishLocalPlayer* LocalPlayer = Cast<UCommonishLocalPlayer>(Player))
	{
		LocalPlayer->OnPlayerPawnSet.Broadcast(LocalPlayer, InPawn);
	}
}

void ACommonishPlayerController::OnPossess(class APawn* APawn)
{
	Super::OnPossess(APawn);

	if (UCommonishLocalPlayer* LocalPlayer = Cast<UCommonishLocalPlayer>(Player))
	{
		LocalPlayer->OnPlayerPawnSet.Broadcast(LocalPlayer, APawn);
	}
}

void ACommonishPlayerController::OnUnPossess()
{
	Super::OnUnPossess();

	if (UCommonishLocalPlayer* LocalPlayer = Cast<UCommonishLocalPlayer>(Player))
	{
		LocalPlayer->OnPlayerPawnSet.Broadcast(LocalPlayer, nullptr);
	}
}

void ACommonishPlayerController::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();

	if (PlayerState)
	{
		if (UCommonishLocalPlayer* LocalPlayer = Cast<UCommonishLocalPlayer>(Player))
		{
			LocalPlayer->OnPlayerStateSet.Broadcast(LocalPlayer, PlayerState);
		}
	}
}
