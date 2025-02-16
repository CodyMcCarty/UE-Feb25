// Copyright Just Wingin It Games


#include "Player/Sand_CamPawn.h"

#include "GameFramework/SpringArmComponent.h"
#include "Net/UnrealNetwork.h"
#include "Player/Sand_PController.h"

#pragma region Lifecycle
ASand_CamPawn::ASand_CamPawn()
{
	PrimaryActorTick.bCanEverTick = true;
	SetReplicateMovement(false); //~ Using Custom Movement Replication. See TransformSnapshotFromLocalPlayer.

	RootComponent = CreateDefaultSubobject<USceneComponent>("Root Comp");

	SpringArmComp = CreateDefaultSubobject<USpringArmComponent>("Spring Arm Comp");
	SpringArmComp->SetupAttachment(RootComponent);
	SpringArmComp->bDoCollisionTest = false;
	SpringArmComp->bEnableCameraLag = true;
	SpringArmComp->bEnableCameraRotationLag = true;
	SpringArmComp->TargetArmLength = 800;
	TargetArmLengthDesired = SpringArmComp->TargetArmLength;
	MoveSpeed = FMath::Lerp(MinMoveSpeed, MaxMoveSpeed, GetTargetArmLengthDesiredNormalized());
}


void ASand_CamPawn::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(ASand_CamPawn, TransformSnapshotFromLocalPlayer);
}

void ASand_CamPawn::BeginPlay()
{
	Super::BeginPlay();
	AddControllerPitchInput(20.f); //~ raise the camera some at the start.

	SetTransformSnapshotFromLocalPlayerIncrement(GetActorLocation(), GetActorRotation());
	if (!HasAuthority() && IsLocallyControlledByPlayer())
	{
		//~ All Clients not playing on the server will periodically send the transform to the Server for replication.
		GetWorldTimerManager().SetTimer(TransformSnapshotFromLocalPlayer_TimerHandle, this, &ThisClass::SendTransformSnapshotFromLocalPlayer_Timer, TransformSnapshotFromLocalPlayer_TimerRate, true);
	}
}

void ASand_CamPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	FVector DeltaLocation(FVector::ZeroVector);
	FRotator NewRot{FRotator::ZeroRotator};

	if (IsLocallyControlledByPlayer())
	{
		SpringArmComp->TargetArmLength = FMath::FInterpTo(SpringArmComp->TargetArmLength, TargetArmLengthDesired, DeltaTime, CameraZoomLagSpeed);

		const FVector InputVector = ConsumeMovementInputVector().GetSafeNormal();
		const FVector Velocity = InputVector * MoveSpeed;
		DeltaLocation = Velocity * DeltaTime;

		NewRot = GetControlRotation();
		RootComponent->MoveComponent(DeltaLocation, NewRot.Quaternion(), false);

		SetTransformSnapshotFromLocalPlayerIncrement(GetActorLocation(), NewRot);
	}
	else
	{
		DeltaLocation = FMath::VInterpTo(GetActorLocation(), TransformSnapshotFromLocalPlayer.Location, DeltaTime, UE_EULERS_NUMBER);
		DeltaLocation = DeltaLocation - GetActorLocation();
		NewRot = TransformSnapshotFromLocalPlayer.Rotation;
	}

	RootComponent->MoveComponent(DeltaLocation, NewRot.Quaternion(), false);
}
#pragma endregion Lifecycle


void ASand_CamPawn::SendTransformSnapshotFromLocalPlayer_Timer()
{
	if (!HasAuthority() && IsLocallyControlledByPlayer())
	{
		Server_SetTransformSnapshotFromLocalPlayer(TransformSnapshotFromLocalPlayer);
	}
}

void ASand_CamPawn::Move(FVector2D& Direction, const float Multiplier)
{
	Direction = Direction.GetSafeNormal() * Multiplier;
	const FRotator YawRotation(0, GetControlRotation().Yaw, 0);
	const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);
	AddMovementInput(ForwardDirection, Direction.X);
	AddMovementInput(RightDirection, Direction.Y);
}

void ASand_CamPawn::Rotate(FVector2D& Value, const float Multiplier)
{
	// Value = Value.GetSafeNormal() * Multiplier;
	Value *= Multiplier;
	AddControllerYawInput(Value.X);
	AddControllerPitchInput(Value.Y);
}

void ASand_CamPawn::Zoom(float& ZoomValue, float Multiplier)
{
	ZoomValue = FMath::Clamp(ZoomValue, -1.f, 1.f) * Multiplier;
	float ZoomSpeed = SpringArmComp->TargetArmLength / UE_GOLDEN_RATIO;
	ZoomSpeed = FMath::Max(ZoomSpeed, 50.f);
	TargetArmLengthDesired += ZoomSpeed * ZoomValue;
	TargetArmLengthDesired = FMath::Clamp(TargetArmLengthDesired, MinZoom, MaxZoom);

	MoveSpeed = FMath::Lerp(MinMoveSpeed, MaxMoveSpeed, GetTargetArmLengthDesiredNormalized());
}

void ASand_CamPawn::HideMouseAndStorePos()
{
	APlayerController* PC = GetController<APlayerController>();
	PC->GetMousePosition(PrevMousePos.X, PrevMousePos.Y);
	PC->SetShowMouseCursor(false);
	PC->SetInputMode(FInputModeGameOnly());
}

void ASand_CamPawn::RestoreMousePos()
{
	ASand_PController* PC = GetController<ASand_PController>();
	PC->SetShowMouseCursor(true);
	PC->SetMouseLocation(PrevMousePos.X, PrevMousePos.Y);
	PC->SetInputModeToDefault();
}

void ASand_CamPawn::Server_SetTransformSnapshotFromLocalPlayer_Implementation(const FTransformSnapshot& NewTransformSnapshot)
{
	if (NewTransformSnapshot.Sequence > TransformSnapshotFromLocalPlayer.Sequence)
	{
		TransformSnapshotFromLocalPlayer = NewTransformSnapshot;
	}
}

void ASand_CamPawn::OnRep_TransformSnapshotFromLocalPlayer(const FTransformSnapshot& PrevTransformSnapshot)
{
	if (PrevTransformSnapshot.Sequence > TransformSnapshotFromLocalPlayer.Sequence)
	{
		TransformSnapshotFromLocalPlayer = PrevTransformSnapshot;
	}
}

#pragma region NutsAndBolts
bool ASand_CamPawn::IsLocallyControlledByPlayer() const
{
	return (Controller && Controller->IsLocalPlayerController());
}

bool ASand_CamPawn::GetPCIsValid(ASand_PController*& AsPC) const
{
	AsPC = Controller ? Cast<ASand_PController>(GetController()) : nullptr;
	return IsValid(AsPC);
}

void ASand_CamPawn::GetLocationsUseful(FVector& OutPrevArmDesiredLoc, FVector& OutPrevArmOrigin, FRotator& OutPrevArmDesiredRot) const
{
	OutPrevArmDesiredLoc = SpringArmComp->PreviousDesiredLoc;
	OutPrevArmOrigin = SpringArmComp->PreviousArmOrigin; //~ PreviousArmOrigin is where the cam is going on the ground. also see moveComp.
	OutPrevArmDesiredRot = SpringArmComp->PreviousDesiredRot;
	//~ todo GetUnfixedCameraPosition() is the screen or viewport Loc
	// SpringArmComp->SocketOffset;
	// SpringArmComp->TargetOffset;
}

void ASand_CamPawn::SetTransformSnapshotFromLocalPlayerIncrement(const FVector& InLocation, const FRotator& InRotation)
{
	TransformSnapshotFromLocalPlayer = FTransformSnapshot(InLocation, InRotation, TransformSnapshotFromLocalPlayer.Sequence + UE_KINDA_SMALL_NUMBER);
}

float ASand_CamPawn::GetTargetArmLengthDesiredNormalized() const
{
	return (TargetArmLengthDesired - MinZoom) / (MaxZoom - MinZoom);
}
#pragma endregion NutsAndBolts
