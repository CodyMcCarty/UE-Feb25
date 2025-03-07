// Copyright Just Wingin It Games

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/DragDropOperation.h"
#include "InventoryGridDragDropOp.generated.h"

class UInventoryItemInstance;
/**
 * 
 */
UCLASS()
class AFEB25_API UInventoryGridDragDropOp : public UDragDropOperation
{
public:

private:
	GENERATED_BODY()

public:
	void Init(UWidget* InDefaultDragVisual, EDragPivot InPivot, UInventoryItemInstance* InItemInstance, FVector2D InDragOffset, FVector2D InOffset=FVector2D::ZeroVector);

	UPROPERTY()
	UInventoryItemInstance * ItemInstance;

	FVector2D DragOffset;
};
