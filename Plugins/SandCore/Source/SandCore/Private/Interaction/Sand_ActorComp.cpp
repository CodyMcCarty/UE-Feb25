// Copyright Just Wingin It Games


#include "Interaction/Sand_ActorComp.h"


#include "Components/SceneCaptureComponent2D.h"
#include "Engine/TextureRenderTarget2D.h"
#include "Game/Sand_GState.h"
#include "Global/Sand_BPFunctionLibrary.h"
#include "Global/Sand_Global.h"
#include "Interaction/Sand_ActorCompInterface.h"
#include "Interaction/Sand_SceneCaptureWithLights.h"

#pragma region Lifecycle
USand_ActorComp::USand_ActorComp(const FObjectInitializer& ObjectInitializer)
    : Super(ObjectInitializer)
{
	PrimaryComponentTick.bCanEverTick = true;
	SetIsReplicatedByDefault(true);
	bAutoActivate = true;
	bWantsInitializeComponent = true;
}

void USand_ActorComp::InitializeComponent()
{
	Super::InitializeComponent();
	checkf(GetOwner()->Implements<USand_ActorCompInterface>(), TEXT("%s does not implement Sand_ActorCompInterface %hs"), *GetNameSafe(GetOwner()), __FUNCTION__);
	checkf(ISand_ActorCompInterface::Execute_GetSandActorComp(GetOwner()), TEXT("%s Actor doesn't overwrite GetSandActorComp %hs"), *GetNameSafe(GetOwner()), __FUNCTION__);
	if (NameAppellation.IsEmptyOrWhitespace() || NameAppellation.EqualTo(FText()))
	{
		NameAppellation = FText::FromString(GetNameSafe(GetOwner()->GetClass()));
	}
}

void USand_ActorComp::BeginPlay()
{
	Super::BeginPlay();

	// TODO: JoinPlayerFaction, Make CheatManagerExtension(see example in modular game features) and CallInEditor (server only)
	if (bShouldJoinPlayerFaction)
	{
		// if (ASand_GState* GState = GetWorld() ? GetWorld()->GetGameStateChecked<ASand_GState>() : nullptr)
		if (ASand_GState* GState = GetWorld()->GetGameState<ASand_GState>())
		{
			GState->JoinPlayerFaction(GetOwnerChecked<APawn>());
		}
	}
}

void USand_ActorComp::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	// leave for now, I'm gonna use this soon, I promise.
}
#pragma endregion Lifecycle


void USand_ActorComp::NotifyActorMarqueeSelected() //~ Note: Called by another class, paradigm is similar to AActor
{
	if (!CanBeMarqueeSelected()) { return; } //~ logic
	ReceiveActorMarqueeSelected(); // can be impl in BP Comp child
	ISand_ActorCompInterface::Execute_ActorMarqueeSelected(GetOwner()); // Can be impl in BP owner
	OnMarqueeSelected.Broadcast(GetOwner<APawn>()); // can be impl in other classes like a widget
}

void USand_ActorComp::NotifyActorMarqueeReleased()
{
	ReceiveActorMarqueeReleased();
	ISand_ActorCompInterface::Execute_ActorMarqueeReleased(GetOwner());
	OnMarqueeReleased.Broadcast(GetOwner<APawn>());
}

bool USand_ActorComp::CanBeMarqueeSelected_Implementation()
{
	return bShouldJoinPlayerFaction;
	// if (Faction && GetOwnerActor<APawn>())
	// {
	// 	const USand_GStateComp* GStateComp = USand_GStateComp::GetSandGStateCompChecked(GetWorld()->GetGameState());
	// 	return Faction.GetName() == GStateComp->PlayerFaction.GetName();
	// }
	// return false;
}

UTexture2D* USand_ActorComp::GetNewSelfie(const FVector SubjectLocation, const FRotator SubjectRotation, const float OffsetDistance/*85.f*/, const float Brightness/*100.f*/)
{
	const FVector SpawnLocation = SubjectLocation + SubjectRotation.Vector() * OffsetDistance;
	const FRotator SpawnRotation = (SubjectLocation - SpawnLocation).Rotation();
	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = GetOwner();
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn; // todo test this with pawn up against wall
	ASand_SceneCaptureWithLights* SceneCapture = GetWorld()->SpawnActor<ASand_SceneCaptureWithLights>(SpawnLocation, SpawnRotation, SpawnParams);
	SceneCapture->SetVisibleAndUnHide(true);

	// if (TextureRenderTarget) todo
	SceneCapture->GetCaptureComponent2D()->TextureTarget = USand_BPFunctionLibrary::CreateRenderTextureTarget(GetOwner(), RTF_RGBA8_SRGB, 256);
	SceneCapture->Brightness = Brightness;

	SceneCapture->GetCaptureComponent2D()->CaptureScene();
	Selfie = USand_BPFunctionLibrary::ConvertRenderTargetToTexture(SceneCapture->GetCaptureComponent2D()->TextureTarget);

	SceneCapture->SetVisibleAndUnHide(false);
	// todo check for memory leaks, RenderTextureTarget?
	SceneCapture->Destroy();

	return Selfie;
}

#pragma region NutsAndBolts
USand_ActorComp* USand_ActorComp::GetSandActorComp(AActor* FromActor)
{
	if (IsValid(FromActor) && FromActor->Implements<USand_ActorCompInterface>()) //~ Keep if Implements. Actors that don't return garbage data.  
	{
		return ISand_ActorCompInterface::Execute_GetSandActorComp(FromActor);
	}

	SAND_LOG(FromActor, Log, "Is Invalid or doesn't implement Sand_ActorCompInterface::GetSandActorComp")
	return nullptr;
}

bool USand_ActorComp::GetSandActorCompIsValid(USand_ActorComp*& AsSandActorComp, AActor* FromActor)
{
	AsSandActorComp = GetSandActorComp(FromActor);
	return AsSandActorComp != nullptr;
}

#pragma endregion NutsAndBolts
