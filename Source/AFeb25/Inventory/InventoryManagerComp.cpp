// Copyright Epic Games, Inc. All Rights Reserved.
// Copyright Just Wingin It Games


#include "InventoryManagerComp.h"

#include "InventoryItemInstance.h"
#include "Engine/ActorChannel.h"
#include "Net/UnrealNetwork.h"


// FString FInventoryEntry::GetDebugString() const
// {
// 	TSubclassOf<UInventoryItemDefinition> ItemDef;
// 	if (Instance)
// 	{
// 		ItemDef = Instance.GetItemDef();
// 	}
// }
//
// TArray<UInventoryItemInstance*> FInventoryList::GetAllItems() const
// {
// }
//
// UInventoryItemInstance* FInventoryList::AddEntry(TSubclassOf<UInventoryItemDefinition> ItemClass, int32 StackCount)
// {
// }
//
// void FInventoryList::AddEntry(UInventoryItemInstance* Instance)
// {
// }
//
// void FInventoryList::RemoveEntry(UInventoryItemInstance* Instance)
// {
// }
//
// void FInventoryList::PreReplicatedRemove(const TArrayView<int32> RemovedIndices, int32 FinalSize)
// {
// }
//
// void FInventoryList::PostReplicatedAdd(const TArrayView<int32> AddedIndices, int32 FinalSize)
// {
// }
//
// void FInventoryList::PostReplicatedChange(const TArrayView<int32> ChangedIndices, int32 FinalSize)
// {
// }

UInventoryManagerComp::UInventoryManagerComp(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer) // todo: finish Constructor
{
	
}

void UInventoryManagerComp::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ThisClass, InventoryList);
}

bool UInventoryManagerComp::ReplicateSubobjects(class UActorChannel* Channel, class FOutBunch* Bunch, FReplicationFlags* RepFlags)
{
	bool WroteSomething = Super::ReplicateSubobjects(Channel, Bunch, RepFlags);

	for (FInventoryEntry& Entry : InventoryList.Entries)
	{
		UInventoryItemInstance* Instance = Entry.Instance;

		if (Instance && IsValid(Instance))
		{
			WroteSomething |= Channel->ReplicateSubobject(Instance, *Bunch, *RepFlags);
		}
	}

	return WroteSomething;
}

void UInventoryManagerComp::ReadyForReplication()
{
	Super::ReadyForReplication();

	// Register existing UInventoryItemInstance
	if (IsUsingRegisteredSubObjectList())
	{
		for (const FInventoryEntry& Entry : InventoryList.Entries)
		{
			UInventoryItemInstance* Instance = Entry.Instance;

			if (IsValid(Instance))
			{
				AddReplicatedSubObject(Instance);
			}
		}
	}
}




