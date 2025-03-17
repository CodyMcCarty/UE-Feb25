// Copyright Just Wingin It Games

#pragma once

#include "CoreMinimal.h"
#include "CommonUserWidget.h"
#include "InventoryGridWidget.generated.h"

class UInventorySlotWidget;
class UInventoryGridComp;
/**
 * 
 */
UCLASS()
class AFEB25_API UInventoryGridWidget : public UCommonUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;
	virtual bool NativeOnDragOver(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation) override;
	virtual bool NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation) override;

protected:

	UPROPERTY(BlueprintReadOnly)
	TArray<UInventorySlotWidget*> SlotWidgets;
};
