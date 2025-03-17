// Copyright Just Wingin It Games


#include "Person.h"

#include "AFeb25/Inventory/InventoryGridComp.h"
#include "AFeb25/Selection/SelectionComp.h"


APerson::APerson()
{
	InventoryComp = CreateDefaultSubobject<UInventoryGridComp>("FactionComp");
	SelectionComp = CreateDefaultSubobject<USelectionComp>("SelectionComp");
}
