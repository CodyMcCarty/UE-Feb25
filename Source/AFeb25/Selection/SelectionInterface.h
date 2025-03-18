// Copyright Just Wingin It Games

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "SelectionInterface.generated.h"

class USelectionComp;
// This class does not need to be modified.
UINTERFACE()
class USelectionInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class AFEB25_API ISelectionInterface
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	/** Returns the Selection Comp to use for this actor. */
	UFUNCTION(BlueprintNativeEvent)
	USelectionComp* GetSelectionComp() const;

	virtual USelectionComp* GetSelectionComp_Implementation() const = 0;
};
