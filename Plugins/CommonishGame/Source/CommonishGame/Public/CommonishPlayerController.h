// Copyright Just Wingin It Games

#pragma once

#include "CoreMinimal.h"
#include "ModularPlayerController.h"

#include "CommonishPlayerController.generated.h"

class APawn;
class UObject;

UCLASS(config=Game)
class COMMONISHGAME_API ACommonishPlayerController : public AModularPlayerController
{
	GENERATED_BODY()

public:
	ACommonishPlayerController(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	virtual void ReceivedPlayer() override;
	virtual void SetPawn(APawn* InPawn) override;
	virtual void OnPossess(class APawn* APawn) override;
	virtual void OnUnPossess() override;

protected:
	virtual void OnRep_PlayerState() override;
};
