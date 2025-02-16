// Copyright Just Wingin It Games

#pragma once

#include "CoreMinimal.h"
#include "ModularGameState.h"
#include "Sand_GState.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnGStateSignature);

/**
 * todo doc
 */
UCLASS()
class SANDCORE_API ASand_GState : public AModularGameStateBase
{
	GENERATED_BODY()

public:
	ASand_GState();

	void JoinPlayerFaction(APawn* JoiningPawn);

	/** todo temp until faction system */
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<APawn*> PlayerSquad;
	
	UPROPERTY(BlueprintAssignable, Category=SandHud, meta=(Keywords="On Faction Squad Pawn Join"))
	FOnGStateSignature OnPlayerSquadChanged;
};
