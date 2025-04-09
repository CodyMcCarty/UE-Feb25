// Copyright Just Wingin It Games


#include "MyHud.h"

#include "AFeb25/Global/FrameworkBlueprintLibrary.h"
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
					SelectionComp->NotifyReleased(GetOwningPlayerController()->PlayerState);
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
}

void AMyHud::DrawMarquee_Impl()
{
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
			SelectionComp->NotifyMarqueeHovered(GetOwningPlayerController()->PlayerState);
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
				SelectionComp->NotifyMarqueeReleased(GetOwningPlayerController()->PlayerState);
			}
		}
	}
}
