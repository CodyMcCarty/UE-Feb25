// Copyright Epic Games, Inc. All Rights Reserved.
// Copyright Just Wingin It Games

#pragma once

#include "CoreMinimal.h"
#include "Components/GameFrameworkComponent.h"
#include "Net/Serialization/FastArraySerializer.h"
#include "InventoryGridComp.generated.h"

struct FInventoryFastEntry;
class UInventoryItemDefinition;
class UInventoryItemInstance;
class UInventoryGridEntry;
class UInventoryGridComp;
struct FInventoryFastList;

/* msg for gpt
1: Yeah, an item definition with static data, and an item instance class with runtime data.  I will do a some composition over inheritance with Item fragments and GameplayTagStackContainer like in the Lyra example project.
2: Yeah, there could be the FFastArray plus a separate structure.
3: If any inventory is full, then it would send an entire 20x20 array. However, most of the time an inventory only has a few items in it, so I only want to send the small array of items over the network.
4: I'm unsure how I'm going to handle stacking items with charges.  I have that idea about having the large stack count and breaking that down when shown in the widget. We'll have to brain storm when we get to those items.
5: Server authoritative.  The first transaction to reach the server will be the one that happens in the event of a conflict. Unless you have some considerations I should think about or a better plan.  Let's start with not partial or predicted, and see how bad that is.  If it needs work, we'll do something about it.  
6: a backpack can have a backpack in it, but it must be an empty backpack. Containers can have a backpack with stuff in it.  The backpacks will have this behavior.  If a backpack is droped on the floor by a player and another player picks it up, it will have the same items in it that were in it when the first player dropped it.  
7: There is not system in place for relevancy rules or actively interacting with it, but there will be. 
8: 1 to 10 fragments.  I don't know how they will need to interact yet.
9: Most inventories will be about 15 x 15 and have 1 to 5 items with most items 1x1 to 2x3 in size in them making them about 3% full (7(slots taken)/225(total slots)). 
10: I will handle those cases by making their max stack 1 or 0 probably. 
	
 */

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FInventoryChangedSignature, UInventoryGridItem*, ItemData);

/** Holds data related to a grid-based inventory item */
UCLASS(BlueprintType)
class AFEB25_API UInventoryGridItem : public UObject
{
	GENERATED_BODY()
public:
	UInventoryGridItem(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	/** Returns Item Definition's MaxStack or INDEX_NONE (-1) if not found */
	UFUNCTION(BlueprintCallable, Category=Inventory)
	int32 GetMaxStack() const;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UInventoryItemInstance> Instance{nullptr};

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	FIntPoint TopLeftPos{FIntPoint::NoneValue};

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	int32 CurrentStack{1};
protected:


private:
	friend FInventoryFastEntry;
	friend FInventoryFastList;
	friend UInventoryGridEntry;
	friend UInventoryGridComp;
};

#pragma region Structs
/** A single entry in an inventory */
USTRUCT(BlueprintType)
struct FInventoryFastEntry : public FFastArraySerializerItem
{
	GENERATED_BODY()
	FInventoryFastEntry() {}
	FString GetDebugString() const;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UInventoryGridItem> GridItem = nullptr;

private:
	/** Allows classes to directly access private properties for serialization and replication. */
	friend FInventoryFastList;
	friend UInventoryGridEntry;
	friend UInventoryGridComp;
};

/** List of inventory items. */
USTRUCT(BlueprintType)
struct FInventoryFastList : public FFastArraySerializer
{
	GENERATED_BODY()

	FInventoryFastList()
		: OwnerComp(nullptr) {}

	FInventoryFastList(UActorComponent* InOwnerComp)
		: OwnerComp(InOwnerComp) {}

	//~FFastArraySerializer contract
	void PostReplicatedAdd(const TArrayView<int32> AddedIndices, int32 FinalSize);
	void PostReplicatedChange(const TArrayView<int32> ChangedIndices, int32 FinalSize);
	void PreReplicatedRemove(const TArrayView<int32> RemovedIndices, int32 FinalSize);
	//~End of FFastArraySerializer contract
	
	bool NetDeltaSerialize(FNetDeltaSerializeInfo& DeltaParms)
	{
		return FFastArraySerializer::FastArrayDeltaSerialize<FInventoryFastEntry, FInventoryFastList>(Entries, DeltaParms, *this);
	}

protected:
	TArray<UInventoryGridItem*> GetAllItems() const;
	void AddEntry(UInventoryGridItem* NewItem);
	void RemoveEntry(UInventoryGridItem* Item);

	UPROPERTY()
	FInventoryChangedSignature InventoryChanged;
	
	/** Replicated list of items */
	UPROPERTY(VisibleAnywhere)
	TArray<FInventoryFastEntry> Entries;

	UPROPERTY(NotReplicated)
	TObjectPtr<UActorComponent> OwnerComp;

private:
	friend UInventoryGridComp;
};

template <>
struct TStructOpsTypeTraits<FInventoryFastList> : public TStructOpsTypeTraitsBase2<FInventoryFastList>
{
	enum { WithNetDeltaSerializer = true };
};
#pragma endregion Structs /////////////////////////////////////////////////////////////////


// UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent)) old specifier for ref.
/** todo doc */
UCLASS(BlueprintType)
class AFEB25_API UInventoryGridComp : public UGameFrameworkComponent
{
	GENERATED_BODY()
	public:
	UInventoryGridComp(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	virtual void BeginPlay() override;
protected:

	
	/** The fast array of items for replication. */
	UPROPERTY(VisibleAnywhere, Replicated)
	FInventoryFastList InventoryFastList;

public:

	///////// Get /////////
	
	///////// Post /////////
	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category=Inventory)
	bool AddItemAtNextAvalible(UInventoryItemInstance* NewItem);
	
	///////// Put /////////

	///////// Del /////////

	///////// Util /////////
	
	///////// Deprecated /////////
	
	/** The size of the inventory in columns and rows */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FIntPoint GridSize{20, 20};

	//~UObject interface
public:
	virtual bool ReplicateSubobjects(class UActorChannel* Channel, class FOutBunch* Bunch, FReplicationFlags* RepFlags) override;
	virtual void ReadyForReplication() override;
	//~End of UObject interface
};

////////// Notes ////////////////////////////////////////////


/* some methods
===================

	// simular to CoorTOIndex()
	UItemInstance* GetItemAt(int32 X, int32 Y) const
	{
		return ItemsGrid[Y * GridWidth + X];
	}
	
	// Uses Optional
	TOptional<FIntPoint> FindSpaceForItem(UItemInstance* Item);

	meta = (DeterminesOutputType = "ComponentClass"))
	meta=(ReturnDisplayName = "Success")
	UFUNCTION(CallInEditor)
	
*/

