// Copyright Just Wingin It Games


#include "InventoryItemIconWidget.h"

#include "InventoryGridDragDropOp.h"
#include "AFeb25/Inventory/InventoryItemDefinition.h"
#include "AFeb25/Inventory/InventoryItemInstance.h"
#include "Components/Image.h"


void UInventoryItemIconWidget::NativeConstruct()
{
	const TSubclassOf<UInventoryItemDefinition> ItemDefClass = ItemInstance->GetItemDef();
	if (ItemDefClass)
	{
		const UInventoryItemDefinition* ItemDef = GetDefault<UInventoryItemDefinition>(ItemDefClass);
		if (ItemDef)
		{
			// SetDesiredSizeInViewport(ItemDef.I)
			Icon_Image->SetBrush(ItemDef->IconBrush);
		}
	}

	Super::NativeConstruct(); //~ Super calls BPEvent.
}

FReply UInventoryItemIconWidget::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	const UWorld* World = GetWorld();
	if (!World || !World->IsGameWorld())
	{
		return Super::NativeOnMouseButtonDown(InGeometry, InMouseEvent);
	}

	const FKey EffectingButton = InMouseEvent.GetEffectingButton();
	if (EffectingButton == EKeys::LeftMouseButton)
	{
		DragOffset = InGeometry.AbsoluteToLocal(InMouseEvent.GetScreenSpacePosition());
		FReply Reply = FReply::Handled()
		       .DetectDrag(this->TakeWidget(), EKeys::LeftMouseButton)
		       .CaptureMouse(this->TakeWidget());
		return Reply;
	}
	// if (EffectingButton == EKeys::RightMouseButton)
	// {
	// 	// todo: send to an inventory. Prolly PC->sendItem or PC.GetInventoryManager.sendItem or Hud.sendItem or something.
	// }
	
	return Super::NativeOnMouseButtonDown(InGeometry, InMouseEvent); //~ Super calls BPEvent.
}

void UInventoryItemIconWidget::NativeOnDragDetected(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent, UDragDropOperation*& OutOperation)
{
	UInventoryGridDragDropOp* Op = NewObject<UInventoryGridDragDropOp>();
	Op->Init(this, EDragPivot::MouseDown, ItemInstance, DragOffset);
	OutOperation = Op;
	Super::NativeOnDragDetected(InGeometry, InMouseEvent, OutOperation); //~ Super calls BPEvent.
}
