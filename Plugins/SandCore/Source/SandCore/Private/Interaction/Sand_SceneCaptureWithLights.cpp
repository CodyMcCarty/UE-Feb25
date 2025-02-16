// Copyright Just Wingin It Games


#include "Interaction/Sand_SceneCaptureWithLights.h"

#include "Components/RectLightComponent.h"
#include "Components/SceneCaptureComponent2D.h"

ASand_SceneCaptureWithLights::ASand_SceneCaptureWithLights()
{
	PrimaryActorTick.bCanEverTick = false;

	// Setup USceneCaptureComponent2D
	USceneCaptureComponent2D* SceneCaptureComp = GetCaptureComponent2D();
	SceneCaptureComp->bCaptureEveryFrame = false;
	SceneCaptureComp->bCaptureOnMovement = false;
	SceneCaptureComp->FOVAngle = 40.f;
	SceneCaptureComp->CaptureSource = SCS_FinalColorLDR;

	// Set up lights
	KeyLight = CreateDefaultSubobject<URectLightComponent>(TEXT("KeyLight"));
	KeyLight->SetupAttachment(SceneCaptureComp);
	KeyLight->SetRelativeLocation(FVector(-325.f, -440.f, 70.f));
	// x y z = roll, pitch, yaw
	KeyLight->SetRelativeRotation(FRotator::MakeFromEuler(FVector(0.f, -5.f, 40.f)));
	KeyLight->IntensityUnits = ELightUnits::Lumens;
	KeyLight->Intensity = Brightness;
	KeyLight->SourceWidth = 7.f;
	KeyLight->SourceHeight = 5.f;
	KeyLight->BarnDoorAngle = 25.f;
	KeyLight->BarnDoorLength = 115.f;

	FillLight = CreateDefaultSubobject<URectLightComponent>(TEXT("FillLight"));
	FillLight->SetupAttachment(SceneCaptureComp);
	FillLight->SetRelativeLocation(FVector(-325.f, 300.f, 70.f));
	FillLight->SetRelativeRotation(FRotator::MakeFromEuler(FVector(0.f, -5.f, -38.f)));
	FillLight->IntensityUnits = ELightUnits::Lumens;
	FillLight->Intensity = Brightness * 0.6f;
	FillLight->SourceWidth = 40.f;
	FillLight->SourceHeight = 40.f;
	FillLight->BarnDoorAngle = 25.f;
	FillLight->BarnDoorLength = 115.f;

	BackLight = CreateDefaultSubobject<URectLightComponent>(TEXT("BackLight"));
	BackLight->SetupAttachment(SceneCaptureComp);
	BackLight->SetRelativeLocation(FVector(192.5f, -75.f, 78.5f));
	BackLight->SetRelativeRotation(FRotator::MakeFromEuler(FVector(0.f, -30.f, 150.f)));
	BackLight->IntensityUnits = ELightUnits::Lumens;
	BackLight->Intensity = 10.f;
	BackLight->SourceWidth = 40.f;
	BackLight->SourceHeight = 40.f;
	BackLight->BarnDoorAngle = 25.f;
	BackLight->BarnDoorLength = 115.f;
}

void ASand_SceneCaptureWithLights::BeginPlay()
{
	Super::BeginPlay();
	// SetVisibleAndUnHide(false);
}

void ASand_SceneCaptureWithLights::SetVisibleAndUnHide(const bool bVisibility) const
{
	RootComponent->SetVisibility(bVisibility, true);
	RootComponent->SetHiddenInGame(!bVisibility, true);
}

