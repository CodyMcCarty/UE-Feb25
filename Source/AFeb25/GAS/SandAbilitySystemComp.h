// Copyright Just Wingin It Games

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "SandAbilitySystemComp.generated.h"

/**
 * todo: doc
 */
UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class AFEB25_API USandAbilitySystemComp : public UAbilitySystemComponent
{
	GENERATED_BODY()

public:
	USandAbilitySystemComp();

protected:
	virtual void BeginPlay() override;

public:
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
};
