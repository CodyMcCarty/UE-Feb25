// Copyright Just Wingin It Games

#pragma once

#include "CoreMinimal.h"
#include "GenericTeamAgentInterface.h"
#include "ModularCharacter.h"
#include "AFeb25/Selection/SelectionInterface.h"

#include "Person.generated.h"

class USelectionComp;
class UInventoryGridComp;

/**
 * Todo Doc
 */
UCLASS()
class AFEB25_API APerson : public AModularCharacter, public ISelectionInterface, public IGenericTeamAgentInterface
{
	GENERATED_BODY()

public:
	APerson();
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void PossessedBy(AController* NewController) override;

protected:
	// virtual void BeginPlay() override;

public:
	// virtual void Tick(float DeltaTime) override;

protected:
	UPROPERTY(VisibleAnywhere, Category=Comp)
	TObjectPtr<UInventoryGridComp> InventoryComp;

	UPROPERTY(VisibleAnywhere, Category=Comp)
	TObjectPtr<USelectionComp> SelectionComp;

	UPROPERTY(Replicated, VisibleInstanceOnly, BlueprintReadOnly, Category=Info)
	FGenericTeamId CachedTeamId;

public:
	virtual USelectionComp* GetSelectionComp_Implementation() const override { return SelectionComp; }
	virtual FGenericTeamId GetGenericTeamId() const override { return CachedTeamId; }
	virtual void SetGenericTeamId(const FGenericTeamId& TeamID) override {} //~Does nothing
};
