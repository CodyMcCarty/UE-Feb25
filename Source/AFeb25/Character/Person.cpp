// Copyright Just Wingin It Games


#include "Person.h"

#include "AFeb25/Inventory/InventoryManagerComp.h"
#include "Components/WidgetComponent.h"
#include "Interaction/Sand_ActorComp.h"

APerson::APerson()
{
	SandActorCompClass = USand_ActorComp::StaticClass();
	InventoryCompClass = UInventoryManagerComp::StaticClass();
	Nameplate = CreateDefaultSubobject<UWidgetComponent>("Nameplate");

	// todo: many settings with Movement and settings
}

void APerson::PostInitializeComponents()
{
	Super::PostInitializeComponents();
	
	SandActorComp = NewObject<USand_ActorComp>(this, SandActorCompClass);
	SandActorComp->RegisterComponent();
	InventoryComp = NewObject<UInventoryManagerComp>(this, InventoryCompClass);
	InventoryComp->RegisterComponent();
}


