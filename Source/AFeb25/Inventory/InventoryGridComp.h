// Copyright Epic Games, Inc. All Rights Reserved.
// Copyright Just Wingin It Games

#pragma once

#include "CoreMinimal.h"
#include "Components/PawnComponent.h"
#include "Net/Serialization/FastArraySerializer.h"
#include "InventoryGridComp.generated.h"

class UInventoryItemDefinition;
class UInventoryItemInstance;
class UInventoryGridEntry;
class UInventoryGridComp;
struct FInventoryFastList;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FInventoryChangedSignature, UActorComponent*, InventoryOwner, UInventoryItemInstance*, Instance, int32, NewStackCount);

#pragma region Structs
/** A single entry in an inventory */
USTRUCT(BlueprintType)
struct FInventoryFastEntry : public FFastArraySerializerItem
{
	GENERATED_BODY()
	FInventoryFastEntry() {}
	FString GetDebugString() const;

protected:
	/** Not currently using stack count for anything. It may be used to optimize replication latter, unless it's needed for the InventoryGrid. */
	// UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	// int32 StackCount{1};
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UInventoryItemInstance> Instance = nullptr;

private:
	/** Allows classes to directly access private properties for serialization and replication. */
	friend FInventoryFastList;
	friend UInventoryGridEntry;
	friend UInventoryGridComp;
};

/** List of inventory items. Not in jigsaw format */
USTRUCT(BlueprintType)
struct FInventoryFastList : public FFastArraySerializer
{
	GENERATED_BODY()

	FInventoryFastList()
		: OwnerComp(nullptr) {}

	FInventoryFastList(UActorComponent* InOwnerComp)
		: OwnerComp(InOwnerComp) {}
	// todo: is it ok to return pointers to structs? it seems uncommon.
	
protected:
	// todo: should these function may have their parameters/return values changed to FInventoryEntry
	TArray<UInventoryItemInstance*> GetAllItems() const;
	UInventoryItemInstance* AddEntry(TSubclassOf<UInventoryItemDefinition> ItemDefClass, const FIntPoint& TopLeftPos);
	FInventoryFastEntry* AddEntry(UInventoryItemInstance* Instance, const FIntPoint& TopLeftPos);
	void SetEntryPos(UInventoryItemInstance* Instance, const FIntPoint& TopLeftPos);
	void ChangeStack(UInventoryItemInstance* Instance, int32 Delta);
	void RemoveEntry(UInventoryItemInstance* Instance);
	void BroadcastChangeMessage(FInventoryFastEntry& Entry, int32 NewCount);

	//~FFastArraySerializer contract
public:
	void PreReplicatedRemove(const TArrayView<int32> RemovedIndices, int32 FinalSize);
	void PostReplicatedAdd(const TArrayView<int32> AddedIndices, int32 FinalSize);
	void PostReplicatedChange(const TArrayView<int32> ChangedIndices, int32 FinalSize);
	//~End of FFastArraySerializer contract

	bool NetDeltaSerialize(FNetDeltaSerializeInfo& DeltaParms)
	{
		return FFastArraySerializer::FastArrayDeltaSerialize<FInventoryFastEntry, FInventoryFastList>(Entries, DeltaParms, *this);
	}


	UPROPERTY(BlueprintAssignable)
	FInventoryChangedSignature OnInventoryChanged;

protected:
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

/** doc */
UCLASS(BlueprintType) // todo: do I need any other specifiers?
class AFEB25_API UInventoryGridEntry : public UObject
{
	GENERATED_BODY()
	public:

	UInventoryGridEntry(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());
	void SetGridEntry(FInventoryFastEntry* InEntry, const FIntPoint& InOwnerPos, const int32 InStackCount = 1);

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	UInventoryItemInstance* GetItemInstance() const;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	FIntPoint OwnerPosition{FIntPoint::NoneValue};

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	int32 StackCount{1};

protected:	
	FInventoryFastEntry* InventoryFastEntry{nullptr}; // Replicated?
private:
	friend UInventoryGridComp;
};
#pragma endregion Structs /////////////////////////////////////////////////////////////////


// UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent)) old specifier for ref.
/** todo doc */
UCLASS(BlueprintType)
class AFEB25_API UInventoryGridComp : public UPawnComponent
{
	GENERATED_BODY()
	public:
	UInventoryGridComp(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());
protected:
	/** The fast array of items for replication. */
	UPROPERTY(VisibleAnywhere, Replicated)
	FInventoryFastList InventoryFastList;

	/**  */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TMap<FIntPoint, UInventoryGridEntry*> CellToEntryMap; // todo: TSharedPointer?
	/*
	 Struct value: Increase memory x4.  One source of truth.
	 class InventoryGridEntry:
	 hide map with accessors: not as easy to see debug info.
	 wrap struct in UObject: simular to class
	 */

public:

	///////// Get /////////
	
	///////// Post /////////
	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category=Inventory)
	bool AddItemAtPosition(UInventoryItemInstance* NewItem, FIntPoint TopLeftPosition);
	
	///////// Put /////////

	///////// Del /////////

	///////// Util /////////
	
	///////// Deprecated /////////
	
	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category=Inventory)
	void DepRemoveItemInstance(UInventoryItemInstance* ItemInstance);


	
	// todo: This can changed when opening a shop keeper inventory, maybe? or I could make vendor inventory some large number. Maybe make a InventoryManager of this comp?
	// add ui min and max FIntPoint? is there a UProperty for this will never change at runtime?, only when it constructed? Does it need to be replicated?
	/** The size of the inventory in columns and rows */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FIntPoint GridSize{20, 20};
protected:
	void AddMappingForItem(FInventoryFastEntry* FastEntry, const FIntPoint& OwnerCell, const TArray<FIntPoint>& OccupiedCells);
	TArray<FIntPoint> ComputeOccupiedCells(const FIntPoint& ItemSize, const FIntPoint& TopLeftPos) const;

	//~UObject interface
public:
	virtual bool ReplicateSubobjects(class UActorChannel* Channel, class FOutBunch* Bunch, FReplicationFlags* RepFlags) override;
	virtual void ReadyForReplication() override;
	//~End of UObject interface
};

////////// Notes ////////////////////////////////////////////


/* some methods
===================
	Is Lira using BlueprintAuthorityOnly instead of ServerRPC?
	 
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

// virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
// make slate or UMG window that moves around. Instead of DragTick() start a timer on DragStart(). can use words like client like how windows does it.


/* APIs

== What I'll Use
Get keyword=Get Find
	TArray<UInventoryItemInstance*> GetAllItems() const;
	UInventoryItemInstance* GetItemAtCoordinate(FIntPoint Coordinate) const;
	UInventoryItemInstance* FindFirstItemStackByDefinition(TSubclassOf<UInventoryItemDefinition> ItemDef) const;
	UInventoryItemInstance* FindFirstItemStackByName(FText DisplayName) const;
	UInventoryItemInstance* FindFirstItemStackByTag(FName Tag) const;
	TArray<UInventoryItemInstance*> GetAllItemsByDefinition(TSubclassOf<UInventoryItemDefinition> ItemDef) const;
	TArray<UInventoryItemInstance*> GetAllItemsByName(FText DisplayName) const;
	TArray<UInventoryItemInstance*> GetAllItemsByTag(FName Tag) const;
	int32 GetItemCountByDefinition(TSubclassOf<UInventoryItemDefinition> ItemDef) const;
	
Post  --I need a Send,TryAdd and an Add,PlaceAt. Pick up single stack  keyword=add

UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category=Inventory)
	bool AddItemAtNextAvailablePos(UInventoryItemInstance* InItem);
	bool AddItemInstanceAtNextAvailable(UInventoryItemInstance* ItemInstance);
	UInventoryItemInstance* AddItemDefinitionAtCoordinate(FIntPoint Coordinate, TSubclassOf<UInventoryItemDefinition> ItemDef, int32 StackCount = 1);
	bool AddItemInstanceAtCoordinate(FIntPoint Coordinate, UInventoryItemInstance* ItemInstance);
	// with pickup
	
Del  keyword=delete
	bool RemoveItemInstance(UInventoryItemInstance* ItemInstance);
	
Put
	bool ConsumeItemsByDefinition(TSubclassOf<UInventoryItemDefinition> ItemDef, int32 NumToConsume); // may need FragmentClass, Lyra uses the item up in entirety, I may need Durability or charges
UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category=Inventory)
	void ModifyItem(FOnItemReadyForModifySignature ItemReadyForModify, UInventoryItemInstance* ItemInstance);
	

Util
	bool CanAddItemDefinition(TSubclassOf<UInventoryItemDefinition> ItemDef, int32 StackCount = 1); TODO: Add support for stack limit / uniqueness checks / etc...
	Sort
	static FIntPoint IndexToCoordinates(Index)
	static int32 CoordinatesToIndex(FintPoint Coordinates)
===================	
== Lira
UFUNCTION(BlueprintCallable, Category=Inventory, BlueprintPure=false)
	TArray<ULyraInventoryItemInstance*> GetAllItems() const;

UFUNCTION(BlueprintCallable, Category=Inventory, BlueprintPure)
	ULyraInventoryItemInstance* FindFirstItemStackByDefinition(TSubclassOf<ULyraInventoryItemDefinition> ItemDef) const;

UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category=Inventory)
	ULyraInventoryItemInstance* AddItemDefinition(TSubclassOf<ULyraInventoryItemDefinition> ItemDef, int32 StackCount = 1);

UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category=Inventory)
	void AddItemInstance(ULyraInventoryItemInstance* ItemInstance);

UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category=Inventory)
	void RemoveItemInstance(ULyraInventoryItemInstance* ItemInstance);


bool ConsumeItemsByDefinition(TSubclassOf<ULyraInventoryItemDefinition> ItemDef, int32 NumToConsume);

	UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category=Inventory)
	bool CanAddItemDefinition(TSubclassOf<ULyraInventoryItemDefinition> ItemDef, int32 StackCount = 1);

	int32 GetTotalItemCountByDefinition(TSubclassOf<ULyraInventoryItemDefinition> ItemDef) const;
== GPT
	UItemInstance* GetItemAt(int32 X, int32 Y) const
	bool CanPlaceItem(UItemInstance* Item, int32 StartX, int32 StartY) const;
	bool PlaceItem(UItemInstance* Item, int32 StartX, int32 StartY);
	bool RemoveItem(UItemInstance* Item);

== TD-RPG
	bool TryAddItem(ItemData, bShouldStack, bShouldUpdateInventory)
	void AddItem(ItemData, Index, bShouldUpdateInventory)
	DoesItemFit(ItemDimensions, InventoryIndex)
	
*/
