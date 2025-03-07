// Copyright Just Wingin It Games


#include "CameraPawn.h"

#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"


ACameraPawn::ACameraPawn()
{
	PrimaryActorTick.bCanEverTick = true;
	SetReplicateMovement(false); //~ Using Custom Movement Replication. See TransformSnapshotFromLocalPlayer.

	RootComponent = CreateDefaultSubobject<USceneComponent>("RootComp");
	SpringArmComp = CreateDefaultSubobject<USpringArmComponent>("SpringArmComp");
	SpringArmComp->SetupAttachment(RootComponent);

	SpringArmComp->bDoCollisionTest = false;
	SpringArmComp->TargetArmLength = 800.f;
}

void ACameraPawn::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
}

inline void ACameraPawn::PostInitializeComponents()
{
	Super::PostInitializeComponents();

}

void ACameraPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

void ACameraPawn::BeginPlay()
{
	Super::BeginPlay();

	//~I want different location updates depending on if this is the server's local player, an autonomous proxy, or simulated proxy.
	check(Controller);
	const ENetMode NetMode = GetNetMode();
	if (NetMode == NM_Client && GetLocalRole() == ROLE_AutonomousProxy)
	{
		GetWorldTimerManager().SetTimer(SendTransform_TimerHandle, this, &ThisClass::SendTransform_Timer, 1 / SendTransform_TimerFreq, true);
	}

	// todo: try and moce some stuff to before BeginPlay();
	//~I don't want to use the spring arm's lag bc there's a decal attached to the spring arm's origin or base. Setting the location of the decal in tick causes artifacts, so we mimic the spring arms lag functionality.
	SpringArmComp->bEnableCameraLag = false;
	SpringArmComp->bEnableCameraRotationLag = false;
	
	//~reset pitch. AddControllerPitchInput()
}

void ACameraPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// todo: DeltaTime with pause

	FVector DeltaLocation(FVector::ZeroVector);
	FRotator NewRot = GetActorRotation();

	if (Controller && Controller->IsLocalPlayerController())
	{
		IsHuman_Debug = 1;
		SpringArmComp->TargetArmLength = FMath::FInterpTo(SpringArmComp->TargetArmLength, ArmLength, DeltaTime, CameraZoomLagSpeed);

		const FVector InputVector = ConsumeMovementInputVector().GetSafeNormal();
		const FVector Velocity = InputVector * MoveSpeed;
		DeltaLocation = Velocity * DeltaTime;

		TransformSnapshot.Location = GetActorLocation() + DeltaLocation;
		TransformSnapshot.Rotation = GetControlRotation();

		DeltaLocation = FMath::VInterpTo(GetActorLocation(), TransformSnapshot.Location, DeltaTime, SpringArmComp->CameraLagSpeed);
		DeltaLocation = DeltaLocation - GetActorLocation();
		NewRot = FMath::RInterpTo(NewRot, TransformSnapshot.Rotation, DeltaTime, SpringArmComp->CameraRotationLagSpeed);
	}
	else
	{
		IsHuman_Debug = 2;
		DeltaLocation = FMath::VInterpTo(GetActorLocation(), TransformSnapshot.Location, DeltaTime, SpringArmComp->CameraLagSpeed);
		DeltaLocation = DeltaLocation - GetActorLocation();
		NewRot = TransformSnapshot.Rotation;
	}

	RootComponent->MoveComponent(DeltaLocation, NewRot.Quaternion(), false);
}

void ACameraPawn::SendTransform_Timer()
{
	// todo: log who, net. isHuman, isServer
	bIsSendingTransformTimer_Debug = true;
	TransformSnapshot.Sequence++;
	Server_SetTransform(TransformSnapshot);
}

void ACameraPawn::Server_SetTransform_Implementation(FTransformSnapshotAAA NewTransform)
{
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
	AddControllerPitchInput(AddRotation.Y);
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


