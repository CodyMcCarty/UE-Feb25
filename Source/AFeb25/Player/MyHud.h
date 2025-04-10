// Copyright Just Wingin It Games

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "MyHud.generated.h"

UENUM(BlueprintType)
enum class EMarqueeState : uint8
{
	InitStarted,
	DrawingTriggeredOnGoing,
	Stop
};

/**
 * todo: doc
 * Manages the widgets and UI for the game.
 */
UCLASS()
class AFEB25_API AMyHud : public AHUD
{
	GENERATED_BODY()

public:
	AMyHud();

protected:
	virtual void BeginPlay() override;

public:
	virtual void DrawHUD() override;

	/** Called to box select actors. Typically, this would be called when the player presses the left mouse button. */
	UFUNCTION(BlueprintCallable, Category=SandHud, meta=(Keywords="rect box select click add"))
	void DrawMarquee(const EMarqueeState& MarqueeState);

	/** The Pawns under the Marquee box selection. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category=Info)
	TArray<APawn*> MarqueePawns{};

protected:
	void DrawMarquee_Impl();
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category=UserOptions)
	FLinearColor MarqueeColor;
	
	FIntPoint MarqueeStartMousePos;
	APlayerState* OwningPlayerState;

public:
	bool bShouldDrawMarquee{false};
};
