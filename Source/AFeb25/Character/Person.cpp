// Copyright Just Wingin It Games


#include "Person.h"

#include "AFeb25/Inventory/InventoryGridComp.h"
#include "AFeb25/Selection/SelectionComp.h"
#include "Net/UnrealNetwork.h"


APerson::APerson()
{
	InventoryComp = CreateDefaultSubobject<UInventoryGridComp>("InventoryComp");
	SelectionComp = CreateDefaultSubobject<USelectionComp>("SelectionComp");
}

void APerson::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(APerson, CachedTeamId);
}

void APerson::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	if (IGenericTeamAgentInterface* TeamCtrl = Cast<IGenericTeamAgentInterface>(NewController))
	{
		CachedTeamId = TeamCtrl->GetGenericTeamId();
	}
}
