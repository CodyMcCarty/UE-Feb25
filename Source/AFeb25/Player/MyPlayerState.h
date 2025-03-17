// Copyright Just Wingin It Games

#pragma once

#include "CoreMinimal.h"
#include "ModularPlayerState.h"
#include "MyPlayerState.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPlayerColorChanged, FLinearColor, NewColor);

/**
 * 
 */
UCLASS()
class AFEB25_API AMyPlayerState : public AModularPlayerState
{
	GENERATED_BODY()

public:
	AMyPlayerState();
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;

	virtual void PostInitializeComponents() override;

protected:
	virtual void BeginPlay() override;

public:
	UFUNCTION(BlueprintAuthorityOnly, BlueprintCallable, Category=MyPState)
	void SetPlayerColor(FLinearColor NewPlayerColor);

	UFUNCTION(Server, Reliable, BlueprintCallable, Category=MyPState)
	void Server_SetPlayerColor(FLinearColor NewPlayerColor);

	UPROPERTY(BlueprintAssignable, Category=PState)
	FOnPlayerColorChanged OnPlayerColorChanged;

	UPROPERTY(ReplicatedUsing=OnRep_PlayerColor, VisibleInstanceOnly, BlueprintReadOnly, Category=Info)
	FLinearColor PlayerColor{FLinearColor::Gray};

protected:
	UFUNCTION()
	void OnRep_PlayerColor();

	FLinearColor MakePlayerColorPieId();
};
