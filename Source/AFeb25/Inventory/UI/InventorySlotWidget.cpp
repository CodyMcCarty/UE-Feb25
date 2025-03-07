// Copyright Just Wingin It Games


#include "InventorySlotWidget.h"

#include "AFeb25/Uns/MyGameUserSettings.h"
#include "Components/Spacer.h"

void UInventorySlotWidget::NativeConstruct()
{
	const int32 InventoryCellSize = CastChecked<UMyGameUserSettings>(GEngine->GetGameUserSettings())->GetInventoryCellSize();
	Size_Spacer->SetSize(FVector2D(InventoryCellSize, InventoryCellSize));
	Super::NativeConstruct();
}

void UInventorySlotWidget::HighlightSlot_Implementation(const bool bShouldHighlight)
{
	if (bShouldHighlight)
	{
		UE_LOG(LogTemp, Log, TEXT("Highlight Slot. Overwrite in BP."));
	}
	else
	{
		UE_LOG(LogTemp, Log, TEXT("UnHighlight Slot. Overwrite in BP."));
	}
}
