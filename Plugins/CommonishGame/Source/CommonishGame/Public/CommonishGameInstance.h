// Copyright Just Wingin It Games

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "CommonishGameInstance.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnLocalPlayer, UCommonishLocalPlayer*, NewPlayer);

UCLASS(Abstract, Config = Game)
class COMMONISHGAME_API UCommonishGameInstance : public UGameInstance
{
	GENERATED_BODY()
	public:
	UCommonishGameInstance(const FObjectInitializer& ObjectInitializer);
	
	virtual int32 AddLocalPlayer(ULocalPlayer* NewPlayer, FPlatformUserId UserId) override;
	virtual bool RemoveLocalPlayer(ULocalPlayer* ExistingPlayer) override;
	
	UPROPERTY(BlueprintAssignable)
	FOnLocalPlayer OnLocalPlayerAdded;
	FOnLocalPlayer OnLocalPlayerRemoved;

private:
	/** This is the primary player*/
	TWeakObjectPtr<ULocalPlayer> PrimaryPlayer;
};
