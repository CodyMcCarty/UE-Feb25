// Copyright Epic Games, Inc. All Rights Reserved.
// Copyright Just Wingin It Games

#pragma once

// #include "CoreMinimal.h"
// #include "UObject/Object.h"

#include "InventoryItemDefinition.generated.h"

template <typename T> class TSubclassOf;

class UInventoryItemInstance;
struct FFrame;

/** Adds logic to an Item Definition such as SetStats, Equippable, and/or PickupIcon. */
UCLASS(DefaultToInstanced, EditInlineNew, Abstract)
class UInventoryItemFragment : public UObject
{
	GENERATED_BODY()

public:
	virtual void OnInstanceCreated(UInventoryItemInstance* ItemInstance) const {};
};

/** Static, non-runtime, info about an Item. Fragments can be added to describe this item. todo describe how memory works in doc. */
UCLASS(Blueprintable, Const, Abstract)
class AFEB25_API UInventoryItemDefinition : public UObject
{
	GENERATED_BODY()

public:
	UInventoryItemDefinition(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	virtual void PostInitProperties() override;
	

	/** Try to keep this on the small side, 32x32 to 256x256. One 4k texture is equivalent to ~16,000 32x32 or ~256 256x256 textures using BC1 compression. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FSlateBrush IconBrush;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FText DisplayName;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced)
	TArray<TObjectPtr<UInventoryItemFragment>> Fragments;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly) // todo sliders with ui max 10
	FIntPoint ItemSize{1,1};

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	int32 MaxStack = 1; // todo, make fragment

public:
	const UInventoryItemFragment* FindFragmentByClass(TSubclassOf<UInventoryItemFragment> FragmentClass) const; // todo: I think there's a version of this on the instance, maybe I should just use it?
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
The Network traffic uses a Fast array.
*/
