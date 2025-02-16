// Copyright Just Wingin It Games


#include "Player/Sand_PController.h"

#include "Global/Sand_BPFunctionLibrary.h"
#include "Global/Sand_Global.h"
#include "Interaction/Sand_ActorComp.h"
#include "Player/Sand_Hud.h"

#pragma region Lifecycle
ASand_PController::ASand_PController()
{
	bShowMouseCursor = true;
}

void ASand_PController::BeginPlay()
{
	Super::BeginPlay();
	SetInputModeToDefault();
}
#pragma endregion Lifecycle

void ASand_PController::SetInputModeToDefault()
{
	FInputModeGameAndUI InputMode;
	InputMode.SetHideCursorDuringCapture(false);
	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::LockInFullscreen);
	SetInputMode(InputMode);
}

bool ASand_PController::GetMarqueedPawnsIsValid(TArray<APawn*>& MarqueedPawns) const
{
	const ASand_Hud* Hud = GetHUD<ASand_Hud>();
	if (!Hud)
	{
		SAND_LOG(this, Warning, "Hud is NOT valid");
		return false;
	}

	MarqueedPawns = Hud->GetMarqueePawns();
	if (!MarqueedPawns.IsValidIndex(0))
	{
		SAND_LOG(this, Log, "MarqueeActors[0] is not a valid index");
		return false;
	}

	return true;
}

#pragma region NutsAndBolts
AActor* ASand_PController::GetClickableActorUnderCursor() const
{
	FHitResult HitResult;
	GetHitResultUnderCursorByChannel(static_cast<ETraceTypeQuery>(ECC_Camera), true, HitResult);
	AActor* HitActor = HitResult.GetActor();
	if (USand_ActorComp::GetSandActorComp(HitActor))
	{
		return HitActor;
	}
	return nullptr;
}

void ASand_PController::SetClickedActor(AActor* NewClickedActor)
{
	if (!IsValid(NewClickedActor)) { return; }
	if (ClickedActor == NewClickedActor) { return; }

	const bool bHasComp = USand_ActorComp::GetSandActorComp(NewClickedActor) != nullptr;
	if (bHasComp)
	{
		AActor* PrevClickedActor = ClickedActor;
		ClickedActor = NewClickedActor;
		OnClickedActorChanged.Broadcast(ClickedActor, PrevClickedActor);
	}
}

bool ASand_PController::GetSandHudIsValid(ASand_Hud*& AsSandHud) const
{
	AsSandHud = GetHUD<ASand_Hud>();
	return IsValid(AsSandHud);
}
#pragma endregion NutsAndBolts
