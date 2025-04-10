// Copyright Just Wingin It Games


#include "MyPlayerController.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "MyHud.h"
#include "AFeb25/Global/GameLog.h"
#include "AFeb25/Selection/SelectionComp.h"
#include "Kismet/KismetInputLibrary.h"
#include "Net/UnrealNetwork.h"

namespace PControllerHelpers
{
	static bool IsShiftKeyDown(const APlayerController* PC)
	{
		bool bIsShiftKeyDown = PC->PlayerInput->IsPressed(EKeys::LeftShift);
		if (bIsShiftKeyDown)
		{
			return bIsShiftKeyDown;
		}
		const FSlateModifierKeysState KeysState = UKismetInputLibrary::GetModifierKeysState();
		bIsShiftKeyDown = UKismetInputLibrary::ModifierKeysState_IsShiftDown(KeysState);
		return bIsShiftKeyDown;
	}
}


// bool bIsShiftKeyDown = IsInputKeyDown(EKeys::LeftShift);
// if (!bIsShiftKeyDown)
// {
// 	const FSlateModifierKeysState KeysState = UKismetInputLibrary::GetModifierKeysState();
// 	bIsShiftKeyDown = UKismetInputLibrary::ModifierKeysState_IsShiftDown(KeysState);
// }

AMyPlayerController::AMyPlayerController()
{
}

void AMyPlayerController::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AMyPlayerController, SelectedActor)
}

void AMyPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	if (!BPConfig.DefaultInputMapping) { return; }

	const ULocalPlayer* Lp = GetLocalPlayer();
	UEnhancedInputLocalPlayerSubsystem* EnhancedInputSS = Lp->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>();
	check(EnhancedInputSS);

	EnhancedInputSS->AddMappingContext(BPConfig.DefaultInputMapping, 0);

	UEnhancedInputComponent* EnhancedInputComp = CastChecked<UEnhancedInputComponent>(InputComponent);

	check(BPConfig.Input_LeftClick);
	EnhancedInputComp->BindAction(BPConfig.Input_LeftClick, ETriggerEvent::Started, this, &ThisClass::LeftClickStarted);
	EnhancedInputComp->BindAction(BPConfig.Input_LeftClick, ETriggerEvent::Triggered, this, &ThisClass::LeftClickTriggered);
	EnhancedInputComp->BindAction(BPConfig.Input_LeftClick, ETriggerEvent::Canceled, this, &ThisClass::LeftClickComplete);
	EnhancedInputComp->BindAction(BPConfig.Input_LeftClick, ETriggerEvent::Completed, this, &ThisClass::LeftClickComplete);
}

void AMyPlayerController::SetSelectedActor(const AActor* NewClickedActor)
{
	if (SelectedActor == NewClickedActor) { return; }
	USelectionComp* NewSelectionComp = USelectionComp::GetSelectionComp(NewClickedActor);
	if (!NewSelectionComp) { return; }

	if (!HasAuthority())
	{
		Server_SetSelectedActor(NewClickedActor);
		return;
	}

	AActor* PrevClickedActor = SelectedActor;
	SelectedActor = const_cast<AActor*>(NewClickedActor);

	OnRep_SelectedActor(PrevClickedActor);
}

void AMyPlayerController::SetSelectedPawns(const TArray<APawn*>& InPawns)
{
	const TArray<APawn*> Prev = SelectedPawns;
	for (APawn* InPawn : InPawns)
	{
		// todo if (Pawn is not in my faction)
	}
	SelectedPawns = InPawns;
	// OnSelectedPawnsChanged.Broadcast(SelectedPawns, Prev);
}

void AMyPlayerController::LeftClickStarted(const FInputActionInstance& Instance)
{
	AActor* ActorClicked = GetSelectableActorUnderCursor();
	USelectionComp* SelectionCompClicked = USelectionComp::GetSelectionComp(ActorClicked);
	APawn* PawnClicked = ActorClicked ? Cast<APawn>(ActorClicked) : nullptr; // todo: do I need the ternary? or can I cast a nullptr
	bool bActorIsMyFaction = IsValid(ActorClicked); // todo: wait on faction system.
	bool bIsShiftKeyDown = PControllerHelpers::IsShiftKeyDown(this);

	// If I clicked on a pawn InMyFaction without shift?		Clear SelectedPawns, SetSelectedActor(ActorClicked)
	// If I clicked on a pawn InMyFaction with shift?			SetSelectedActor(ActorClicked)
	// If I clicked on a pawn !InMyFaction?						SetSelectedActor(ActorClicked)
	// If I clicked on a chest, door, other selectable object?	SetSelectedActor(ActorClicked)
	// If I click on nothing? StartMarquee

	if (!SelectionCompClicked)
	{
		AMyHud* MyHud = GetHudChecked<AMyHud>();
		MyHud->DrawMarquee(EMarqueeState::InitStarted);
		return;
	}

	SetSelectedActor(ActorClicked);

	if (PawnClicked && bActorIsMyFaction)
	{
		if (!bIsShiftKeyDown)
		{
			//~ clear SelectedPawns
			for (const APawn* SelectedPawn : SelectedPawns)
			{
				USelectionComp* PawnSelectionComp = USelectionComp::GetSelectionComp(SelectedPawn);
				if (HasAuthority()) //~ the player on the listen server
				{
					PawnSelectionComp->SetSelectingPlayer(nullptr);
				}
				else
				{
					Server_SelectionComp_SetSelectingPlayer(PawnSelectionComp, nullptr);
				}
			}
			SelectedPawns.Reset();
		}

		SelectedPawns.Add(PawnClicked);
		USelectionComp* PawnSelectionComp = USelectionComp::GetSelectionComp(PawnClicked);
		if (HasAuthority()) //~ the player on the listen server
		{
			PawnSelectionComp->SetSelectingPlayer(PlayerState);
		}
		else
		{
			Server_SelectionComp_SetSelectingPlayer(PawnSelectionComp, PlayerState);
		}

		LOG_GAME(Log, "Selected Pawns Changed");
		OnSelectedPawnsChanged.Broadcast();
	}


	/*
	// todo: clean this up.

	//[x] SetSelectedActor(): 	#shift,	&selectionComp	&actor,	#pawn,	#bIsMyFaction
	//[x] SelectedPawns.Empty:	!shift,	&selectionComp	#actor,	&pawn,	&bIsMyFaction
	//[x] SelectedPawns.Add: 	#shift,	&selectionComp	#actor,	&pawn,	&bIsMyFaction
	//[x] Hud->Init: 			#shift,	#selectionComp	#actor,	#pawn,	#bIsMyFaction

	//~ Set SelectedActor
	if (SelectionCompClicked)
	{
		SetSelectedActor(ActorClicked);
	}

	//~ SelectedPawns
	const bool bIsPawnInMyFaction = SelectionCompClicked && PawnClicked && bIsMyFaction;
	if (bIsPawnInMyFaction)
	{
		//~ clear SelectedPawns
		if (!bIsShiftKeyDown)
		{
			for (const APawn* SelectedPawn : SelectedPawns)
			{
				USelectionComp* PawnSelectionComp = USelectionComp::GetSelectionComp(SelectedPawn);
				PawnSelectionComp->NotifyDeselected(PlayerState);
			}
			SelectedPawns.Reset();
		}

		//~ add selected pawn
		SelectedPawns.AddUnique(PawnClicked);
		OnSelectedPawnsChanged.Broadcast();
		SelectionCompClicked->NotifySelected(PlayerState);
	}


	//~ Let Hud know.
	AMyHud* MyHud = GetHudChecked<AMyHud>();
	MyHud->DrawMarquee(EMarqueeState::InitStarted);
	*/
}

// todo: review UE TArray Container. RemoveAll, Empty, IsEmpty, Move, etc.

void AMyPlayerController::LeftClickTriggered(const FInputActionInstance& Instance)
{
	/*
	//~ PrepHud
	AMyHud* MyHud = GetHUD<AMyHud>();
	if (MyHud)
	{
		MyHud->DrawMarquee(EMarqueeState::DrawingTriggeredOnGoing);
	}
	*/
}

void AMyPlayerController::Server_SelectionComp_SetSelectingPlayer_Implementation(USelectionComp* SelectionComp, APlayerState* InPlayerState)
{
	SelectionComp->SetSelectingPlayer(InPlayerState);
}

void AMyPlayerController::LeftClickComplete(const FInputActionInstance& Instance)
{
	AMyHud* MyHud = GetHudChecked<AMyHud>();
	bool bWasDrawingMarquee = MyHud->bShouldDrawMarquee;
	if (bWasDrawingMarquee)
	{
		MyHud->DrawMarquee(EMarqueeState::Stop);
	}

	// AActor* ActorClicked = GetSelectableActorUnderCursor();
	// USelectionComp* SelectionCompClicked = USelectionComp::GetSelectionComp(ActorClicked);
	// APawn* PawnClicked = ActorClicked ? Cast<APawn>(ActorClicked) : nullptr; // todo: do I need the ternary? or can I cast a nullptr
	// bool bIsMyFaction = true; // todo: wait on faction system.
	bool bIsShiftKeyDown = PControllerHelpers::IsShiftKeyDown(this);

# if 1
	//~ consume MarqueePawns
	TArray<APawn*> MarqueePawns = MoveTemp(MyHud->MarqueePawns);
	if (!MarqueePawns.IsEmpty())
	{
		// clear SelectedPawns
		if (!bIsShiftKeyDown)
		{
			for (const APawn* SelectedPawn : SelectedPawns)
			{
				USelectionComp* PawnSelectionComp = USelectionComp::GetSelectionComp(SelectedPawn);
				if (HasAuthority()) //~ the player on the listen server
				{
					PawnSelectionComp->SetSelectingPlayer(nullptr);
				}
				else
				{
					Server_SelectionComp_SetSelectingPlayer(PawnSelectionComp, nullptr);
				}
			}
			SelectedPawns.Reset(MarqueePawns.Num());
		}
		
		for (const APawn* MarqueePawn : MarqueePawns)
		{
			USelectionComp* PawnSelectionComp = USelectionComp::GetSelectionComp(MarqueePawn);
			if (HasAuthority()) //~ the player on the listen server
			{
				PawnSelectionComp->SetSelectingPlayer(PlayerState);
			}
			else
			{
				Server_SelectionComp_SetSelectingPlayer(PawnSelectionComp, PlayerState);
			}
		}
		
		SelectedPawns.Append(MarqueePawns);
		SetSelectedActor(SelectedPawns[0]);
		LOG_GAME(Log, "Selected Pawns Changed");
		OnSelectedPawnsChanged.Broadcast();
	}
#endif

	// for (const APawn* MarqueePawn : MyHud->MarqueePawns)
	// {
	// 	USelectionComp* SelectionComp = USelectionComp::GetSelectionComp(MarqueePawn);
	// 	SelectionComp->NotifyEndMarqueeOver(PlayerState);
	// }
	// SelectedPawns.Reset(MyHud->MarqueePawns.Num());
	// SelectedPawns = MoveTemp(MyHud->MarqueePawns);
	// OnSelectedPawnsChanged.Broadcast();
	// for (const APawn* SelectedPawn : SelectedPawns)
	// {
	// 	USelectionComp* SelectionComp = USelectionComp::GetSelectionComp(SelectedPawn);
	// 	if (HasAuthority())
	// 	{
	// 		SelectionComp->SetSelectingPlayer(PlayerState);
	// 	}
	// 	else
	// 	{
	// 		Server_SelectionComp_SetSelectingPlayer(PlayerState, SelectionComp);
	// 	}
	// }


	/*
	// todo: if shift, add to SP and don't clear
	//~ PrepHud
	AMyHud* MyHud = GetHUD<AMyHud>();
	if (MyHud)
	{
		MyHud->DrawMarquee(EMarqueeState::Stop);
	}

	bool bShouldModifySelectedPawns = MyHud && !MyHud->MarqueePawns.IsEmpty();
	if (bShouldModifySelectedPawns)
	{
		bool bIsShiftKeyDown = PControllerHelpers::IsShiftKeyDown(this);
		if (!bIsShiftKeyDown)
		{
			for (const APawn* SelectedPawn : SelectedPawns)
			{
				USelectionComp* SelectionComp = USelectionComp::GetSelectionComp(SelectedPawn);
				SelectionComp->NotifyDeselected(PlayerState);
			}
			SelectedPawns.Reset(MyHud->MarqueePawns.Num());
			SelectedPawns = MoveTemp(MyHud->MarqueePawns);
			for (const APawn* SelectedPawn : SelectedPawns)
			{
				USelectionComp::GetSelectionComp(SelectedPawn)->NotifySelected(PlayerState);
			}
		}
		else
		{
			SelectedPawns.Append(MyHud->MarqueePawns);
			for (const APawn* MarqueePawn : MyHud->MarqueePawns)
			{
				USelectionComp* SelectionComp = USelectionComp::GetSelectionComp(MarqueePawn);
				SelectionComp->NotifySelected(PlayerState);
			}
			MyHud->MarqueePawns.Reset();
		}
		UE_LOG(LogTemp, Warning, TEXT("Hud.MarqueePawns.Num() = %d. Should be empty"), MyHud->MarqueePawns.Num())
		// todo: sort after faction system
		SetSelectedActor(SelectedPawns[0]);
	}
	*/
}

AActor* AMyPlayerController::GetSelectableActorUnderCursor() const
{
	FHitResult HitResult;
	GetHitResultUnderCursorByChannel(static_cast<ETraceTypeQuery>(ECC_Camera), true, HitResult);
	AActor* HitActor = HitResult.GetActor();
	if (!IsValid(HitActor))
	{
		return nullptr;
	}
	if (USelectionComp::GetSelectionComp(HitActor))
	{
		return HitActor;
	}
	return nullptr;
}

void AMyPlayerController::Server_SetSelectedActor_Implementation(const AActor* NewClickedActor)
{
	SetSelectedActor(NewClickedActor);
}

void AMyPlayerController::OnRep_SelectedActor(AActor* PrevSelectedActor)
{
	if (PrevSelectedActor == SelectedActor) { return; }
	
	USelectionComp* NewSelectionComp = USelectionComp::GetSelectionComp(SelectedActor);
	check(NewSelectionComp);
	USelectionComp* PrevSelectionComp = USelectionComp::GetSelectionComp(PrevSelectedActor);
	const FString PrevName = PrevSelectionComp ? PrevSelectionComp->GetNameAppellation().ToString() : GetNameSafe(PrevSelectedActor);
	LOG_GAME(Log, "SelectedActor Changed. Is=%s Was=%s", *NewSelectionComp->GetNameAppellation().ToString(), *PrevName);

	OnClickedActorChanged.Broadcast(SelectedActor, PrevSelectedActor);
	// if (HasAuthority())
	// {
	// 	NewSelectionComp->SetSelectingPlayer(PlayerState);
	// }
	// else
	// {
	// 	Server_SelectionComp_SetSelectingPlayer(NewSelectionComp, PlayerState);
	// }

	//~ reset the prev selection
	// if (PrevSelectionComp)
	// {
	// 	if (HasAuthority())
	// 	{
	// 		PrevSelectionComp->SetSelectingPlayer(nullptr);
	// 	}
	// 	else
	// 	{
	// 		Server_SelectionComp_SetSelectingPlayer(PrevSelectionComp, nullptr);
	// 	}
	// }
}
