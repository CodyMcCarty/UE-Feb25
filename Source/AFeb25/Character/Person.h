// Copyright Just Wingin It Games

#pragma once

#include "CoreMinimal.h"
#include "ModularCharacter.h"
#include "AFeb25/Selection/SelectionInterface.h"

#include "Person.generated.h"


class USelectionComp;
class UInventoryGridComp;
/**
 * Todo Doc
 */
UCLASS()
class AFEB25_API APerson : public AModularCharacter, public ISelectionInterface
{
	GENERATED_BODY()

public:
	APerson();

	UPROPERTY(VisibleAnywhere, Category=Comp)
	TObjectPtr<UInventoryGridComp> InventoryComp;

	UPROPERTY(VisibleAnywhere, Category=Comp)
	TObjectPtr<USelectionComp> SelectionComp;
	
	virtual USelectionComp* GetSelectionComp_Implementation() const override { return SelectionComp;}
};
