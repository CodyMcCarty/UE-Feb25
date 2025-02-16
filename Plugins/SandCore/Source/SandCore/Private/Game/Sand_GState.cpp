// Copyright Just Wingin It Games


#include "Game/Sand_GState.h"

#include "Interaction/Sand_ActorCompInterface.h"

ASand_GState::ASand_GState()
{
	
}

void ASand_GState::JoinPlayerFaction(APawn* JoiningPawn)
{
	if (!JoiningPawn || PlayerSquad.Contains(JoiningPawn)) { return;}
	
	PlayerSquad.Add(JoiningPawn);
	ISand_ActorCompInterface::Execute_ActorJoinedPlayerFaction(JoiningPawn);
	OnPlayerSquadChanged.Broadcast();
}
