// Copyright Epic Games, Inc. All Rights Reserved.
// Copyright Just Wingin It Games

#pragma once

// #include "CoreMinimal.h"
// #include "UObject/Object.h"

#include "InventoryItemDefinition.generated.h"

template <typename T> class TSubclassOf;

class UInventoryItemInstance;
struct FFrame;

# pragma region Fragment
/** Adds logic to an Item Definition such as SetStats, Equippable, and/or PickupIcon. */
UCLASS(DefaultToInstanced, EditInlineNew, Abstract)
class UInventoryItemFragment : public UObject
{
	GENERATED_BODY()

public:
	virtual void OnInstanceCreated(UInventoryItemInstance* ItemInstance) const {};
};
# pragma endregion Fragment

/** Static, non-runtime, info about an Item. Fragments can be added to describe this item. todo describe how memory works in doc. */
UCLASS(Blueprintable, Const, Abstract)
class AFEB25_API UInventoryItemDefinition : public UObject
{
	GENERATED_BODY()

public:
	UInventoryItemDefinition(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get()); // todo does marking this as explicit, break any BPs?

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FText DisplayName;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced)
	TArray<TObjectPtr<UInventoryItemFragment>> Fragments;

public:
	const UInventoryItemFragment* FindFragmentByClass(TSubclassOf<UInventoryItemFragment> FragmentClass) const;
};

// note: if I need the static Item to modify before runtime, AND marking the Finder as BPCallable doesn't work, make a static Finder in a BPFuncLib.

/* ===== todo check my understanding of item memory usage with (DefaultToInstanced, EditInlineNew, Instanced) =======
If I make a sword and apple item definition in the editor.
The Sword gets a Melee Fragment, and the Apple gets a Food Fragment. They both get a Usable Fragment.
When the game starts the player gets 1 Sword and 2 Apples.  The NPC gets 4 Swords and 10 apples.
Then, in memory, I expect:
2 Definition (Sword + Apple). @~80 bytes
4 Fragments (1 Melee, 2 Usable, 1 Food). @~48 bytes
17 Instances (1Sword + 2Apples + 4Sword + 10Apples). @~424 bytes
Should be the same for network traffic.
*/
