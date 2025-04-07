// Copyright Just Wingin It Games


#include "FrameworkBlueprintLibrary.h"


void UFrameworkBlueprintLibrary::SetInputMode_RTSStyle(APlayerController* PlayerController)
{
	if (PlayerController)
	{
		FInputModeGameAndUI GameAndUIInputMode;
		GameAndUIInputMode.SetHideCursorDuringCapture(false);
		GameAndUIInputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
		PlayerController->SetInputMode(GameAndUIInputMode);
		PlayerController->SetShowMouseCursor(true);
	}
#if WITH_EDITOR
	else
	{
		FMessageLog("PIE").Error(FText::FromString("SetInputMode_RTSStyle expects a valid player controller as 'PlayerController' target"));
	}
#endif
}

void UFrameworkBlueprintLibrary::SetInputMode_RTSStyleWithMouseSave(APlayerController* PlayerController, EInputMode InputMode, FIntPoint& MousePosSnapshot)
{
	if (PlayerController)
	{
		switch (InputMode)
		{
		case EInputMode::RestoreCursor:
			{
				SetMousePos(PlayerController, MousePosSnapshot);
				SetInputMode_RTSStyle(PlayerController);
			}
			break;
		case EInputMode::HideCursor:
			{
				PlayerController->SetShowMouseCursor(false);
				GetMousePos(PlayerController, MousePosSnapshot);
				PlayerController->SetInputMode(FInputModeGameOnly());
			}
			break;
		}
	}
#if WITH_EDITOR
	else
	{
		FMessageLog("PIE").Error(FText::FromString("SetInputMode_RTSStyle expects a valid player controller as 'PlayerController' target"));
	}
#endif
}

bool UFrameworkBlueprintLibrary::GetMousePos(APlayerController* PlayerController, FIntPoint& MousePos)
{
	if (PlayerController)
	{
		if (const ULocalPlayer* Player = PlayerController->GetLocalPlayer())
		{
			if (const UGameViewportClient* ViewportClient = Player->ViewportClient)
			{
				if (FViewport* Viewport = ViewportClient->Viewport)
				{
					Viewport->GetMousePos(MousePos);
					if (MousePos.X >= 0 && MousePos.Y >= 0)
					{
						return true;
					}
				}
			}
		}
	}
	return false;
}

void UFrameworkBlueprintLibrary::SetMousePos(APlayerController* PlayerController, const FIntPoint& MousePos)
{
	if (PlayerController)
	{
		if (const ULocalPlayer* Player = PlayerController->GetLocalPlayer())
		{
			if (const UGameViewportClient* ViewportClient = Player->ViewportClient)
			{
				if (FViewport* Viewport = ViewportClient->Viewport)
				{
					Viewport->SetMouse(MousePos.X, MousePos.Y);
				}
			}
		}
	}
}
