// Copyright Just Wingin It Games


#include "InventoryGridWidget.h"

#include "AFeb25/Inventory/InventoryGridComp.h"
// #include "Player/Sand_PController.h"

void UInventoryGridWidget::NativeConstruct()
{
	Super::NativeConstruct(); //~super calls BP handler
}

bool UInventoryGridWidget::NativeOnDragOver(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation)
{
	return Super::NativeOnDragOver(InGeometry, InDragDropEvent, InOperation);
}

bool UInventoryGridWidget::NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation)
{
	return Super::NativeOnDrop(InGeometry, InDragDropEvent, InOperation);
}

