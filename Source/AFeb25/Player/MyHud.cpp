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
	case EMarqueeState::InitStarted: 
		{
			UFrameworkBlueprintLibrary::GetMousePos(GetOwningPlayerController(), MarqueeStartMousePos);
			OwningPlayerState = GetOwningPlayerController()->PlayerState;
			if (!MarqueePawns.IsEmpty())
			{
				LOG_GAME(Warning, "MarqueePawns should be empty, but is %d. Removing elements...", MarqueePawns.Num());
				for (auto It = MarqueePawns.CreateIterator(); It; ++It)
				{
					const APawn* MarqueePawn = *It;
					USelectionComp* SelectionComp = USelectionComp::GetSelectionComp(MarqueePawn);
					if (SelectionComp)
					{
						SelectionComp->NotifyEndMarqueeOver(OwningPlayerState);
					}
					It.RemoveCurrent();
				}
			}
			bShouldDrawMarquee = true;
		}
		break;
	case EMarqueeState::DrawingTriggeredOnGoing: 
		break;
	case EMarqueeState::Stop:
		{
			bShouldDrawMarquee = false;
		}
		break;
	}
}

void AMyHud::DrawMarquee_Impl()
{
	FIntPoint CurrMousePos;
	UFrameworkBlueprintLibrary::GetMousePos(GetOwningPlayerController(), CurrMousePos);

	const float Width = CurrMousePos.X - MarqueeStartMousePos.X;
	const float Height = CurrMousePos.Y - MarqueeStartMousePos.Y;
	DrawRect(MarqueeColor, MarqueeStartMousePos.X, MarqueeStartMousePos.Y, Width, Height);

	TArray<APawn*> OutPawnsInRect{};
	OutPawnsInRect.Reserve(10);
	GetActorsInSelectionRectangle<APawn>(MarqueeStartMousePos, CurrMousePos, OutPawnsInRect, false);
	
	for (APawn* Pawn : OutPawnsInRect)
	{
		USelectionComp* SelectionComp = USelectionComp::GetSelectionComp(Pawn);
		bool bCanBeMarqueeSelected = true; // todo: replace with faction system
		if (SelectionComp && bCanBeMarqueeSelected)
		{
			MarqueePawns.AddUnique(Pawn);
			SelectionComp->NotifyBeginMarqueeOver(OwningPlayerState);
		}
	}

	//~ Remove Marqueed Actors that Have left the rectangle
	for (int32 i = MarqueePawns.Num(); i-- > 0;)
	{
		APawn* MarqueedPawn = MarqueePawns[i];
		if (!OutPawnsInRect.Contains(MarqueedPawn))
		{
			USelectionComp* SelectionComp = USelectionComp::GetSelectionComp(MarqueedPawn);
			if (SelectionComp)
			{
				SelectionComp->NotifyEndMarqueeOver(OwningPlayerState);
			}
			MarqueePawns.RemoveAt(i, EAllowShrinking::No);
		}
	}
}
