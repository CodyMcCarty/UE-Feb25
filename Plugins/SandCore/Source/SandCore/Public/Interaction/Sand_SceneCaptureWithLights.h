// Copyright Just Wingin It Games

#pragma once

#include "CoreMinimal.h"
#include "Engine/SceneCapture2D.h"
#include "Sand_SceneCaptureWithLights.generated.h"

class URectLightComponent;

UCLASS()
class SANDCORE_API ASand_SceneCaptureWithLights : public ASceneCapture2D
{
	GENERATED_BODY()

public:
	ASand_SceneCaptureWithLights();

protected:
	virtual void BeginPlay() override;

public:
	UFUNCTION(BlueprintCallable, Category="Rendering", meta=(Keywords = "Visibility Hidden"))
	void SetVisibleAndUnHide(bool bVisibility) const;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<URectLightComponent> KeyLight;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<URectLightComponent> FillLight;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<URectLightComponent> BackLight;

	/** Controls the general brightness of all lights */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(ExposeOnSpawn=true))
	float Brightness{100.f};
};
