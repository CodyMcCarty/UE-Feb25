// Copyright Just Wingin It Games

#pragma once

#include "CoreMinimal.h"
#include "ModularPawn.h"
#include "Camera/CameraComponent.h"
#include "CameraPawn.generated.h"

class USpringArmComponent;

/** For sending a time stamp and transform. Useful in replication and roll back */
USTRUCT()
struct FTransformSnapshotAAA
{
	GENERATED_BODY()

	// todo: consider FVector_NetQuantize100. pack struct

	UPROPERTY()
	FVector Location{FVector::ZeroVector};

	UPROPERTY()
	FRotator Rotation{FRotator::ZeroRotator};

	/** Is used to compare out of data packets. We only want the most recent transform. Increment this to compare. */
	UPROPERTY()
	uint32 Sequence{0}; // todo: test this with starting at a high number. should use int64/32/16, pack size?
};

UCLASS()
class AFEB25_API ACameraPawn : public AModularPawn
{
	GENERATED_BODY()

	// todo: update vars for padding. and BP display
	// todo: doc everything.

public:
	ACameraPawn();
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void PostInitializeComponents() override;

protected:
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;
protected:
	void SendTransform_Timer();
	
	UFUNCTION(Server, Unreliable)
	void Server_SetTransform(FTransformSnapshotAAA NewTransform);
	
	UFUNCTION(BlueprintCallable, Category=CamPawn)
	void Move(UPARAM(ref) FVector2D& Direction, float Multiplier = -1.f);

	/** Most Rotation works this way: Pulling down on the mouse=Cam goes into the air. Moving the mouse right, mean you see more to the right. @param AddRotation Normally, GetMouseX and Y */
	UFUNCTION(BlueprintCallable, Category=CamPawn)
	void Rotate(UPARAM(ref) FVector2D& AddRotation, float Multiplier = -1.f);
	
	UFUNCTION(BlueprintCallable, Category=CamPawn)
	void Zoom(float ZoomValue, float Multiplier = -1.f, bool UpdateMoveSpeed = true);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<USpringArmComponent> SpringArmComp; // todo: bp sets springs arms lag, I reset it, then apply it to the SmoothPivotComp.

	UPROPERTY()
	FTimerHandle SendTransform_TimerHandle;

	UPROPERTY(VisibleAnywhere)
	FTransformSnapshotAAA TransformSnapshot;

	/** How often the local player's location is sent to the server in FPS. */
	UPROPERTY(EditDefaultsOnly, meta=(Units="times", ClampMin=1, ClampMax=60, UIMin=10, UIMax=30))
	float SendTransform_TimerFreq{30.f}; // todo: how low can I make this? What are reasonable nums?
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category=Camera)
	float ArmLength;

	/** If true, camera lags behind target arm length to smooth its movement. @see CameraZoomLagSpeed */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category=Lag)
	uint32 bEnableCameraZoomLag : 1; // todo: learn about int as bool.
	
	/** If bEnableCameraRotationLag is true, controls how quickly camera reaches target position. Low values are slower (more lag), high values are faster (less lag), while zero is instant (no lag). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category=Lag, meta=(editcondition = "bEnableCameraZoomLag", ClampMin="0.0", ClampMax="1000.0", UIMin = "0.0", UIMax = "1000.0")) // todo: use reasonable UI values.
	float CameraZoomLagSpeed{500.f};

	/** Speed is adjusted by zoom. This is the speed when zoomed all the way in. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category=Camera)
	float MinMoveSpeed{500.f};

	/** Speed is adjusted by zoom. This is the speed when zoomed all the way out. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category=Camera)
	float MaxMoveSpeed{5000.f};
	
	float MoveSpeed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category=Camera)
	float MinZoom{300.f};

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category=Camera)
	float MaxZoom{7000.f};

	////////// Debug //////////////

	/** todo: for debug, remove. 0=Unknown, 1=human, 2=!human */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category=Debug)
	int32 IsHuman_Debug{0};

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category=Debug)
	bool bIsSendingTransformTimer_Debug{false};
};
