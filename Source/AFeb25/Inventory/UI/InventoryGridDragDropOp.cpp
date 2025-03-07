// Copyright Just Wingin It Games


#include "InventoryGridDragDropOp.h"

void UInventoryGridDragDropOp::Init(UWidget* InDefaultDragVisual, EDragPivot InPivot, UInventoryItemInstance* InItemInstance, FVector2D InDragOffset, FVector2D InOffset /* 0,0 */)
{
	DefaultDragVisual = InDefaultDragVisual;
	Pivot = InPivot;
	Offset = InOffset;
	ItemInstance = InItemInstance;
	DragOffset = InDragOffset;
}
