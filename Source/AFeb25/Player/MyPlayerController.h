// Copyright Just Wingin It Games

#pragma once

#include "CoreMinimal.h"
#include "CommonishPlayerController.h"

#include "MyPlayerController.generated.h"

class USelectionComp;
struct FInputActionInstance;
class UInputAction;
class UInputMappingContext;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnPCtrlActorSignature, AActor*, NewActor, AActor*, PrevActor);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnPCtrlSignature);

USTRUCT(BlueprintType)
struct FPCtrlBlueprintConfig
{
	GENERATED_BODY()

	/** If supplied, will be added with 0 priority. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UInputMappingContext> DefaultInputMapping;

	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UInputAction> Input_LeftClick;

	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UInputAction> Input_RightClick;
};

/**
 * 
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
	UFUNCTION(BlueprintCallable, Category=PController)
	void SetSelectedActor(const AActor* NewClickedActor);

	UPROPERTY(BlueprintAssignable, Category=PController)
	FOnPCtrlActorSignature OnClickedActorChanged;
	
	UPROPERTY(BlueprintAssignable, Category=PController)
	FOnPCtrlSignature OnSelectedPawnsChanged;

	UFUNCTION(BlueprintCallable, Category=PController)
	void SetSelectedPawns(const TArray<APawn*>& InPawns);

protected:
	void LeftClickStarted(const FInputActionInstance& Instance);
	void LeftClickTriggered(const FInputActionInstance& Instance);
	UFUNCTION(Server, Reliable)
	void Server_SelectionComp_SetSelectingPlayer(USelectionComp* SelectionComp, APlayerState* InPlayerState);
	void LeftClickComplete(const FInputActionInstance& Instance);
	
	UPROPERTY(ReplicatedUsing=OnRep_SelectedActor, VisibleInstanceOnly, Getter, Setter, Category=Info)
	TObjectPtr<AActor> SelectedActor{};
	
	UPROPERTY(VisibleInstanceOnly, Getter, Setter, Category=Info)
	TArray<APawn*> SelectedPawns{};

public:
	UFUNCTION(BlueprintCallable, Category=PController)
	AActor* GetSelectedActor() const { return SelectedActor; }

	UFUNCTION(BlueprintCallable, Category=PController)
	TArray<APawn*> GetSelectedPawns() const { return SelectedPawns; }

	UFUNCTION(BlueprintCallable, Category=PController, meta=(Keywords="Get Hit Result Under Cursor"))
	AActor* GetSelectableActorUnderCursor() const;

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

	UFUNCTION(BlueprintCallable, Category=PController)
	void OnRep_SelectedActor(AActor* PrevSelectedActor);
};


