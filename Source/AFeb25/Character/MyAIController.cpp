// Copyright Just Wingin It Games


#include "MyAIController.h"


AMyAIController::AMyAIController(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	PrimaryActorTick.bCanEverTick = true;
	SetGenericTeamId(BPConfig.GenericTeamId);
	// bWantsPlayerState = true;
}

void AMyAIController::BeginPlay()
{
	Super::BeginPlay();
}

void AMyAIController::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}
