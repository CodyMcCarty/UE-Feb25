// Copyright Epic Games, Inc. All Rights Reserved.
// Copyright Just Wingin It Games


#include "InventoryGridComp.h"

#include "InventoryItemDefinition.h"
#include "InventoryItemInstance.h"
#include "Engine/ActorChannel.h"
#include "Net/UnrealNetwork.h"

namespace InventoryHelpers
{
	static UInventoryGridItem* CreateInventoryGridItem(AActor* Outer, UInventoryItemInstance* InInstance, FIntPoint InTopLeftPos)
	{
		UInventoryGridItem* NewItem = NewObject<UInventoryGridItem>(Outer);
		if (NewItem)
		{
			NewItem->Instance = InInstance;
			NewItem->TopLeftPos = InTopLeftPos;
			// todo: do I need Fragment->OnInstanceCreated(NewEntry.Instance);?
		}
		return NewItem;
	}
}

#pragma region Structs
UInventoryGridItem::UInventoryGridItem(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

int32 UInventoryGridItem::GetMaxStack() const
{
	if (ensure(Instance))
	{
		TSubclassOf<UInventoryItemDefinition> ItemDefClass = Instance->GetItemDef();
		if (ensure(ItemDefClass))
		{
			const UInventoryItemDefinition* ItemDef = GetDefault<UInventoryItemDefinition>(ItemDefClass);
			if (ensure(ItemDef))
			{
				return ItemDef->MaxStack;
			}
		}
	}
	return INDEX_NONE;
}

FString FInventoryFastEntry::GetDebugString() const
{
	TSubclassOf<UInventoryItemDefinition> ItemDef{nullptr};
	UInventoryItemInstance* Instance{nullptr};
	if (GridItem)
	{
		Instance = GridItem->Instance;
		if (Instance)
		{
			ItemDef = Instance->GetItemDef();
		}
	}
	return FString::Printf(TEXT("1x %s (%s)"), *GetNameSafe(Instance), *GetNameSafe(ItemDef));
}

void FInventoryFastList::PostReplicatedAdd(const TArrayView<int32> AddedIndices, int32 FinalSize)
{
	for (int32 Index : AddedIndices)
	{
		FInventoryFastEntry& Stack = Entries[Index];
		InventoryChanged.Broadcast(Stack.GridItem);
	}
}

void FInventoryFastList::PostReplicatedChange(const TArrayView<int32> ChangedIndices, int32 FinalSize)
{
	for (int32 Index : ChangedIndices)
	{
		FInventoryFastEntry& Stack = Entries[Index];
		InventoryChanged.Broadcast(Stack.GridItem);
	}
}

void FInventoryFastList::PreReplicatedRemove(const TArrayView<int32> RemovedIndices, int32 FinalSize)
{
	for (int32 Index : RemovedIndices)
	{
		FInventoryFastEntry& Stack = Entries[Index];
		InventoryChanged.Broadcast(Stack.GridItem);
	}
}

TArray<UInventoryGridItem*> FInventoryFastList::GetAllItems() const
{
	TArray<UInventoryGridItem*> Results;
	Results.Reserve(Entries.Num());
	for (const FInventoryFastEntry& Entry : Entries)
	{
		if (Entry.GridItem && Entry.GridItem->Instance)
		{
			Results.Add(Entry.GridItem);
		}
	}
	return Results;
}

void FInventoryFastList::AddEntry(UInventoryGridItem* NewItem)
{
	check(NewItem);
	UInventoryItemInstance* Instance = NewItem->Instance;
	check(Instance);
	TSubclassOf<UInventoryItemDefinition> ItemDefClass = Instance->GetItemDef();
	check(ItemDefClass);
	check(OwnerComp);
	AActor* OwningActor = OwnerComp->GetOwner();
	check(OwningActor && OwningActor->HasAuthority());

	FInventoryFastEntry& NewEntry = Entries.AddDefaulted_GetRef();
	NewEntry.GridItem = NewItem;
	// todo: do I need, Fragment->OnInstanceCreated(NewEntry.Instance);?
}

void FInventoryFastList::RemoveEntry(UInventoryGridItem* Item)
{
	check(OwnerComp);
	AActor* OwningActor = OwnerComp->GetOwner();
	check(OwningActor && OwningActor->HasAuthority());

	for (auto EntryIt = Entries.CreateIterator(); EntryIt; ++EntryIt)
	{
		FInventoryFastEntry Entry = *EntryIt;
		if (Entry.GridItem == Item)
		{
			EntryIt.RemoveCurrent();
			MarkArrayDirty();
		}
	}
}
#pragma endregion Structs

UInventoryGridComp::UInventoryGridComp(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	SetIsReplicatedByDefault(true);
}

void UInventoryGridComp::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ThisClass, InventoryFastList);
}

void UInventoryGridComp::BeginPlay()
{
	Super::BeginPlay();
}

bool UInventoryGridComp::AddItemAtNextAvalible(UInventoryItemInstance* NewItem)
{
	return false;
	if (!NewItem) { return false; }
	TSubclassOf<UInventoryItemDefinition> ItemDefClass = NewItem->GetItemDef();
	if (!ItemDefClass) { return false; }
	const UInventoryItemDefinition* ItemDefCDO = GetDefault<UInventoryItemDefinition>(ItemDefClass);
	if (!ItemDefCDO) { return false; }
	// find next available pos base on item size and free space.
	// next pos can be to stack, I want to stack first if posible.

	// can we stack
	FIntPoint ItemSize = ItemDefCDO->ItemSize;
	int32 MaxStack = ItemDefCDO->MaxStack;
	if (MaxStack > 1)
	{
		TArray<UInventoryItemInstance*> ItemStacks;
		for (const FInventoryFastEntry& Entry : InventoryFastList.Entries)
		{
			// Entry.get
		}
	}
}

/*
bool UInventoryGridComp::AddItemAtPosition(UInventoryItemInstance* NewItem, FIntPoint TopLeftPosition)
{
	if (!NewItem) { return false; }
	TSubclassOf<UInventoryItemDefinition> ItemDefClass = NewItem->GetItemDef();
	if (!ItemDefClass) { return false; }
	const UInventoryItemDefinition* ItemDefCDO = GetDefault<UInventoryItemDefinition>(ItemDefClass);
	if (!ItemDefCDO) { return false; }

	if (ItemDefCDO->MaxStack > 1 &&  CellToEntryMap.Contains(TopLeftPosition))
	{
		UInventoryGridEntry* ExistingGridEntry = CellToEntryMap[TopLeftPosition];
		bool bCanStack = ExistingGridEntry && ExistingGridEntry->GetItemInstance() && ExistingGridEntry->GetItemInstance()->GetItemDef() == ItemDefClass && ExistingGridEntry->StackCount < ItemDefCDO->MaxStack;
		if (bCanStack)
		{
			FInventoryFastEntry* NewFastEntry = InventoryFastList.AddEntry(NewItem, TopLeftPosition);
			if (!NewFastEntry) { return false; }
			UInventoryItemInstance* Instance = NewFastEntry->Instance;
			if (IsUsingRegisteredSubObjectList() && IsReadyForReplication() && Instance)
			{
				AddReplicatedSubObject(Instance);
			}

			ExistingGridEntry->StackCount++;
			return true;
		}
	}
	
	//~see if it fits
	TArray<FIntPoint> OccupiedCells = ComputeOccupiedCells(ItemDefCDO->ItemSize, TopLeftPosition);
	for (const FIntPoint& Cell : OccupiedCells)
	{
		if (Cell.X < 0 || Cell.Y < 0 || Cell.X >= GridSize.X || Cell.Y >= GridSize.Y) { return false; }
		if (CellToEntryMap.Contains(Cell)) { return false; } 
	}
	
	//~add it to the fast array
	FInventoryFastEntry* NewEntry = InventoryFastList.AddEntry(NewItem, TopLeftPosition);
	if (!NewEntry) { return false; }
	UInventoryItemInstance* Instance = NewEntry->Instance;
	if (IsUsingRegisteredSubObjectList() && IsReadyForReplication() && Instance)
	{
		AddReplicatedSubObject(Instance);
	}
	
	//~add it to the map
	AddMappingForItem(NewEntry, TopLeftPosition, OccupiedCells);
	return true;
}
*/


#pragma region ParentInterface
bool UInventoryGridComp::ReplicateSubobjects(class UActorChannel* Channel, class FOutBunch* Bunch, FReplicationFlags* RepFlags)
{
	bool WroteSomething = Super::ReplicateSubobjects(Channel, Bunch, RepFlags);

	for (FInventoryFastEntry& Entry : InventoryFastList.Entries)
	{
		// UInventoryItemInstance* Instance = Entry.Instance;
		//
		// if (Instance && IsValid(Instance))
		// {
		// 	WroteSomething |= Channel->ReplicateSubobject(Instance, *Bunch, *RepFlags);
		// }
	}

	return WroteSomething;
}

void UInventoryGridComp::ReadyForReplication()
{
	Super::ReadyForReplication();

	// Register existing UInventoryItemInstance
	if (IsUsingRegisteredSubObjectList())
	{
		for (const FInventoryFastEntry& Entry : InventoryFastList.Entries)
		{
			// UInventoryItemInstance* Instance = Entry.Instance;
			//
			// if (IsValid(Instance))
			// {
			// 	AddReplicatedSubObject(Instance);
			// }
		}
	}
}
#pragma endregion ParentInterface
