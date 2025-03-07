// Copyright Just Wingin It Games


#include "InventoryGridWidget.h"

#include "AFeb25/Inventory/InventoryGridComp.h"
// #include "Player/Sand_PController.h"

void UInventoryGridWidget::NativeConstruct()
{
	// ASand_PController& PC = GetOwningPlayerChecked<ASand_PController>();
	// PC.OnClickedActorChanged.AddDynamic(this, &ThisClass::PCtrlClickActorChangedEvent);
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

void UInventoryGridWidget::PCtrlClickActorChangedEvent(AActor* NewActor, AActor* PrevActor)
{
	NewActor->FindComponentByClass<UInventoryGridComp>();
	// todo: left off Displaying inventory here to make a faction system. AMI_...uproject has some logic I could use.
}
