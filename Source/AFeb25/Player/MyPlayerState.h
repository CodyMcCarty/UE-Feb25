// Copyright Just Wingin It Games

#pragma once

#include "CoreMinimal.h"
#include "ModularPlayerState.h"
#include "MyPlayerState.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPlayerColorChanged, FLinearColor, NewColor);

/**
 * todo: doc
 */
UCLASS()
class AFEB25_API AMyPlayerState : public AModularPlayerState
{
	GENERATED_BODY()

public:
	AMyPlayerState();
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;

protected:
	virtual void BeginPlay() override;

public:
	// virtual void Tick(float DeltaSeconds) override;
	UFUNCTION(BlueprintCallable, Category=MyPState)
	void SetPlayerColor(const FLinearColor& NewPlayerColor);

	UPROPERTY(BlueprintAssignable, Category=PState)
	FOnPlayerColorChanged OnPlayerColorChanged;

protected:
	UFUNCTION(Server, Reliable)
	void Server_SetPlayerColor(const FLinearColor& NewPlayerColor);
	
	UFUNCTION()
	void OnRep_PlayerColor(const FLinearColor& OldPlayerColor);

	UPROPERTY(ReplicatedUsing=OnRep_PlayerColor, VisibleInstanceOnly, BlueprintReadOnly, Getter, Setter, Category=Info)
	FLinearColor PlayerColor{FLinearColor::Gray};

public:
	UFUNCTION(BlueprintCallable, Category=MyPState)
	FLinearColor GetPlayerColor() const { return PlayerColor; }
};
