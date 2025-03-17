// Copyright Epic Games, Inc. All Rights Reserved.
// Copyright Just Wingin It Games


#include "InventoryGridComp.h"

#include "InventoryItemDefinition.h"
#include "InventoryItemInstance.h"
#include "Engine/ActorChannel.h"
#include "Net/UnrealNetwork.h"

#pragma region Structs
FString FInventoryFastEntry::GetDebugString() const
{
	TSubclassOf<UInventoryItemDefinition> ItemDef;
	if (Instance)
	{
		ItemDef = Instance->GetItemDef();
	}

	return FString::Printf(TEXT("%s (%s)"), *GetNameSafe(Instance), *GetNameSafe(ItemDef));
	// return FString::Printf(TEXT("%dx %s (%s)"), StackCount, *GetNameSafe(Instance), *GetNameSafe(ItemDef));
}

TArray<UInventoryItemInstance*> FInventoryFastList::GetAllItems() const
{
	TArray<UInventoryItemInstance*> Results;
	Results.Reserve(Entries.Num());
	for (const FInventoryFastEntry& Entry : Entries)
	{
		if (Entry.Instance != nullptr) //@TODO: Would prefer to not deal with this here and hide it further?
		{
			Results.Add(Entry.Instance);
		}
	}
	return Results;
}

UInventoryItemInstance* FInventoryFastList::AddEntry(TSubclassOf<UInventoryItemDefinition> ItemDefClass, const FIntPoint& TopLeftPos)
{
	UInventoryItemInstance* Result = nullptr;

	check(ItemDefClass != nullptr); // can a TSubclassOf be a nullptr?
	check(OwnerComp);
	AActor* OwningActor = OwnerComp->GetOwner();
	check(OwningActor->HasAuthority());
	
	FInventoryFastEntry& NewEntry = Entries.AddDefaulted_GetRef();
	NewEntry.Instance = NewObject<UInventoryItemInstance>(OwnerComp->GetOwner());  //@TODO: Using the actor instead of component as the outer due to UE-127172
	NewEntry.Instance->SetItemDef(ItemDefClass);
	for (UInventoryItemFragment* Fragment : GetDefault<UInventoryItemDefinition>(ItemDefClass)->Fragments)
	{
		if (Fragment != nullptr)
		{
			Fragment->OnInstanceCreated(NewEntry.Instance);
		}
	}
	// NewEntry.StackCount = StackCount; Not using StackCount yet.
	Result = NewEntry.Instance;

	MarkItemDirty(NewEntry);

	return Result;
}

FInventoryFastEntry* FInventoryFastList::AddEntry(UInventoryItemInstance* Instance, const FIntPoint& TopLeftPos)
{
	check(Instance);
	check(Instance->GetItemDef());
	check(OwnerComp);
	AActor* OwningActor = OwnerComp->GetOwner();
	check(OwningActor->HasAuthority());

	FInventoryFastEntry& NewEntry = Entries.AddDefaulted_GetRef();
	NewEntry.Instance = Instance;

	MarkItemDirty(NewEntry);
	return &NewEntry;

	// Note: consider returning nullptr if we stack.
}

void FInventoryFastList::RemoveEntry(UInventoryItemInstance* Instance)
{
	for (auto EntryIt = Entries.CreateIterator(); EntryIt; ++EntryIt)
	{
		FInventoryFastEntry& Entry = *EntryIt;
		if (Entry.Instance == Instance)
		{
			EntryIt.RemoveCurrent();
			MarkArrayDirty();
		}
	}
}

void FInventoryFastList::BroadcastChangeMessage(FInventoryFastEntry& Entry, int32 NewStackCount)
{
	OnInventoryChanged.Broadcast(Entry.Instance, NewStackCount);
	// add the MessageSystem stuff here if need be.
}

void FInventoryFastList::PreReplicatedRemove(const TArrayView<int32> RemovedIndices, int32 FinalSize)
{
	for (int32 Index : RemovedIndices)
	{
		FInventoryFastEntry& Stack = Entries[Index];
		BroadcastChangeMessage(Stack, 0); //~Note: need None values for removal
	}
}

void FInventoryFastList::PostReplicatedAdd(const TArrayView<int32> AddedIndices, int32 FinalSize)
{
	for (int32 Index : AddedIndices)
	{
		FInventoryFastEntry& Stack = Entries[Index];
		BroadcastChangeMessage(Stack, 0); //Stack.StackCount);
	}
}

void FInventoryFastList::PostReplicatedChange(const TArrayView<int32> ChangedIndices, int32 FinalSize)
{
	for (int32 Index : ChangedIndices)
	{
		FInventoryFastEntry& Stack = Entries[Index];
		BroadcastChangeMessage(Stack, 0); //Stack.StackCount);
	}
}

UInventoryGridEntry::UInventoryGridEntry(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer) {}

void UInventoryGridEntry::SetGridEntry(FInventoryFastEntry* InEntry, const FIntPoint& InOwnerPos, const int32 InStackCount /*=1*/)
{
	ensure(InEntry);
	const UInventoryItemInstance* Instance = InEntry->Instance;
	ensure(Instance);
	const TSubclassOf<UInventoryItemDefinition> ItemDefClass = Instance->GetItemDef();
	ensure(ItemDefClass);
	ensure(InOwnerPos.X >=0 && InOwnerPos.Y >= 0);
	ensure(StackCount > 0);

	InventoryFastEntry = InEntry;
	OwnerPosition = InOwnerPos;
	StackCount = InStackCount;
}

UInventoryItemInstance* UInventoryGridEntry::GetItemInstance() const
{
	ensure(InventoryFastEntry);
	UInventoryItemInstance* Instance = InventoryFastEntry->Instance;
	ensure(Instance);
	return Instance;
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

void UInventoryGridComp::AddMappingForItem(FInventoryFastEntry* FastEntry, const FIntPoint& OwnerCell, const TArray<FIntPoint>& OccupiedCells) // is it better to pass the OccupiedCells or to recalculate them? Should I pass Entry by pointer?
{
	ensure(FastEntry);

	UInventoryGridEntry* GridEntry = NewObject<UInventoryGridEntry>(this->GetOwner());
	GridEntry->SetGridEntry(FastEntry, OwnerCell);

	for (const FIntPoint& Cell : OccupiedCells)
	{
		ensure(CellToEntryMap.Contains(Cell) == false);
		CellToEntryMap.Emplace(Cell, GridEntry); // can/should I use TMap.Emplace instead of Add? the key and value are passed directly to their respective type constructors. Unlike TArray, it's only possible to emplace elements into a map with single-argument constructors.
	}
}

TArray<FIntPoint> UInventoryGridComp::ComputeOccupiedCells(const FIntPoint& ItemSize, const FIntPoint& TopLeftPos) const // Should I be passing the params by const reference?
{
	TArray<FIntPoint> Cells;
	Cells.Reserve(ItemSize.X * ItemSize.Y);
	
	for (int32 Y = TopLeftPos.Y; Y < TopLeftPos.Y + ItemSize.Y; ++Y) // am I off by one? Should I use <=?
	{
		for (int32 X = TopLeftPos.X; X < TopLeftPos.X + ItemSize.X; ++X)
		{
			Cells.Emplace(FIntPoint(X, Y)); // should I use TArray.Emplace? Emplace will use the arguments you give it to construct a new instance of the element type.
		}
	}
	return Cells;
}

#pragma region Deprecated
void UInventoryGridComp::DepRemoveItemInstance(UInventoryItemInstance* ItemInstance)
{
	InventoryFastList.RemoveEntry(ItemInstance);

	if (ItemInstance && IsUsingRegisteredSubObjectList())
	{
		RemoveReplicatedSubObject(ItemInstance);
	}
}
#pragma endregion Deprecated

#pragma region ParentInterface
bool UInventoryGridComp::ReplicateSubobjects(class UActorChannel* Channel, class FOutBunch* Bunch, FReplicationFlags* RepFlags)
{
	bool WroteSomething = Super::ReplicateSubobjects(Channel, Bunch, RepFlags);

	for (FInventoryFastEntry& Entry : InventoryFastList.Entries)
	{
		UInventoryItemInstance* Instance = Entry.Instance;

		if (Instance && IsValid(Instance))
		{
			WroteSomething |= Channel->ReplicateSubobject(Instance, *Bunch, *RepFlags);
		}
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
			UInventoryItemInstance* Instance = Entry.Instance;

			if (IsValid(Instance))
			{
				AddReplicatedSubObject(Instance);
			}
		}
	}
}
#pragma endregion ParentInterface
