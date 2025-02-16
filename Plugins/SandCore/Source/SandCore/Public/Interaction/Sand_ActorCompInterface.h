// Copyright Just Wingin It Games

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "Sand_ActorCompInterface.generated.h"

class USand_ActorComp;

// This class does not need to be modified.
UINTERFACE()
class USand_ActorCompInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * Interface needed for Sand_ActorComp. Implement this in SandActorComp's owning actor.
 * Overwrite GetSandActorComp()
 */
class SANDCORE_API ISand_ActorCompInterface
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:

	// todo do these need categories? no they show up as class
	// todo can I make this function = 0? I can unimplemented()
	/** Owner should overwrite this function to return the actors SandActorComp. */
	UFUNCTION(BlueprintNativeEvent) 
	USand_ActorComp* GetSandActorComp();

	/** Overwrite Marquee Selected & Released Event to respond to being Marqueed. see SandActorComp::CanBeMarqueedSelected */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void ActorMarqueeSelected();

	/** Overwrite Marquee Selected & Released Event to respond to being Marqueed. see SandActorComp::CanBeMarqueedSelected */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void ActorMarqueeReleased();

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void ActorJoinedPlayerFaction();
};
