// Copyright Just Wingin It Games

#pragma once

#include "CoreMinimal.h"
#include "ModularCharacter.h"
#include "Interaction/Sand_ActorCompInterface.h"

#include "Person.generated.h"

class UInventoryManagerComp;
class UWidgetComponent;
/**
 * Todo Doc
 */
UCLASS()
class AFEB25_API APerson : public AModularCharacter, public ISand_ActorCompInterface
{

	GENERATED_BODY()
public:
	APerson();
	virtual void PostInitializeComponents() override;
	// virtual void ActorJoinedPlayerFaction_Implementation() override;
	// virtual void ActorMarqueeSelected_Implementation() override;
	// virtual void ActorMarqueeReleased_Implementation() override;
	virtual USand_ActorComp* GetSandActorComp_Implementation() override { return SandActorComp; }

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	USand_ActorComp* SandActorComp;

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<USand_ActorComp> SandActorCompClass;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UInventoryManagerComp* InventoryComp;

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UInventoryManagerComp> InventoryCompClass;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UWidgetComponent* Nameplate;
};






//======== Overrides ==========
// public:
// virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
// virtual void PostInitializeComponents() override;
// virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
// protected:
// virtual void BeginPlay() override;
// public:
// virtual void Tick(float DeltaTime) override;
// virtual void NotifyControllerChanged() override;
// virtual void OnRep_Controller() override;
// virtual void OnRep_PlayerState() override;
// virtual void PossessedBy(AController* NewController) override;
// virtual void UnPossessed() override;
// virtual void DetachFromControllerPendingDestroy() override;
// virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
// virtual void Destroyed() override;
// public:
// virtual void NotifyActorBeginCursorOver() override;
// virtual void NotifyActorEndCursorOver() override;
// virtual void NotifyActorOnClicked(FKey ButtonPressed = EKeys::LeftMouseButton) override;


