// Copyright Epic Games, Inc. All Rights Reserved.
// Copyright Just Wingin It Games


#include "InventoryItemDefinition.h"

#include "AFeb25/Global/GameLog.h"
#include "AFeb25/Uns/MyGameUserSettings.h"
#include "Templates/SubclassOf.h"
#include "UObject/ObjectPtr.h"

UInventoryItemDefinition::UInventoryItemDefinition(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	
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
		LOG_GAME(Warning, "MyGameUserSettings DNE")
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
