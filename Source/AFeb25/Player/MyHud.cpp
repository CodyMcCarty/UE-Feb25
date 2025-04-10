// Copyright Just Wingin It Games


#include "MyHud.h"

#include "AFeb25/Global/FrameworkBlueprintLibrary.h"
#include "AFeb25/Global/GameLog.h"
#include "AFeb25/Selection/SelectionComp.h"

AMyHud::AMyHud()
{
	MarqueeColor = FLinearColor::Blue.CopyWithNewOpacity(0.2f);
}

void AMyHud::BeginPlay()
{
	Super::BeginPlay();
}

void AMyHud::DrawHUD()
{
	Super::DrawHUD();
	if (bShouldDrawMarquee)
	{
		DrawMarquee_Impl();
	}
}

void AMyHud::DrawMarquee(const EMarqueeState& MarqueeState)
{
	switch (MarqueeState)
	{
	case EMarqueeState::InitStarted: // StartMarqueeSelection
		{
			UFrameworkBlueprintLibrary::GetMousePos(GetOwningPlayerController(), MarqueeStartMousePos);
			if (!MarqueePawns.IsEmpty())
			{
				LOG_GAME(Warning, "MarqueePawns should be empty, but is %d", MarqueePawns.Num());
				MarqueePawns.Reset();
			}
			bShouldDrawMarquee = true;
		}
		break;
	case EMarqueeState::DrawingTriggeredOnGoing: // UpdateMarqueeSelection
		{
			
		}
		break;
	case EMarqueeState::Stop: // EndMarqueeSelection
		{
			bShouldDrawMarquee = false;
		}
		break;
	}
	/*
	UFrameworkBlueprintLibrary::GetMousePos(GetOwningPlayerController(), MarqueeCurrMousePos);
	switch (MarqueeState)
	{
	case EMarqueeState::InitStarted:
		{
			MarqueeStartMousePos = MarqueeCurrMousePos;
			
			for (const APawn* Pawn : MarqueePawns)
			{
				USelectionComp* SelectionComp = USelectionComp::GetSelectionComp(Pawn);
				if (SelectionComp)
				{
					SelectionComp->NotifyDeselected(GetOwningPlayerController()->PlayerState);
				}
			}
			MarqueePawns.Reset();
		}
		break;
	case EMarqueeState::DrawingTriggeredOnGoing:
		{
			bShouldDrawMarquee = true;
		}
		break;
	case EMarqueeState::Stop:
		{
			bShouldDrawMarquee = false;
			
			for (auto It = MarqueePawns.CreateIterator(); It; ++It)
			{
				APawn* Pawn = *It;
				if (!IsValid(Pawn))
				{
					It.RemoveCurrent();
				}
			}
		}
		break;
	}
	*/
}

void AMyHud::DrawMarquee_Impl()
{
	FIntPoint CurrMousePos;
	UFrameworkBlueprintLibrary::GetMousePos(GetOwningPlayerController(), CurrMousePos);

	const float Width = CurrMousePos.X - MarqueeStartMousePos.X;
	const float Height = CurrMousePos.Y - MarqueeStartMousePos.Y;
	DrawRect(MarqueeColor, MarqueeStartMousePos.X, MarqueeStartMousePos.Y, Width, Height);

	TArray<APawn*> OutPawnsInRect{};
	GetActorsInSelectionRectangle<APawn>(MarqueeStartMousePos, CurrMousePos, OutPawnsInRect, false);

	
	for (APawn* Pawn : OutPawnsInRect)
	{
		if (!IsValid(Pawn))
		{
			continue;
		}
		USelectionComp* SelectionComp = USelectionComp::GetSelectionComp(Pawn);
		bool bCanBeMarqueeSelected = true; // todo: replace with faction system
		if (SelectionComp && bCanBeMarqueeSelected)
		{
			MarqueePawns.AddUnique(Pawn);
			SelectionComp->NotifyBeginMarqueeOver(GetOwningPlayerController()->PlayerState);
		}
	}

	//~ Remove Marqueed Actors that Have left the rectangle
	for (int i = MarqueePawns.Num() - 1; i >= 0; i--)
	{
		APawn* MarqueedPawn = MarqueePawns[i];
		if (!OutPawnsInRect.Contains(MarqueedPawn))
		{
			MarqueePawns.RemoveAt(i);
			USelectionComp* SelectionComp = USelectionComp::GetSelectionComp(MarqueedPawn);
			if (SelectionComp)
			{
				SelectionComp->NotifyEndMarqueeOver(GetOwningPlayerController()->PlayerState);
			}
		}
	}

	
	/*
	// if (IsCtrlKeyDown()) { return; }
	
	const float Width = MarqueeCurrMousePos.X - MarqueeStartMousePos.X;
	const float Height = MarqueeCurrMousePos.Y - MarqueeStartMousePos.Y;
	DrawRect(MarqueeColor, MarqueeStartMousePos.X, MarqueeStartMousePos.Y, Width, Height);

	//~ Add Actors under the rectangle
	TArray<APawn*> OutPawnsInRect{};
	GetActorsInSelectionRectangle<APawn>(MarqueeStartMousePos, MarqueeCurrMousePos, OutPawnsInRect, false);
	for (APawn* Pawn : OutPawnsInRect)
	{
		if (!IsValid(Pawn))
		{
			continue;
		}
		USelectionComp* SelectionComp = USelectionComp::GetSelectionComp(Pawn);
		bool bCanBeMarqueeSelected = true; // todo: replace with faction system
		if (SelectionComp && bCanBeMarqueeSelected)
		{
			MarqueePawns.AddUnique(Pawn);
			SelectionComp->NotifyBeginMarqueeOver(GetOwningPlayerController()->PlayerState);
		}
	}

	//~ Remove Marqueed Actors that Have left the rectangle
	for (int i = MarqueePawns.Num() - 1; i >= 0; i--)
	{
		APawn* MarqueedPawn = MarqueePawns[i];
		if (!OutPawnsInRect.Contains(MarqueedPawn))
		{
			MarqueePawns.RemoveAt(i);
			USelectionComp* SelectionComp = USelectionComp::GetSelectionComp(MarqueedPawn);
			if (SelectionComp)
			{
				SelectionComp->NotifyEndMarqueeOver(GetOwningPlayerController()->PlayerState);
			}
		}
	}
	*/
}
