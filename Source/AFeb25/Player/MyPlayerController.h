// Copyright Just Wingin It Games

#pragma once

#include "CoreMinimal.h"
#include "CommonishPlayerController.h"

#include "MyPlayerController.generated.h"

class USelectionComp;
class UInputAction;
class UInputMappingContext;
struct FInputActionInstance;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnPCtrlSignature);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnPCtrlActorSignature, AActor*, NewActor, AActor*, PrevActor);

USTRUCT(BlueprintType)
struct FPCtrlBlueprintConfig
{
	GENERATED_BODY()
	
	/** If supplied, will be added with 0 priority. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UInputMappingContext> DefaultInputMapping;

	/** Is used to handle click events on actors that can be "Selected" and marquee selection. */
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UInputAction> Input_LeftClick;
	
	// The channel used to find actors with a selection component.
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TEnumAsByte<ETraceTypeQuery> SelectableActorTraceChannel{static_cast<ETraceTypeQuery>(ECC_Camera)};
};

/**
 * todo: doc AMyPlayerController
 */
UCLASS()
class AFEB25_API AMyPlayerController : public ACommonishPlayerController
{
	GENERATED_BODY()

public:
	AMyPlayerController();
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;

protected:
	virtual void SetupInputComponent() override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category=UserOptions, meta=(ShowOnlyInnerProperties, DisplayName="Player Controller Config"))
	FPCtrlBlueprintConfig BPConfig;

public:
	UPROPERTY(BlueprintAssignable, Category=PController)
	FOnPCtrlActorSignature OnClickedActorChanged;

	UPROPERTY(BlueprintAssignable, Category=PController)
	FOnPCtrlSignature OnSelectedPawnsChanged;

protected:
	UPROPERTY(ReplicatedUsing=OnRep_SelectedActor, VisibleInstanceOnly, Getter, Setter, Category=Info)
	TObjectPtr<AActor> SelectedActor{};

	/** The player's "Selectable" actor. could be a pawn in his faction, an enemy, or even furniture. */
	UFUNCTION(BlueprintCallable, Category=PController)
	void SetSelectedActor(const AActor* NewClickedActor);

	UFUNCTION()
	void OnRep_SelectedActor(AActor* PrevSelectedActor);

	UPROPERTY(VisibleInstanceOnly, Getter, Category=Info)
	TArray<APawn*> SelectedPawns{};
	
	UFUNCTION()
	void SelectedPawnSelectingPlayerChanged_Event(APlayerState* NewPlayerState, APlayerState* PrevPlayer, USelectionComp* FromSelectionComp);

	void LeftClickStarted(const FInputActionInstance& Instance);
	void LeftClickComplete(const FInputActionInstance& Instance);

	
	// todo: this need to also return the HitResult.
	/** Returns an actor that can be "Selected" under the cursor. */
	UFUNCTION(BlueprintCallable, Category=PController, meta=(Keywords="Get Hit Result Under Cursor"))
	AActor* GetSelectableActorUnderCursor() const;

public:
	/** The player's "Selectable" actor. could be a pawn in his faction, an enemy, or even furniture. */
	UFUNCTION(BlueprintCallable, Category=PController)
	AActor* GetSelectedActor() const { return SelectedActor; }

	/** The player can have multiple pawns (characters, vehicles, animals) selected from his faction. */
	UFUNCTION(BlueprintCallable, Category=PController)
	TArray<APawn*> GetSelectedPawns() const { return SelectedPawns; }

	template <class T>
	T* GetHudChecked() const
	{
		static_assert(TPointerIsConvertibleFromTo<T, AHUD>::Value, "'T' template must be derived from AHUD");
		T* Hud = GetHUD<T>();
		check(Hud);
		return Hud;
	}

protected:
	UFUNCTION(Server, Reliable)
	void Server_SetSelectedActor(const AActor* NewClickedActor);

	UFUNCTION(Server, Reliable)
	void Server_SelectionComp_SetSelectingPlayer(USelectionComp* SelectionComp, APlayerState* InPlayerState);
	void SelectionComp_SetSelectingPlayer(USelectionComp* SelectionComp, APlayerState* InPlayerState);
};
