// Copyright Epic Games, Inc. All Rights Reserved.
// Copyright Just Wingin It Games


#include "InventoryItemDefinition.h"

#include "AFeb25/Uns/MyGameUserSettings.h"
#include "Templates/SubclassOf.h"
#include "UObject/ObjectPtr.h"

UInventoryItemDefinition::UInventoryItemDefinition(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	// const int32 InventoryCellSize = CastChecked<UMyGameUserSettings>(GEngine->GetGameUserSettings())->GetInventoryCellSize();
	// IconBrush.SetImageSize(ItemSize * InventoryCellSize);
}

void UInventoryItemDefinition::PostInitProperties()
{
	UObject::PostInitProperties();
	if (GEngine && GEngine->GetGameUserSettings())
	{
		const UMyGameUserSettings* MyGameUserSettings = Cast<UMyGameUserSettings>(GEngine->GetGameUserSettings());
		if (MyGameUserSettings)
		{
			IconBrush.SetImageSize(ItemSize * MyGameUserSettings->GetInventoryCellSize());
		}
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("MyGameUserSettings DNE"));
	}
}

const UInventoryItemFragment* UInventoryItemDefinition::FindFragmentByClass(TSubclassOf<UInventoryItemFragment> FragmentClass) const
{
	if (!FragmentClass) { return nullptr; }

	for (UInventoryItemFragment* Fragment : Fragments)
	{
		if (Fragment && Fragment->IsA(FragmentClass))
		{
			return Fragment;
		}
	}

	return nullptr;
}
