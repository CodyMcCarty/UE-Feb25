// Copyright Just Wingin It Games


#include "MyPlayerController.h"

#include "EnhancedInputSubsystems.h"
#include "AFeb25/Global/GameLog.h"
#include "AFeb25/Selection/SelectionComp.h"
#include "Net/UnrealNetwork.h"


AMyPlayerController::AMyPlayerController()
{
}

void AMyPlayerController::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME_CONDITION(AMyPlayerController, ClickedActor, COND_SkipOwner)
}

void AMyPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	const ULocalPlayer* Lp = GetLocalPlayer();
	UEnhancedInputLocalPlayerSubsystem* EnhancedInputSS = Lp->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>();
	check(EnhancedInputSS);
	
	if (BPConfig.DefaultInputMapping)
	{
		EnhancedInputSS->AddMappingContext(BPConfig.DefaultInputMapping, 0);
	}

	// UEnhancedInputComponent* EnhancedInputComp = CastChecked<UEnhancedInputComponent>(PlayerInputComponent);
}

void AMyPlayerController::SetClickedActor(AActor* NewClickedActor)
{
	if (HasAuthority())
	{
		if (ClickedActor == NewClickedActor) { return; }
		USelectionComp* NewSelectionComp = USelectionComp::GetSelectionComp(NewClickedActor);
		if (!NewSelectionComp) { return; }
		
		AActor* PrevClickedActor = ClickedActor;
		ClickedActor = NewClickedActor;
		LOG_GAME(Log, "ClickedActor Changed. Is=%s Was=%s", *GetNameSafe(ClickedActor), *GetNameSafe(PrevClickedActor));
		OnRep_ClickedActor(PrevClickedActor);
		NewSelectionComp->SetSelectingPlayer(PlayerState);

		//~ reset the prev selection
		USelectionComp* PrevSelectionComp = USelectionComp::GetSelectionComp(PrevClickedActor);
		if (PrevSelectionComp)
		{
			PrevSelectionComp->SetSelectingPlayer(nullptr);
		}
	}
	else
	{
		Server_SetClickedActor(NewClickedActor);
	}
}

void AMyPlayerController::SetSelectedMembers(TArray<APawn*> InMembers)
{
	const TArray<APawn*> Prev = SelectedMembers;
	for (APawn* InMember : InMembers)
	{
		// todo if (Member is not in my faction)
	}
	SelectedMembers = InMembers;
	// OnSelectedMembersChanged.Broadcast(SelectedMembers, Prev);
}


void AMyPlayerController::Server_SetClickedActor_Implementation(AActor* NewClickedActor)
{
	SetClickedActor(NewClickedActor);
}

void AMyPlayerController::OnRep_ClickedActor(AActor* PrevClickedActor)
{
	OnClickedActorChanged.Broadcast(ClickedActor, PrevClickedActor);
}
