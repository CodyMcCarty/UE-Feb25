// Copyright Just Wingin It Games


#include "MyPlayerController.h"


AMyPlayerController::AMyPlayerController()
{
	// todo: input mode defaults in BP?
}

void AMyPlayerController::SetInputModeToDefault()
{
	FInputModeGameAndUI InputMode;
	InputMode.SetHideCursorDuringCapture(false);
	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::LockInFullscreen);
	SetInputMode(InputMode);
	bShowMouseCursor = true;
}

void AMyPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();
	
	SetInputModeToDefault();
}
