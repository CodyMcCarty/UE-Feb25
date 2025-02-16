// Copyright Just Wingin It Games


#include "Player/Sand_Hud.h"

#include "Game/Sand_GState.h"
#include "Interaction/Sand_ActorComp.h"
#include "Kismet/KismetInputLibrary.h"
#include "Player/Sand_PController.h"

#pragma region Lifecycle
ASand_Hud::ASand_Hud()
{
}

void ASand_Hud::BeginPlay()
{
	Super::BeginPlay();
	// TArray<APawn*> FactionPawns = GetWorld()->GetGameStateChecked<ASand_GState>()->PlayerSquad; // todo what happened to GetGameStateChecked?
	ASand_GState* SandGState = GetWorld()->GetGameState<ASand_GState>();
	check(SandGState);
	TArray<APawn*> FactionPawns = SandGState->PlayerSquad;
	if (!FactionPawns.IsEmpty())
	{
		MarqueePawnsAddAndNotify(FactionPawns[0]);
	}
}

void ASand_Hud::DrawHUD()
{
	Super::DrawHUD();

	if (bShouldDrawMarquee)
	{
		DrawMarquee_Impl();
	}
}
#pragma endregion Lifecycle

void ASand_Hud::DrawMarquee(const EMarqueeState MarqueeState)
{
	ASand_PController* PC = GetOwningPCChecked<ASand_PController>();
	switch (MarqueeState)
	{
	case EMarqueeState::InitStarted:
		PC->GetMousePosition(StartMousePos.X, StartMousePos.Y);
		CurrMousePos = StartMousePos;
		MarqueePawnsAddAndNotify(Cast<APawn>(PC->GetClickableActorUnderCursor()));

		break;
	case EMarqueeState::DrawingTriggeredOnGoing:
		bShouldDrawMarquee = true;
		PC->GetMousePosition(CurrMousePos.X, CurrMousePos.Y);
		break;
	case EMarqueeState::Stop:
		bShouldDrawMarquee = false;
		MarqueePawnsSort();
		break;
	}
}

void ASand_Hud::DrawMarquee_Impl()
{
	if (IsCtrlKeyDown()) { return; }

	//~ DrawRect
	const float Width = CurrMousePos.X - StartMousePos.X;
	const float Height = CurrMousePos.Y - StartMousePos.Y;
	DrawRect(MarqueeColor, StartMousePos.X, StartMousePos.Y, Width, Height);

	//~ Add Actors under the rectangle
	TArray<APawn*> OutPawnsInRect{};
	GetActorsInSelectionRectangle<APawn>(StartMousePos, CurrMousePos, OutPawnsInRect, false);
	for (APawn* Pawn : OutPawnsInRect)
	{
		USand_ActorComp* SandActorComp = USand_ActorComp::GetSandActorComp(Pawn);
		if (SandActorComp && SandActorComp->CanBeMarqueeSelected())
		{
			MarqueePawnsAddAndNotify_Impl(Pawn);
		}
	}

	//~ Remove Marqueed Actors that Have left the rectangle
	for (int i = MarqueePawns.Num() - 1; i >= 0; i--)
	{
		APawn* MarqueedPawn = MarqueePawns[i];
		if (!OutPawnsInRect.Contains(MarqueedPawn))
		{
			MarqueePawnsRemoveAndNotify_Impl(MarqueedPawn, i);
		}
	}
}

void ASand_Hud::MarqueePawnsAddAndNotify(APawn* MarqueePawn, const bool bSetPCsClickedActor/*true*/)
{
	const bool bIsCtrlKeyDown = IsCtrlKeyDown();
	if (!bIsCtrlKeyDown)
	{
		MarqueePawnsClearAndNotify();
	}
	
	if (!MarqueePawn) { return; }
	USand_ActorComp* SandActorComp = USand_ActorComp::GetSandActorComp(MarqueePawn);
	if (!SandActorComp && !SandActorComp->CanBeMarqueeSelected()) { return; }
	
	if (bSetPCsClickedActor)
	{
		GetOwningPCChecked<ASand_PController>()->SetClickedActor(MarqueePawn);
	}
	MarqueePawnsAddAndNotify_Impl(MarqueePawn);

	if (bIsCtrlKeyDown)
	{
		MarqueePawnsSort();
	}
}

void ASand_Hud::MarqueePawnsAddAndNotify_Impl(APawn* MarqueePawn)
{
	if (!MarqueePawn) { return; }
	MarqueePawns.AddUnique(MarqueePawn);
	USand_ActorComp::GetSandActorComp(MarqueePawn)->NotifyActorMarqueeSelected();
	OnPawnMarqueeStatusChanged.Broadcast(MarqueePawn, true);
}

void ASand_Hud::MarqueePawnsRemoveAndNotify_Impl(APawn* MarqueePawn, int32 Index/*INDEX_NONE*/)
{
	if (!MarqueePawn) { return; }

	if (Index)
	{
		MarqueePawns.RemoveAt(Index, 1, EAllowShrinking::No);
	}
	else
	{
		MarqueePawns.RemoveSingle(MarqueePawn);
	}

	USand_ActorComp::GetSandActorComp(MarqueePawn)->NotifyActorMarqueeReleased();
	OnPawnMarqueeStatusChanged.Broadcast(MarqueePawn, false);
}

void ASand_Hud::MarqueePawnsClearAndNotify()
{
	for (int i = MarqueePawns.Num() - 1; i >= 0; i--)
	{
		MarqueePawnsRemoveAndNotify_Impl(MarqueePawns[i], i);
	}
}

void ASand_Hud::MarqueePawnsSort()
{
	if (MarqueePawns.Num() == 0) { return; }

	TArray<APawn*> SortedMarqueePawns{};
	// TArray<APawn*> FactionPawns = GetWorld()->GetGameStateChecked<ASand_GState>()->PlayerSquad; // todo what happened to GetGameStateChecked?
	ASand_GState* SandGState = GetWorld()->GetGameState<ASand_GState>();
	check(SandGState);
	TArray<APawn*> FactionPawns = SandGState->PlayerSquad;
	for (APawn* Pawn : FactionPawns)
	{
		if (MarqueePawns.Contains(Pawn))
		{
			SortedMarqueePawns.Add(Pawn);
		}
	}
	MarqueePawns = SortedMarqueePawns;
}

#pragma region NutsAndBolts
bool ASand_Hud::IsCtrlKeyDown() const
{
	ASand_PController* PC = GetOwningPCChecked<ASand_PController>();
	bool bIsCtrlKeyDown = PC->IsInputKeyDown(EKeys::LeftControl);
	
	if (!bIsCtrlKeyDown)
	{
		const FSlateModifierKeysState KeysState = UKismetInputLibrary::GetModifierKeysState();
		bIsCtrlKeyDown = UKismetInputLibrary::ModifierKeysState_IsControlDown(KeysState);
	}
	
	return bIsCtrlKeyDown;
}
#pragma endregion NutsAndBolts
