// Copyright Just Wingin It Games


#include "Person.h"

#include "AFeb25/GAS/SandAbilitySystemComp.h"
#include "AFeb25/GAS/SandHealthAttributeSet.h"
#include "AFeb25/Selection/SelectionComp.h"
#include "Net/UnrealNetwork.h"


APerson::APerson()
{
	SelectionComp = CreateDefaultSubobject<USelectionComp>("SelectionComp");
	
	SandAbilitySystemComp = CreateDefaultSubobject<USandAbilitySystemComp>("SandAbilitySystemComp");
	SandAbilitySystemComp->SetReplicationMode(EGameplayEffectReplicationMode::Minimal);
	HealthSet = CreateDefaultSubobject<USandHealthAttributeSet>("HealthSet");
}

void APerson::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(APerson, CachedTeamId);
}

void APerson::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	SandAbilitySystemComp->RefreshAbilityActorInfo();

	if (IGenericTeamAgentInterface* TeamCtrl = Cast<IGenericTeamAgentInterface>(NewController))
	{
		CachedTeamId = TeamCtrl->GetGenericTeamId();
	}
}

void APerson::OnRep_Controller()
{
	Super::OnRep_Controller();
	SandAbilitySystemComp->RefreshAbilityActorInfo();
}

void APerson::BeginPlay()
{
	Super::BeginPlay();
	SandAbilitySystemComp->InitAbilityActorInfo(this, this); // todo: move this to initComp
}
