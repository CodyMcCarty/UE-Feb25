// Copyright Just Wingin It Games


#include "CameraPawn.h"

#include "EngineUtils.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "KismetTraceUtils.h"
#include "MyPlayerController.h"
#include "SAdvancedRotationInputBox.h"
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
			Cam->bDebugCamPawn = !Cam->bDebugCamPawn;
		}
	}
}

ACameraPawn::ACameraPawn()
{
	PrimaryActorTick.bCanEverTick = true;
	SetReplicateMovement(false); //~ Using Custom Movement Replication. See TransformSnapshotFromLocalPlayer.

	RootComponent = CreateDefaultSubobject<USceneComponent>("RootComp");
	SpringArmComp = CreateDefaultSubobject<USpringArmComponent>("SpringArmComp");
	SpringArmComp->SetupAttachment(RootComponent);

	SpringArmComp->bDoCollisionTest = false;
	SpringArmComp->TargetArmLength = 800.f;

	ArmLength = SpringArmComp->TargetArmLength;
	const float ArmLengthNormal = (ArmLength - MinZoom) / (MaxZoom - MinZoom);
	MoveSpeed = FMath::Lerp(MinMoveSpeed, MaxMoveSpeed, ArmLengthNormal);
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
		GetWorldTimerManager().SetTimer(TraceForCameraHeight_TimerHandle, this, &ThisClass::TraceForCameraHeight_Timer, 1 / TraceForCameraHeight_TimerFreq, true);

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

	GetWorldTimerManager().SetTimer(SendTransform_TimerHandle, this, &ThisClass::SendTransform_Timer, 1 / SendTransform_TimerFreq, true);
}

void ACameraPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	const APlayerController* PC = GetController<APlayerController>();
	const ULocalPlayer* LP = PC->GetLocalPlayer();

	UEnhancedInputLocalPlayerSubsystem* EnhancedInputSS = LP->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>();
	check(EnhancedInputSS);

	EnhancedInputSS->ClearAllMappings();
	if (DefaultInputMapping)
	{
		EnhancedInputSS->AddMappingContext(DefaultInputMapping, 0);
	}

	UEnhancedInputComponent* EnhancedInputComp = CastChecked<UEnhancedInputComponent>(PlayerInputComponent);
}

void ACameraPawn::BeginPlay()
{
	Super::BeginPlay();

	TransformSnapshot.Location = GetActorLocation();
	TransformSnapshot.Rotation = GetActorRotation();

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

	// FVector Location = GetActorLocation(); // todo: move to end and make const for better read.
	// FRotator Rotator = GetControlRotation();

	// these are normally set elsewhere, but are here for debug reasons.
	// MoveSpeed = 800.f;
	SpringArmComp->CameraLagSpeed = 3.f;

	if (IsLocallyControlled()) //Controller && Controller->IsLocalPlayerController())
	{
		//~Zoom
		bDebug_IsRunningPlayerTickLogic = true;
		SpringArmComp->TargetArmLength = FMath::FInterpTo(SpringArmComp->TargetArmLength, ArmLength, DeltaTime, CameraZoomLagSpeed);

		//~Movement
		FVector InputVector = ConsumeMovementInputVector();
		FVector Velocity = InputVector * MoveSpeed * DeltaTime;
		TransformSnapshot.Location += Velocity;

		//~Rotation
		// double Pitch = FMath::FInterpTo(GetActorRotation().Pitch, TransformSnapshot.Rotation.Pitch, DeltaTime, SpringArmComp->CameraRotationLagSpeed);
		// FRotator SpringArmRot = SpringArmComp->GetRelativeRotation();
		// Pitch = FMath::Clamp(Pitch, -80, 0);
		// FRotator NewRotation(Pitch, 0, 0);
		// SpringArmComp->SetRelativeRotation(NewRotation);
		// SpringArmComp->SetRelativeRotation(NewRotation);
		// FRotator RelativeRotation = SpringArmComp->GetRelativeRotation();
		// FRotator ComponentRotation = SpringArmComp->GetComponentRotation();
		// FRotator DesiredRotation = SpringArmComp->GetDesiredRotation();
		// FRotator TargetRotation = SpringArmComp->GetTargetRotation();
		// Pitch = FMath::Clamp(Pitch, 280, 355); // CR=280 355 SArmRot= -80 -5

		// FRotator Rotation = TransformSnapshot.Rotation;
		TransformSnapshot.Rotation = GetControlRotation();
		double TargetPitch = FRotator::NormalizeAxis(TransformSnapshot.Rotation.Pitch);
		TargetPitch = FMath::Clamp(TargetPitch, -80, -1); // todo: un-hardcode
		FRotator SpringArmRotation = SpringArmComp->GetRelativeRotation();
		SpringArmRotation.Pitch = FMath::FInterpTo(SpringArmRotation.Pitch, TargetPitch, DeltaTime, SpringArmComp->CameraRotationLagSpeed);
		SpringArmComp->SetRelativeRotation(SpringArmRotation);

		// Rotation.Normalize();
		// FQuat Quat = FQuat(FRotator(Pitch, 0, 0));
		// Rotation.Pitch = FMath::UnwindDegrees(Rotation.Pitch + 360);

		if (GetLocalRole() == ROLE_AutonomousProxy)
		{
			bDebug_IsRunningClientOnlyPlayerTickLogic = true;
		}
	}
	else
	{
		bDebug_IsRunningNonPlayerTickLogic = true;
		// DeltaLocation = FMath::VInterpTo(GetActorLocation(), TransformSnapshot.Location, DeltaTime, SpringArmComp->CameraLagSpeed);
		// DeltaLocation = DeltaLocation - GetActorLocation();
		// NewLocation = TransformSnapshot.Location;
		// Rotator = TransformSnapshot.Rotation;
	}

	const FVector ActorLocation = GetActorLocation();
	FVector TargetLocation = FMath::VInterpTo(ActorLocation, TransformSnapshot.Location, DeltaTime, SpringArmComp->CameraLagSpeed);
	SetActorLocation(TargetLocation);

	// double Yaw = FMath::FInterpTo(GetActorRotation().Yaw, TransformSnapshot.Rotation.Yaw, DeltaTime, SpringArmComp->CameraRotationLagSpeed);
	// // FRotator Rotation = FMath::RInterpTo(GetActorRotation(), TransformSnapshot.Rotation, DeltaTime, SpringArmComp->CameraRotationLagSpeed);
	const FRotator ActorRotation = GetActorRotation();
	double TargetYaw = FRotator::NormalizeAxis(TransformSnapshot.Rotation.Yaw);
	double YawDiff = FRotator::NormalizeAxis(TargetYaw - ActorRotation.Yaw);
	double NewYaw = FMath::FInterpTo(ActorRotation.Yaw, ActorRotation.Yaw + YawDiff, DeltaTime, SpringArmComp->CameraRotationLagSpeed);
	// TargetYaw = FMath::FInterpTo(ActorRotation.Yaw, TargetYaw, DeltaTime, SpringArmComp->CameraRotationLagSpeed);
	// TargetYaw = FMath::FixedTurn(ActorRotation.Yaw, TargetYaw, SpringArmComp->CameraRotationLagSpeed * DeltaTime);
	SetActorRotation(FRotator(0, NewYaw, 0));

	UWorld* World = GetWorld();
	if (bDebugCamPawn && World)
	{
		// todo test debug command.
		// yellow where I am, green where I'm going. green line between
		// FVector ActorLocation = GetActorLocation();
		DrawDebugSphere(World, ActorLocation, 5.f, 8, FColor::Yellow);
		DrawDebugSphere(World, TransformSnapshot.Location, 5.f, 8, FColor::Green);
		const FVector ToOrigin = ActorLocation - TransformSnapshot.Location;
		DrawDebugDirectionalArrow(GetWorld(), ActorLocation, TransformSnapshot.Location, 7.5f, FColor::Green);

		DrawDebugCone(World, ActorLocation, GetControlRotation().Vector(), 125.f, 0.7f, 0.f, 8, FColor::Yellow);
		GEngine->AddOnScreenDebugMessage(1, DeltaTime, FColor::Emerald, FString::Printf(TEXT("GetControlRotation()=%s"), *GetControlRotation().ToCompactString()));
		DrawDebugCone(World, ActorLocation, GetActorForwardVector(), 175.f, 0.7f, 0.f, 8, FColor::Orange);
		DrawDebugCone(World, ActorLocation, SpringArmComp->GetForwardVector(), 225.f, 0.7f, 0.f, 8, FColor::Red);
		GEngine->AddOnScreenDebugMessage(2, DeltaTime, FColor::Emerald, FString::Printf(TEXT("SpringArmComp->GetRelativeRotation()=%s"), *SpringArmComp->GetRelativeRotation().ToCompactString()));
		GEngine->AddOnScreenDebugMessage(3, DeltaTime, FColor::Emerald, FString::Printf(TEXT("TransformSnapshot.Rotation=%s"), *TransformSnapshot.Rotation.ToCompactString()));
		// DrawDebugLine(World, SpringArmComp->GetComponentLocation(), FVector::ZeroVector, FColor::Red);
	}
}

void ACameraPawn::TraceForCameraHeight_Timer()
{
	bDebug_IsTracingForCameraHeight = true;
	const FVector Location = TransformSnapshot.Location;

	TArray<FHitResult> HitResults;
	FVector Dist = FVector(0.f, 0.f, 10'000.f);
	FVector Start = Location + Dist;
	FVector End = Location - Dist;
	ECollisionChannel TraceChannel = ECC_Visibility; // todo: make this a member field
	FCollisionQueryParams QueryParams = FCollisionQueryParams::DefaultQueryParam;
	QueryParams.AddIgnoredActor(this);
	QueryParams.bTraceComplex = false;
	FCollisionResponseParams ResponeParams = FCollisionResponseParams::DefaultResponseParam;
	bool bHit = GetWorld()->SweepMultiByChannel(HitResults, Start, End, FQuat::Identity, TraceChannel, FCollisionShape::MakeSphere(50.f));

	if (bDebugCamPawn)
	{
		DrawDebugSphereTraceMulti(GetWorld(), Start, End, 50.f, EDrawDebugTrace::ForOneFrame, bHit, HitResults, FLinearColor::Red, FLinearColor::Green, 5.f);
	}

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
	// todo: log who, net. isHuman, isServer
	bDebug_IsSendingTransformTimer = true;

	TransformSnapshot.Sequence++;
	Server_SetTransform(TransformSnapshot);
}

void ACameraPawn::Server_SetTransform_Implementation(FTransformSnapshot NewTransform)
{
	bDebug_IsServer_SetTrans = true;
	//  todo call onrep?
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

void ACameraPawn::Rotate(FVector2D& AddRotation, const float Multiplier/*-1.f*/)
{
	AddRotation *= Multiplier;
	AddControllerYawInput(AddRotation.X);

	FRotator ControlRotation = GetControlRotation();
	double TargetPitch = ControlRotation.Pitch + AddRotation.Y;
	TargetPitch = FMath::Clamp(TargetPitch, 280, 359); // 280 to 355 todo: un-hardcode
	ControlRotation.Pitch = TargetPitch;
	Controller->SetControlRotation(ControlRotation);
	// AddControllerPitchInput(AddRotation.Y);
}

void ACameraPawn::SetInputModeDefaultAndRestoreMousePos()
{
	AMyPlayerController* PC = Cast<AMyPlayerController>(Controller);
	PC->SetMouseLocation(MousePos.X, MousePos.Y);
	PC->SetShowMouseCursor(true);
	PC->SetInputModeToDefault();
}

void ACameraPawn::SetInputModeCaptureMouse()
{
	APlayerController* PC = Cast<APlayerController>(Controller);
	PC->GetMousePosition(MousePos.X, MousePos.Y);
	PC->SetShowMouseCursor(false);
	PC->SetInputMode(FInputModeGameOnly());
}

void ACameraPawn::Zoom(float ZoomValue, const float Multiplier/*-1.f*/, const bool UpdateMoveSpeed/*true*/)
{
	ZoomValue *= Multiplier;
	float ZoomDelta = SpringArmComp->TargetArmLength / UE_GOLDEN_RATIO;
	ZoomDelta = FMath::Max(ZoomDelta, 50.f);

	ArmLength += ZoomDelta * ZoomValue;
	ArmLength = FMath::Clamp(ArmLength, MinZoom, MaxZoom);

	if (UpdateMoveSpeed)
	{
		const float ArmLengthNormal = (ArmLength - MinZoom) / (MaxZoom - MinZoom);
		MoveSpeed = FMath::Lerp(MinMoveSpeed, MaxMoveSpeed, ArmLengthNormal);
	}
}
