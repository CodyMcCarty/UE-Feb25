// Copyright Just Wingin It Games


#include "FrameworkBlueprintLibrary.h"


void UFrameworkBlueprintLibrary::SetInputMode_RTSStyle(APlayerController* PlayerController)
{
	if (PlayerController)
	{
		FInputModeGameAndUI InputMode;
		InputMode.SetHideCursorDuringCapture(false);
		InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
		PlayerController->SetInputMode(InputMode);
		PlayerController->SetShowMouseCursor(true);
	}
#if WITH_EDITOR
	else
	{
		FMessageLog("PIE").Error(FText::FromString("SetInputMode_RTSStyle expects a valid player controller as 'PlayerController' target"));
	}
#endif
}

FIntPoint UFrameworkBlueprintLibrary::SetInputMode_RTSStyleWithMouseSave(APlayerController* PlayerController, EInputMode InputMode, FIntPoint& SavedMousePos)
{
	if (PlayerController)
	{
		if (const ULocalPlayer* Lp = PlayerController->GetLocalPlayer(); Lp && Lp->ViewportClient && Lp->ViewportClient->Viewport)
		{
			FViewport* Viewport = Lp->ViewportClient->Viewport;
			switch (InputMode)
			{
			case EInputMode::RestoreCursor:
				{
					Viewport->SetMouse(SavedMousePos.X, SavedMousePos.Y);
					PlayerController->SetShowMouseCursor(true);
					SetInputMode_RTSStyle(PlayerController);
				}
				break;
			case EInputMode::HideCursor:
				{
					Viewport->GetMousePos(SavedMousePos);
					PlayerController->SetShowMouseCursor(false);
					PlayerController->SetInputMode(FInputModeGameOnly());
				}
			}
		}
	}
#if WITH_EDITOR
	else
	{
		FMessageLog("PIE").Error(FText::FromString("SetInputMode_RTSStyle expects a valid player controller as 'PlayerController' target"));
	}
#endif
	return SavedMousePos;
}
