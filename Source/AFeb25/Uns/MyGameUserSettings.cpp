// Copyright Just Wingin It Games


#include "MyGameUserSettings.h"

UMyGameUserSettings::UMyGameUserSettings(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

void UMyGameUserSettings::SetToDefaults()
{
	Super::SetToDefaults();
	InventoryCellSize = 32;
}

void UMyGameUserSettings::SetInventoryCellSize(int32 NewCellSize)
{
	InventoryCellSize = NewCellSize;
}

int32 UMyGameUserSettings::GetInventoryCellSize() const
{
	return InventoryCellSize;
}
