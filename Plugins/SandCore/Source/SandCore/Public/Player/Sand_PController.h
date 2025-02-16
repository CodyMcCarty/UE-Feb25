// Copyright Just Wingin It Games

#pragma once

#include "CoreMinimal.h"
#include "ModularPlayerController.h"
#include "Sand_PController.generated.h"

class ASand_Hud;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnPCtrlActorSignature, AActor*, NewActor, AActor*, PrevActor);
/**
 * todo doc
 */
UCLASS()
class SANDCORE_API ASand_PController : public AModularPlayerController
{
	GENERATED_BODY()
#pragma region Lifecycle

public:
	ASand_PController();

protected:
	virtual void BeginPlay() override;
#pragma endregion Lifecycle

private:
	/** The current selected actor. Must have a SandActorComp(todo rename). */
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category=SandPC, Setter, Getter, meta=(AllowPrivateAccess))
	TObjectPtr<AActor> ClickedActor{}; // todo needs to pass old clicked actor for unbind in widget.

public:
	/** Convenience function to restore starting input mode. Helpful during rotate bc we don't want to show the mouse cursor. */
	UFUNCTION(BlueprintCallable, Category="Input")
	void SetInputModeToDefault();

	/** The most likely cause of failure is no one is selected. */
	UFUNCTION(BlueprintCallable, BlueprintPure=false, Category=SandPC, meta=(ExpandBoolAsExecs="ReturnValue", Keywords="Selected Click"))
	bool GetMarqueedPawnsIsValid(TArray<APawn*>& MarqueedPawns) const;

	UFUNCTION(BlueprintCallable, Category="Game|Player", meta=(Keywords="Get Hit Result Under Cursor"))
	AActor* GetClickableActorUnderCursor() const;
	
	UPROPERTY(BlueprintAssignable)
	FOnPCtrlActorSignature OnClickedActorChanged;

#pragma region NutsAndBolts

public:
	AActor* GetClickedActor() const { return ClickedActor; }
	void SetClickedActor(AActor* NewClickedActor);
	UFUNCTION(BlueprintCallable, BlueprintPure=false, Category=HUD, meta=(ExpandBoolAsExecs="ReturnValue", Keywords="Hud"))
	bool GetSandHudIsValid(ASand_Hud*& AsSandHud) const;
#pragma endregion NutsAndBolts
};
