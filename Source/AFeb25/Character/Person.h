// Copyright Just Wingin It Games

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystemInterface.h"
#include "GenericTeamAgentInterface.h"
#include "ModularCharacter.h"
#include "AFeb25/Selection/SelectionInterface.h"

#include "Person.generated.h"

class USandHealthAttributeSet;
class USandAbilitySystemComp;
class USelectionComp;
class UInventoryGridComp;

/**
 * Todo Doc
 */
UCLASS()
class AFEB25_API APerson : public AModularCharacter, public ISelectionInterface, public IGenericTeamAgentInterface, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	APerson();
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void PossessedBy(AController* NewController) override;
	virtual void OnRep_Controller() override;

protected:
	virtual void BeginPlay() override;

public:
	// virtual void Tick(float DeltaTime) override;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category=Comp)
	TObjectPtr<USelectionComp> SelectionComp;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category=Comp)
	TObjectPtr<USandAbilitySystemComp> SandAbilitySystemComp;

	UPROPERTY()
	TObjectPtr<USandHealthAttributeSet> HealthSet;

	UPROPERTY(Replicated, VisibleInstanceOnly, BlueprintReadOnly, Category=Info)
	FGenericTeamId CachedTeamId;

public:
	virtual USelectionComp* GetSelectionComp_Implementation() const override { return SelectionComp; }
	virtual FGenericTeamId GetGenericTeamId() const override { return CachedTeamId; }
	virtual void SetGenericTeamId(const FGenericTeamId& TeamID) override {} //~Does nothing
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override { return Cast<UAbilitySystemComponent>(SandAbilitySystemComp); }
};


