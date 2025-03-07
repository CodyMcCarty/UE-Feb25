// Copyright Just Wingin It Games

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameUserSettings.h"
#include "MyGameUserSettings.generated.h"

/**
 * 
 */
UCLASS()
class AFEB25_API UMyGameUserSettings : public UGameUserSettings
{
	GENERATED_BODY()

public:
	UMyGameUserSettings(const FObjectInitializer& ObjectInitializer);
	virtual void SetToDefaults() override;

	UFUNCTION(BlueprintCallable, Category=Settings)
	void SetInventoryCellSize(int32 NewCellSize);

	UFUNCTION(BlueprintPure, Category=Settings)
	int32 GetInventoryCellSize() const;

protected:
	UPROPERTY(config)
	int32 InventoryCellSize;
};
