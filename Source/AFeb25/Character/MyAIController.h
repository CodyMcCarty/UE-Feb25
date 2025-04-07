// Copyright Just Wingin It Games

#pragma once

#include "CoreMinimal.h"
#include "ModularAIController.h"
#include "MyAIController.generated.h"

USTRUCT(BlueprintType)
struct FAICtrlBlueprintConfig
{
	GENERATED_BODY()

	/** The starting Team ID */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category=UserOptions)
	uint8 GenericTeamId{255};
};

UCLASS()
class AFEB25_API AMyAIController : public AModularAIController
{
	GENERATED_BODY()

public:
	AMyAIController(const FObjectInitializer& ObjectInitializer);

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category=UserOptions, meta=(ShowOnlyInnerProperties, DisplayName="AI Controller Config"))
	FAICtrlBlueprintConfig BPConfig;
};
