// Copyright Just Wingin It Games


#include "MyPlayerController.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "MyHud.h"
#include "AFeb25/Global/GameLog.h"
#include "AFeb25/Selection/SelectionComp.h"
#include "GameFramework/PlayerState.h"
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

AMyPlayerController::AMyPlayerController()
{
	bShowMouseCursor = true;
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

	AActor* PrevSelectedActor = SelectedActor;
	SelectedActor = const_cast<AActor*>(NewClickedActor);

	const USelectionComp* PrevSelectionComp = USelectionComp::GetSelectionComp(PrevSelectedActor);
	LOG_GAME(Log, "SelectedActor Changed. Is=%s Was=%s", *NewSelectionComp->NameAppellation.ToString(), *(PrevSelectionComp ? PrevSelectionComp->NameAppellation.ToString() : GetNameSafe(PrevSelectedActor)));

	OnRep_SelectedActor(PrevSelectedActor);
}

void AMyPlayerController::OnRep_SelectedActor(AActor* PrevSelectedActor)
{
	if (PrevSelectedActor == SelectedActor) { return; }

	const USelectionComp* NewSelectionComp = USelectionComp::GetSelectionComp(SelectedActor);
	check(NewSelectionComp);
	const USelectionComp* PrevSelectionComp = USelectionComp::GetSelectionComp(PrevSelectedActor);

	LOG_GAME(Log, "SelectedActor Changed. Is=%s Was=%s", *NewSelectionComp->NameAppellation.ToString(), *(PrevSelectionComp ? PrevSelectionComp->NameAppellation.ToString() : GetNameSafe(PrevSelectedActor)));

	OnClickedActorChanged.Broadcast(SelectedActor, PrevSelectedActor);
}

void AMyPlayerController::SelectedPawnSelectingPlayerChanged_Event(APlayerState* NewPlayerState, APlayerState* PrevPlayer, USelectionComp* FromSelectionComp)
{
	// todo: test pawn death.
	if (NewPlayerState == PlayerState)
	{
		if (!FromSelectionComp->OnSelectingPlayerChanged.IsAlreadyBound(this, &ThisClass::SelectedPawnSelectingPlayerChanged_Event))
		{
			FromSelectionComp->OnSelectingPlayerChanged.AddDynamic(this, &ThisClass::SelectedPawnSelectingPlayerChanged_Event);
		}
	}
	else
	{
		if (FromSelectionComp->OnSelectingPlayerChanged.IsAlreadyBound(this, &ThisClass::SelectedPawnSelectingPlayerChanged_Event))
		{
			FromSelectionComp->OnSelectingPlayerChanged.RemoveDynamic(this, &ThisClass::SelectedPawnSelectingPlayerChanged_Event);
		}
		APawn* FromPawn = Cast<APawn>(FromSelectionComp->GetOwner());
		check(FromPawn);
		int32 Index = SelectedPawns.Find(FromPawn);
		if (Index != INDEX_NONE)
		{
			SelectedPawns.RemoveAtSwap(Index);
			LOG_GAME(Log, "Selected Pawns Changed. %s usurped %s", *(NewPlayerState ? NewPlayerState->GetPlayerName() : GetNameSafe(NewPlayerState)), *(FromSelectionComp ? FromSelectionComp->NameAppellation.ToString() : GetNameSafe(FromPawn)));
			OnSelectedPawnsChanged.Broadcast();
		}
	}
}

void AMyPlayerController::LeftClickStarted(const FInputActionInstance& Instance)
{
	AActor* ActorClicked = GetSelectableActorUnderCursor();
	USelectionComp* SelectionCompClicked = USelectionComp::GetSelectionComp(ActorClicked);
	if (!SelectionCompClicked)
	{
		AMyHud* MyHud = GetHudChecked<AMyHud>();
		MyHud->DrawMarquee(EMarqueeState::InitStarted);
		return;
	}

	SetSelectedActor(ActorClicked);

	// todo: do some light abstraction of some of this logic. 

	APawn* PawnClicked = Cast<APawn>(ActorClicked);
	bool bActorIsMyFaction = IsValid(ActorClicked); // todo: wait on faction system.
	if (PawnClicked && bActorIsMyFaction)
	{
		const bool bIsShiftKeyDown = PControllerHelpers::IsShiftKeyDown(this);
		if (!bIsShiftKeyDown)
		{
			//~ clear SelectedPawns
			for (const APawn* SelectedPawn : SelectedPawns)
			{
				USelectionComp* PawnSelectionComp = USelectionComp::GetSelectionComp(SelectedPawn);
				SelectionComp_SetSelectingPlayer(PawnSelectionComp, nullptr);
			}
			SelectedPawns.Reset();
		}

		//~ update Selections
		SelectedPawns.Add(PawnClicked);
		SelectionComp_SetSelectingPlayer(SelectionCompClicked, PlayerState);

		LOG_GAME(Log, "Selected Pawns Changed");
		OnSelectedPawnsChanged.Broadcast();
	}
}

// todo: test shift down, marquee start, shift up then marquee end.
// FEEDBACK: SelectedPawn source of truth at SelectionComp.SelectingPlayer & remove This.SelectedPawns[], GState.PawnsInFaction[] for GetFactionPawns()
// Use LeftMouse, set Select actor on mouse up.
// Try wrighting all Hud logic in this class just to see how it would work.

void AMyPlayerController::LeftClickComplete(const FInputActionInstance& Instance)
{
	AMyHud* MyHud = GetHudChecked<AMyHud>();
	const bool bWasDrawingMarquee = MyHud->bShouldDrawMarquee;
	if (bWasDrawingMarquee)
	{
		MyHud->DrawMarquee(EMarqueeState::Stop);
	}

	//~ consume MarqueePawns
	TArray<APawn*> MarqueePawns = MoveTemp(MyHud->MarqueePawns);
	if (!MarqueePawns.IsEmpty())
	{
		// clear SelectedPawns
		const bool bIsShiftKeyDown = PControllerHelpers::IsShiftKeyDown(this);
		if (!bIsShiftKeyDown)
		{
			for (const APawn* SelectedPawn : SelectedPawns)
			{
				USelectionComp* PawnSelectionComp = USelectionComp::GetSelectionComp(SelectedPawn);
				SelectionComp_SetSelectingPlayer(PawnSelectionComp, nullptr);
			}
			SelectedPawns.Reset(MarqueePawns.Num());
		}

		//~ Add MarqueePawns
		for (const APawn* MarqueePawn : MarqueePawns)
		{
			USelectionComp* PawnSelectionComp = USelectionComp::GetSelectionComp(MarqueePawn);
			SelectionComp_SetSelectingPlayer(PawnSelectionComp, PlayerState);
		}

		SelectedPawns.Append(MarqueePawns);
		SetSelectedActor(SelectedPawns[0]);
		LOG_GAME(Log, "Selected Pawns Changed");
		OnSelectedPawnsChanged.Broadcast();
	}
}

AActor* AMyPlayerController::GetSelectableActorUnderCursor() const
{
	FHitResult HitResult;
	GetHitResultUnderCursorByChannel(BPConfig.SelectableActorTraceChannel, true, HitResult);
	AActor* HitActor = HitResult.GetActor();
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

void AMyPlayerController::Server_SelectionComp_SetSelectingPlayer_Implementation(USelectionComp* SelectionComp, APlayerState* InPlayerState)
{
	SelectionComp->SetSelectingPlayer(InPlayerState);
}

void AMyPlayerController::SelectionComp_SetSelectingPlayer(USelectionComp* SelectionComp, APlayerState* InPlayerState)
{
	if (HasAuthority()) //~ include the player on the listen server
	{
		SelectionComp->SetSelectingPlayer(InPlayerState);
	}
	else
	{
		Server_SelectionComp_SetSelectingPlayer(SelectionComp, InPlayerState);
	}
	
	if (InPlayerState == PlayerState)
	{
		if (!SelectionComp->OnSelectingPlayerChanged.IsAlreadyBound(this, &ThisClass::SelectedPawnSelectingPlayerChanged_Event))
		{
			SelectionComp->OnSelectingPlayerChanged.AddDynamic(this, &ThisClass::SelectedPawnSelectingPlayerChanged_Event);
		}
	}
	else
	{
		if (SelectionComp->OnSelectingPlayerChanged.IsAlreadyBound(this, &ThisClass::SelectedPawnSelectingPlayerChanged_Event))
		{
			SelectionComp->OnSelectingPlayerChanged.RemoveDynamic(this, &ThisClass::SelectedPawnSelectingPlayerChanged_Event);
		}
	}
}
