// Copyright Epic Games, Inc. All Rights Reserved.
// Copyright Just Wingin It Games

#pragma once

#include "CoreMinimal.h"
#include "Components/PawnComponent.h"
#include "Net/Serialization/FastArraySerializer.h"
#include "InventoryManagerComp.generated.h"

class UInventoryItemDefinition;
class UInventoryItemInstance;
class UInventoryManagerComp;
struct FInventoryList;

DECLARE_DYNAMIC_DELEGATE_FourParams(FInventoryChangedSignature, UActorComponent*, InventoryOwner, UInventoryItemInstance*, Instance, int32, NewCount, int32, Delta);

#pragma region Structs
/** A single entry in an inventory */
USTRUCT(BlueprintType)
struct FInventoryEntry : public FFastArraySerializerItem
{
	GENERATED_BODY()
	FInventoryEntry() {}
	// FString GetDebugString() const;

protected:
	UPROPERTY()
	TObjectPtr<UInventoryItemInstance> Instance = nullptr;

	UPROPERTY()
	int32 StackCount = 0;

	UPROPERTY(NotReplicated)
	int32 LastObservedCount = INDEX_NONE;

private:
	friend FInventoryList;
	friend UInventoryManagerComp;
};

/** Grid of inventory items for jigsaw inventory */
USTRUCT(BlueprintType)
struct FInventoryList : public FFastArraySerializer
{
	GENERATED_BODY()

	FInventoryList()
		: OwnerComp(nullptr) {}

	FInventoryList(UActorComponent* InOwnerComp)
		: OwnerComp(InOwnerComp) {}

	// TArray<UInventoryItemInstance*> GetAllItems() const;
	// UInventoryItemInstance* AddEntry(TSubclassOf<UInventoryItemDefinition> ItemClass, int32 StackCount);
	// void AddEntry(UInventoryItemInstance* Instance);
	// void RemoveEntry(UInventoryItemInstance* Instance);
	//
	// void PreReplicatedRemove(const TArrayView<int32> RemovedIndices, int32 FinalSize);
	// void PostReplicatedAdd(const TArrayView<int32> AddedIndices, int32 FinalSize);
	// void PostReplicatedChange(const TArrayView<int32> ChangedIndices, int32 FinalSize);

	bool NetDeltaSerialize(FNetDeltaSerializeInfo& DeltaParms)
	{
		return FFastArraySerializer::FastArrayDeltaSerialize<FInventoryEntry, FInventoryList>(Entries, DeltaParms, *this);
	}

	// FInventoryChangedSignature OnInventoryChanged;

protected:
	/** Replicated list of items */
	UPROPERTY()
	TArray<FInventoryEntry> Entries;

	UPROPERTY(NotReplicated)
	TObjectPtr<UActorComponent> OwnerComp;

private:
	friend UInventoryManagerComp;
};

template <>
struct TStructOpsTypeTraits<FInventoryList> : public TStructOpsTypeTraitsBase2<FInventoryList>
{
	enum { WithNetDeltaSerializer = true };
};
#pragma endregion Structs

// UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
/** todo doc */
UCLASS(BlueprintType, Const)
class AFEB25_API UInventoryManagerComp : public UPawnComponent
{
	GENERATED_BODY()
protected:
	/** The fast array of items */
	UPROPERTY(VisibleAnywhere, Replicated) // todo, can I access this from another BP?
	FInventoryList InventoryList;

public:
	UInventoryManagerComp(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());
	// virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;

	///////// Get /////////
	// UFUNCTION(BlueprintCallable, Category=Inventory, BlueprintPure=false)
	// TArray<UInventoryItemInstance*> GetAllItems() const;
	// ///////// Post /////////
	// /** nullptr if it wasn't added, probably bc there's no room. */
	// UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category=Inventory)
	// UInventoryItemInstance* AddItemDefinitionAtNextAvailable(TSubclassOf<UInventoryItemDefinition> ItemDef, int32 StackCount = 1);
	//
	// /** returns false if it wasn't added, probably bc there's no room. */
	// UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category=Inventory, meta=(ExpandBoolAsExecs="ReturnValue"))
	// bool AddItemInstanceAtNextAvailable(UInventoryItemInstance* ItemInstance);
	///////// Put /////////
	///////// Del /////////
	///////// Util /////////
	










	

	// UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category=Inventory)
	// bool CanAddItemDefinition(TSubclassOf<UInventoryItemDefinition> ItemDef, int32 StackCount = 1);
	//
	// UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category=Inventory)
	// UInventoryItemInstance* AddItemDefinition(TSubclassOf<UInventoryItemDefinition> ItemDef, int32 StackCount = 1);
	//
	// UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category=Inventory)
	// void AddItemInstance(UInventoryItemInstance* ItemInstance);
	//
	// UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category=Inventory)
	// void RemoveItemInstance(UInventoryItemInstance* ItemInstance);
	//
	// UFUNCTION(BlueprintCallable, Category=Inventory, BlueprintPure=false)
	// TArray<UInventoryItemInstance*> GetAllItems() const;
	//
	// UFUNCTION(BlueprintCallable, Category=Inventory, BlueprintPure)
	// UInventoryItemInstance* FindFirstItemStackByDefinition(TSubclassOf<UInventoryItemDefinition> ItemDef) const;
	//
	// int32 GetTotalItemCountByDefinition(TSubclassOf<UInventoryItemDefinition> ItemDef) const;
	// bool ConsumeItemsByDefinition(TSubclassOf<UInventoryItemDefinition> ItemDef, int32 NumToConsume);




	// todo: InvArray= ItemsGrid[], InventoryItems, InventorySlots
	// what are items UClass: UStruct: UObject
	// my		DataAsset, TArray<UObject>
	// Lira		UObject ItemDef, UObject ItemFragment, Uobject ItemInstance, TArray<FFastArraySerializer: FFAS>
	// Surv		Struct
	// TD-RPG	Actor
	// InvX		UObject TArray<FSlot{Index, ItemRef}>


	/** The size of the inventory in columns and rows */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly) // todo: add ui min and max FIntPoint?
	FIntPoint GridSize{20, 20};


public:
	//~UObject interface
	virtual bool ReplicateSubobjects(class UActorChannel* Channel, class FOutBunch* Bunch, FReplicationFlags* RepFlags) override;
	virtual void ReadyForReplication() override;
	//~End of UObject interface
};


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
		UFUNCTION(BlueprintCallable, Category=Inventory, BlueprintPure)
	UInventoryItemInstance* GetItemAtCoordinate(FIntPoint Coordinate) const;
	UInventoryItemInstance* FindFirstItemStackByDefinition(TSubclassOf<UInventoryItemDefinition> ItemDef) const;
	UInventoryItemInstance* FindFirstItemStackByName(FText DisplayName) const;
	UInventoryItemInstance* FindFirstItemStackByTag(FName Tag) const;
		UFUNCTION(BlueprintCallable, Category=Inventory, BlueprintPure=false)
	TArray<UInventoryItemInstance*> GetAllItemsByDefinition(TSubclassOf<UInventoryItemDefinition> ItemDef) const;
	TArray<UInventoryItemInstance*> GetAllItemsByName(FText DisplayName) const;
	TArray<UInventoryItemInstance*> GetAllItemsByTag(FName Tag) const;
	int32 GetItemCountByDefinition(TSubclassOf<UInventoryItemDefinition> ItemDef) const;
	
Post  --I need a Send,TryAdd and an Add,PlaceAt. Pick up single stack  keyword=add

	UInventoryItemInstance* AddItemDefinitionAtCoordinate(FIntPoint Coordinate, TSubclassOf<UInventoryItemDefinition> ItemDef, int32 StackCount = 1);
	bool AddItemInstanceAtCoordinate(FIntPoint Coordinate, UInventoryItemInstance* ItemInstance);
	// with pickup
	
Del  keyword=delete
		UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category=Inventory)
	bool RemoveItemInstance(UInventoryItemInstance* ItemInstance);
	
Put
		UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category=Inventory)
	bool ConsumeItemsByDefinition(TSubclassOf<UInventoryItemDefinition> ItemDef, int32 NumToConsume); // may need FragmentClass, Lyra uses the item up in entirety, I may need Durability or charges
	

Util
		UFUNCTION(BlueprintCallable, BlueprintAuthorityOnly, Category=Inventory)
	bool CanAddItemDefinition(TSubclassOf<UInventoryItemDefinition> ItemDef, int32 StackCount = 1); TODO: Add support for stack limit / uniqueness checks / etc...
	Sort
	static FIntPoint IndexToCoordinates(Index)
	static int32 CoordinatesToIndex(FintPoint Coordinates)
===================	
== Lira
	TArray<UInventoryItemInstance*> GetAllItems() const;
	UInventoryItemInstance* AddEntry(TSubclassOf<UInventoryItemDefinition> ItemClass, int32 StackCount);
	void AddEntry(UInventoryItemInstance* Instance);
	void RemoveEntry(UInventoryItemInstance* Instance);
	&



	





	int32 GetTotalItemCountByDefinition(TSubclassOf<UInventoryItemDefinition> ItemDef) const;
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
