// Copyright Epic Games, Inc. All Rights Reserved.
// Copyright Just Wingin It Games

#pragma once

// #include "CoreMinimal.h"
#include "AFeb25/System/GameplayTagStack.h"
#include "Templates/SubclassOf.h"

#include "InventoryItemInstance.generated.h"

class UInventoryItemDefinition;
class UInventoryItemFragment;
struct FGameplayTag;

/** Tracks per-instance item data such as stat tags. Allows for modifications that do not affect the static item definition. */
UCLASS(BlueprintType)
class AFEB25_API UInventoryItemInstance : public UObject
{
	GENERATED_BODY()

public:
	
	UInventoryItemInstance(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());
	virtual bool IsSupportedForNetworking() const override { return true; }

	/** Adds a specified number of stacks to the tag (does nothing if StackCount is below 1) */
	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category=Inventory)
	void AddStatTagStack(FGameplayTag Tag, int32 StackCount);

	/** Removes a specified number of stacks from the tag (does nothing if StackCount is below 1) */
	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category= Inventory)
	void RemoveStatTagStack(FGameplayTag Tag, int32 StackCount);

	/** Returns the stack count of the specified tag (or 0 if the tag is not present) */
	UFUNCTION(BlueprintCallable, Category=Inventory)
	int32 GetStatTagStackCount(FGameplayTag Tag) const;

	UFUNCTION(BlueprintCallable, Category=Inventory)
	bool HasStatTag(FGameplayTag Tag) const;

	UFUNCTION(BlueprintCallable, Category=Inventory)
	FIntPoint GetItemSize() const;

	TSubclassOf<UInventoryItemDefinition> GetItemDef() const { return ItemDef; }
	void SetItemDef(TSubclassOf<UInventoryItemDefinition> InDef);

	UFUNCTION(BlueprintCallable, BlueprintPure=false, meta=(DeterminesOutputType=FragmentClass))
	const UInventoryItemFragment* FindFragmentByClass(TSubclassOf<UInventoryItemFragment> FragmentClass) const;

	template <typename ResultClass>
	const ResultClass* FindFragmentByClass() const
	{
		return (ResultClass*)FindFragmentByClass(ResultClass::StaticClass());
	}

protected:
	/** Represents per instance properties or states such as ammo in magazine, durability, cooldown counts  */
	UPROPERTY(Replicated)
	FGameplayTagStackContainer StatTags;

	UPROPERTY(Replicated)
	TSubclassOf<UInventoryItemDefinition> ItemDef;

private:
	/** Allows `FInventoryList` to directly access private properties for serialization and replication. */
    friend struct FInventoryFastList;
};
