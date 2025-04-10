// Copyright Just Wingin It Games

#pragma once

#include "CoreMinimal.h"
#include "AFeb25/Player/MyPlayerController.h"
#include "Components/GameFrameworkComponent.h"
#include "SelectionComp.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnSectionCompPStateSignature, APlayerState*, PlayerState, APlayerState*, PrevPlayer);

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class AFEB25_API USelectionComp : public UGameFrameworkComponent
{
	GENERATED_BODY()

public:
	USelectionComp(const FObjectInitializer& ObjectInitializer);
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void InitializeComponent() override;

protected:
	virtual void BeginPlay() override;

public:
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	// void NotifySelected(APlayerState* PlayerState);
	// void NotifyDeselected(APlayerState* PlayerState);
	void NotifyBeginMarqueeOver(APlayerState* PlayerState);
	void NotifyEndMarqueeOver(APlayerState* PlayerState);

	UPROPERTY(BlueprintAssignable, Category=SelectionComp)
	FOnSectionCompPStateSignature OnSelected;
	
	UPROPERTY(BlueprintAssignable, Category=SelectionComp)
	FOnSectionCompPStateSignature OnDeselected;
	
	UPROPERTY(BlueprintAssignable, Category=SelectionComp)
	FOnSectionCompPStateSignature OnBeginMarqueeOver;
	
	UPROPERTY(BlueprintAssignable, Category=SelectionComp)
	FOnSectionCompPStateSignature OnEndMarqueeOver;
	





	
	UFUNCTION(BlueprintCallable, Category=SelectionComp) // todo: blueprint auth only, it is a component with no net owner. How does narrative, shooter do it?
	void SetSelectingPlayer(APlayerState* NewPlayerState);

	UPROPERTY(BlueprintAssignable, Category=SelectionComp)
	FOnSectionCompPStateSignature OnSelectingPlayerChanged;

// protected:
	
	UFUNCTION()
	void OnRep_SelectingPlayer(APlayerState* PrevPlayer);

	UFUNCTION(Server, Reliable)
	void Server_SetSelectingPlayer(APlayerState* PlayerState);

	/** Name was already taken. A word or combination of words by which a person or thing is regularly known such as John Smith, table, or AK-47. defaults to class name without prefix. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Getter, Category=Info)
	FText NameAppellation;

	UPROPERTY(ReplicatedUsing=OnRep_SelectingPlayer, VisibleInstanceOnly, Getter, Setter, Category=Info)
	TObjectPtr<APlayerState> SelectingPlayer;

public:
	UFUNCTION(BlueprintCallable, Category=SelectionComp)
	APlayerState* GetSelectingPlayer() const { return SelectingPlayer; }

	UFUNCTION(BlueprintCallable, Category=SelectionComp, meta=(Keywords="Display"))
	FText GetNameAppellation() const { return NameAppellation; }

	UFUNCTION(BlueprintPure, Category=SelectionComp)
	static USelectionComp* GetSelectionComp(const AActor* FromActor);
};
