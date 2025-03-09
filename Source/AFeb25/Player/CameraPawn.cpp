// Copyright Just Wingin It Games


#include "CameraPawn.h"

#include "EngineUtils.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/SpringArmComponent.h"
#include "KismetTraceUtils.h"
#include "AFeb25/Global/FrameworkBlueprintLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "Net/UnrealNetwork.h"

static FAutoConsoleCommand ToggleDebugCamPawnCommand(
	TEXT("mydebug.campawn"),
	TEXT("Toggles camera pawn debugging on/off."),
	FConsoleCommandDelegate::CreateStatic(&ACameraPawn::ToggleDebugCamPawns)
);

void ACameraPawn::ToggleDebugCamPawns()
{
	UWorld* World = GEngine ? GEngine->GetCurrentPlayWorld() : nullptr;
	if (!World) { return; }

	for (TActorIterator<ACameraPawn> It(World); It; ++It)
	{
		ACameraPawn* Cam = *It;
		if (Cam)
		{
			Cam->SpringArmComp->bDrawDebugLagMarkers = !Cam->SpringArmComp->bDrawDebugLagMarkers;
		}
	}
}

namespace CamPawnHelpers
{
	static float GetZoomAlpha(float TargetArmLength, float MinZoom, float MaxZoom)
	{
		return (TargetArmLength - MinZoom) / (MaxZoom - MinZoom);
	}
}

ACameraPawn::ACameraPawn()
{
	PrimaryActorTick.bCanEverTick = true;

	//~ Using Custom Movement Replication. Human players send their location to the server.
	SetReplicateMovement(false);

	RootComponent = CreateDefaultSubobject<USceneComponent>("RootComp");
	SpringArmComp = CreateDefaultSubobject<USpringArmComponent>("SpringArmComp");
	SpringArmComp->SetupAttachment(RootComponent);

	SpringArmComp->bDoCollisionTest = false;
	SpringArmComp->TargetArmLength = 800.f;

	TargetArmLength = SpringArmComp->TargetArmLength;
	const float ArmLengthNormal = CamPawnHelpers::GetZoomAlpha(TargetArmLength, BPConfig.MinZoom, BPConfig.MaxZoom);
	MoveSpeed = FMath::Lerp(BPConfig.MinMoveSpeed, BPConfig.MaxMoveSpeed, ArmLengthNormal);
}

void ACameraPawn::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME_CONDITION(ACameraPawn, TransformSnapshot, COND_SkipOwner)
}

inline void ACameraPawn::PostInitializeComponents()
{
	Super::PostInitializeComponents();
}

void ACameraPawn::NotifyControllerChanged()
{
	APlayerController* PC = Cast<APlayerController>(Controller);
	if (IsLocallyControlled())
	{
		GetWorldTimerManager().SetTimer(TraceForCameraHeight_TimerHandle, this, &ThisClass::TraceForCameraHeight_Timer, 1 / BPConfig.TraceForCameraHeight_TimerFreq, true);
	}

	Super::NotifyControllerChanged(); //~calls delegates. and updates PreviousController
}

void ACameraPawn::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
}

void ACameraPawn::OnRep_Controller()
{
	Super::OnRep_Controller();

	GetWorldTimerManager().SetTimer(SendTransform_TimerHandle, this, &ThisClass::SendTransform_Timer, 1 / BPConfig.SendTransform_TimerFreq, true);
}

void ACameraPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	const APlayerController* PC = GetController<APlayerController>();
	const ULocalPlayer* LP = PC->GetLocalPlayer();

	UEnhancedInputLocalPlayerSubsystem* EnhancedInputSS = LP->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>();
	check(EnhancedInputSS);

	EnhancedInputSS->ClearAllMappings();
	if (BPConfig.DefaultInputMapping)
	{
		EnhancedInputSS->AddMappingContext(BPConfig.DefaultInputMapping, 0);
	}

	// UEnhancedInputComponent* EnhancedInputComp = CastChecked<UEnhancedInputComponent>(PlayerInputComponent);
}

void ACameraPawn::BeginPlay()
{
	Super::BeginPlay();

	TransformSnapshot.Location = GetActorLocation();
	TransformSnapshot.Yaw = GetActorRotation().Yaw;

	// todo: try and move some stuff to before BeginPlay();
	//~I don't want to use the spring arm's lag bc there's a decal attached to the spring arm's origin or base. Setting the location of the decal in tick causes artifacts, so we mimic the spring arms lag functionality.
	SpringArmComp->bEnableCameraLag = false;
	SpringArmComp->bEnableCameraRotationLag = false;

	//todo: ~reset pitch. AddControllerPitchInput()
	// FRotator SpringArmRot = SpringArmComp->GetRelativeRotation();
	// if (SpringArmRot.Pitch < 0)
	// {
	// 	SpringArmRot.Pitch += 360;
	// 	SpringArmRot.Normalize();
	// 	SpringArmComp->SetRelativeRotation(SpringArmRot);
	// }
}

// todo: DeltaTime with pause
void ACameraPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);


	if (IsLocallyControlled()) //Controller && Controller->IsLocalPlayerController())
	{
		//~Zoom
		bDebug_IsRunningPlayerTickLogic = true;
		SpringArmComp->TargetArmLength = FMath::FInterpTo(SpringArmComp->TargetArmLength, TargetArmLength, DeltaTime, BPConfig.CameraZoomLagSpeed);

		//~Movement
		FVector InputVector = ConsumeMovementInputVector();
		FVector Velocity = InputVector * MoveSpeed * DeltaTime;
		TransformSnapshot.Location += Velocity;

		//~Rotation. (note on Rot.Pitch) Normalized|Denormalized: LookAtGround=-85|275, 45Degrees=-45|315 ,StraitAhead=0|0, SlightlyUp=10|10. Most Rots are normalized, ControlRot isn't.
		FRotator ControlRot = GetControlRotation().GetNormalized();
		ControlRot.Pitch = FMath::Clamp(ControlRot.Pitch, -85, 10);
		TransformSnapshot.Yaw = ControlRot.Yaw;
		Controller->SetControlRotation(ControlRot.GetDenormalized());

		const FRotator CurrentRot(SpringArmComp->GetRelativeRotation().Pitch, GetActorRotation().Yaw, 0);
		const FRotator TargetRot = FRotator(FMath::QInterpTo(FQuat(CurrentRot), FQuat(ControlRot), DeltaTime, SpringArmComp->CameraRotationLagSpeed));

		const FRotator TargetSpringArmRot(TargetRot.Pitch, 0, 0);
		SpringArmComp->SetRelativeRotation(TargetSpringArmRot);

		const FRotator TargetActorRot(0, TargetRot.Yaw, 0);
		SetActorRotation(TargetActorRot);

		if (GetLocalRole() == ROLE_AutonomousProxy)
		{
			bDebug_IsRunningClientOnlyPlayerTickLogic = true;
		}
	}
	else
	{
		bDebug_IsRunningNonPlayerTickLogic = true;

		const FRotator Rotation(0, TransformSnapshot.Yaw, 0);
		SetActorRotation(Rotation);
	}

	const FVector ActorLocation = GetActorLocation();
	const FVector TargetLocation = FMath::VInterpTo(ActorLocation, TransformSnapshot.Location, DeltaTime, SpringArmComp->CameraLagSpeed);
	SetActorLocation(TargetLocation);

#if WITH_EDITOR
	UWorld* World = GetWorld();
	if (SpringArmComp->bDrawDebugLagMarkers && World)
	{
		DrawDebugSphere(World, ActorLocation, 5.f, 8, FColor::Yellow);
		DrawDebugSphere(World, TransformSnapshot.Location, 5.f, 8, FColor::Green);
		DrawDebugDirectionalArrow(GetWorld(), ActorLocation, TransformSnapshot.Location, 7.5f, FColor::Green);

		// todo: less debug stuff.
		DrawDebugCone(World, ActorLocation, GetControlRotation().Vector(), 125.f, 0.7f, 0.f, 8, FColor::Yellow);
		DrawDebugCone(World, ActorLocation, GetActorForwardVector(), 175.f, 0.7f, 0.f, 8, FColor::Orange);
		DrawDebugCone(World, ActorLocation, SpringArmComp->GetForwardVector(), 225.f, 0.7f, 0.f, 8, FColor::Red);
		GEngine->AddOnScreenDebugMessage(1, DeltaTime, FColor::Emerald, FString::Printf(TEXT("GetControlRotation()=%s"), *GetControlRotation().ToCompactString()));
		GEngine->AddOnScreenDebugMessage(2, DeltaTime, FColor::Emerald, FString::Printf(TEXT("GetActorRotation()=%s"), *GetActorRotation().ToCompactString()));
		GEngine->AddOnScreenDebugMessage(3, DeltaTime, FColor::Emerald, FString::Printf(TEXT("SpringArmComp->GetRelativeRotation()=%s"), *SpringArmComp->GetRelativeRotation().ToCompactString()));
		GEngine->AddOnScreenDebugMessage(4, DeltaTime, FColor::Emerald, FString::Printf(TEXT("TransformSnapshot.Yaw=%f"), TransformSnapshot.Yaw));
	}
#endif
}

void ACameraPawn::TraceForCameraHeight_Timer()
{
	bDebug_IsTracingForCameraHeight = true;
	const FVector Location = TransformSnapshot.Location;

	TArray<FHitResult> HitResults;
	FVector Dist = FVector(0.f, 0.f, 10'000.f);
	FVector Start = Location + Dist;
	FVector End = Location - Dist;
	FCollisionQueryParams QueryParams = FCollisionQueryParams::DefaultQueryParam;
	QueryParams.AddIgnoredActor(this);
	QueryParams.bTraceComplex = false;
	FCollisionResponseParams ResponeParams = FCollisionResponseParams::DefaultResponseParam;
	bool bHit = GetWorld()->SweepMultiByChannel(HitResults, Start, End, FQuat::Identity, BPConfig.TerrainHeightTrace, FCollisionShape::MakeSphere(50.f));

#if WITH_EDITOR
	if (SpringArmComp->bDrawDebugLagMarkers)
	{
		DrawDebugSphereTraceMulti(GetWorld(), Start, End, 50.f, EDrawDebugTrace::ForOneFrame, bHit, HitResults, FLinearColor::Red, FLinearColor::Green, 5.f);
	}
#endif

	// a blocking hit (if found) will be the last element of the array. the results are [0] is top floor [last] is terrain.
	// todo: have floor system.
	if (!HitResults.IsEmpty())
	{
		double GroundZ = HitResults[0].Location.Z;
		TransformSnapshot.Location.Z = GroundZ;
	}

	// todo: add check and fall back for unreasonable heights.
}

void ACameraPawn::SendTransform_Timer()
{
	bDebug_IsSendingTransformTimer = true;

	TransformSnapshot.Sequence++;
	Server_SetTransform(TransformSnapshot);
}

void ACameraPawn::Server_SetTransform_Implementation(FTransformSnapshot NewTransform)
{
	bDebug_IsServer_SetTrans = true;
	//  todo call onrep_?
	if (NewTransform.Sequence > TransformSnapshot.Sequence)
	{
		TransformSnapshot = NewTransform;
	}
}

void ACameraPawn::OnRep_TransformSnapshot(const FTransformSnapshot& PrevTransform)
{
	bDebug_IsOnRep_Trans = true;
	if (IsLocallyControlled())
	{
		// todo remove debug code.
		UE_LOG(LogTemp, Warning, TEXT("LocallyControlled player called OnRep_Trans"));
	}
	if (PrevTransform.Sequence > TransformSnapshot.Sequence)
	{
		TransformSnapshot = PrevTransform;
	}
}

void ACameraPawn::Move(FVector2D& Direction, const float Multiplier/*-1.f*/)
{
	Direction = Direction.GetSafeNormal() * Multiplier;
	const FRotator YawRotation(0, GetControlRotation().Yaw, 0);
	const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);
	AddMovementInput(ForwardDirection, Direction.X);
	AddMovementInput(RightDirection, Direction.Y);
}

void ACameraPawn::Zoom(float ZoomValue, const float Multiplier/*-1.f*/, const bool UpdateMoveSpeed/*true*/)
{
	ZoomValue *= Multiplier;
	float ZoomDelta = SpringArmComp->TargetArmLength / UE_GOLDEN_RATIO;
	ZoomDelta = FMath::Max(ZoomDelta, 50.f);

	TargetArmLength += ZoomDelta * ZoomValue;
	TargetArmLength = FMath::Clamp(TargetArmLength, BPConfig.MinZoom, BPConfig.MaxZoom);

	if (UpdateMoveSpeed)
	{
		const float ArmLengthNormal = (TargetArmLength - BPConfig.MinZoom) / (BPConfig.MaxZoom - BPConfig.MinZoom);
		MoveSpeed = FMath::Lerp(BPConfig.MinMoveSpeed, BPConfig.MaxMoveSpeed, ArmLengthNormal);
	}
}

void ACameraPawn::Rotate(FVector2D& AddRotation, const float Multiplier/*-1.f*/)
{
	AddRotation *= Multiplier;
	AddControllerYawInput(AddRotation.X);
	AddControllerPitchInput(AddRotation.Y);
}

void ACameraPawn::SetInputModeDefaultAndRestoreMousePos()
{
	// todo: if this is my only reference to my PC, then I should break this out into a SS or BPFL
	// AMyPlayerController* PC = Cast<AMyPlayerController>(Controller);
	// PC->SetMouseLocation(TempMousePos.X, TempMousePos.Y);
	// PC->SetShowMouseCursor(true);
	// PC->SetInputModeToDefault();
	UFrameworkBlueprintLibrary::SetInputMode_RTSStyleWithMouseSave(Cast<APlayerController>(Controller), EInputMode::RestoreCursor, TempMousePos);
}

void ACameraPawn::SetInputModeCaptureMouse()
{
	// APlayerController* PC = Cast<APlayerController>(Controller);
	// // PC->GetMousePosition(TempMousePos.X, TempMousePos.Y);
	// PC->SetShowMouseCursor(false);
	// PC->SetInputMode(FInputModeGameOnly());
	UFrameworkBlueprintLibrary::SetInputMode_RTSStyleWithMouseSave(Cast<APlayerController>(Controller), EInputMode::HideCursor, TempMousePos);
}
