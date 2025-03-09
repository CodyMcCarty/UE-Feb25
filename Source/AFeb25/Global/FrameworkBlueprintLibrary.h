// Copyright Just Wingin It Games

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "FrameworkBlueprintLibrary.generated.h"

/** doc UEnum */
UENUM()
enum class EInputMode : uint8
{
	/** todo doc RestoreCursor */
	RestoreCursor,

	/** doc HideCursor */
	HideCursor
};

// todo: rename to core. this is gameplay independent.
/**
 * Has functions that any module or plugin for this game would use.  todo: make a GamePlayExtensionsBlueprintLibrary & subsystems when needed.
 */
UCLASS()
class AFEB25_API UFrameworkBlueprintLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintCallable, BlueprintCosmetic, Category="Input", meta=(DisplayName="Set Input Mode RTS Style", DefaultToSelf="PlayerController"))
	static void SetInputMode_RTSStyle(APlayerController* PlayerController);

	// todo just declare enum here? enum class ELogging { RestoreCursor, HideCursor }; if I don't need docs
	// todo: doc functions
	UFUNCTION(BlueprintCallable, BlueprintCosmetic, Category="Input", meta=(DisplayName="Set Input Mode RTS Style", DefaultToSelf="PlayerController"))
	static FIntPoint SetInputMode_RTSStyleWithMouseSave(APlayerController* PlayerController, EInputMode InputMode, UPARAM(ref)FIntPoint& SavedMousePos);
};
