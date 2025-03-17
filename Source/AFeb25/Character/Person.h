// Copyright Just Wingin It Games

#pragma once

#include "CoreMinimal.h"
#include "ModularCharacter.h"

#include "Person.generated.h"


class USelectionComp;
class UInventoryGridComp;
/**
 * Todo Doc
 */
UCLASS()
class AFEB25_API APerson : public AModularCharacter
{
	GENERATED_BODY()

public:
	APerson();

	UPROPERTY(VisibleAnywhere, Category=Info)
	TObjectPtr<UInventoryGridComp> InventoryComp;

	UPROPERTY(VisibleAnywhere, Category=Info)
	TObjectPtr<USelectionComp> SelectionComp;
	
protected:
};
