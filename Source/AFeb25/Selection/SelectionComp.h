// Copyright Just Wingin It Games

#pragma once

#include "CoreMinimal.h"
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

protected:
	virtual void BeginPlay() override;

public:
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UFUNCTION(BlueprintCallable, Category=SelectionComp)
	APlayerState* GetSelectingPlayer() const { return SelectingPlayer; }

	UFUNCTION(BlueprintCallable, Category=SelectionComp)
	void SetSelectingPlayer(APlayerState* NewPlayerState);

	UPROPERTY(BlueprintAssignable, Category=SelectionComp) // todo category for delegate.
	FOnSectionCompPStateSignature OnSelectingPlayerChanged;

protected:
	UPROPERTY(ReplicatedUsing=OnRep_SelectingPlayer, VisibleAnywhere, Category=Info)
	TObjectPtr<APlayerState> SelectingPlayer;

	UFUNCTION()
	void OnRep_SelectingPlayer(APlayerState* PrevPlayer);
	
	UFUNCTION(Server, Reliable)
	void Server_SetSelectingPlayer(APlayerState* PlayerState);
};
