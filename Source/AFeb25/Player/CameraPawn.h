// Copyright Just Wingin It Games

#pragma once

#include "CoreMinimal.h"
#include "ModularPawn.h"
#include "Camera/CameraComponent.h"
#include "CameraPawn.generated.h"

class UInputAction;
class UInputMappingContext;
class USpringArmComponent;

UENUM(BlueprintType)
enum class ERotationAction : uint8
{
	Started,
	Triggered,
	CanceledAndCompleted
};

/** For sending a time stamp and transform. Useful in replication and roll back */
USTRUCT(BlueprintType)
struct FTransformSnapshot
{
	GENERATED_BODY()

	// todo: consider FVector_NetQuantize100. pack struct

	UPROPERTY()
	FVector Location{FVector::ZeroVector};

	UPROPERTY()
	double Yaw{0};
	// FRotator Rotation{FRotator::ZeroRotator};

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
	virtual void NotifyControllerChanged() override;
	virtual void PossessedBy(AController* NewController) override;
	virtual void OnRep_Controller() override;

protected:
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;
protected:
	void TraceForCameraHeight_Timer();
	void SendTransform_Timer();
	
	UFUNCTION(Server, Unreliable)
	void Server_SetTransform(FTransformSnapshot NewTransform);

	UFUNCTION()
	void OnRep_TransformSnapshot(const FTransformSnapshot& PrevTransform);
	
	UFUNCTION(BlueprintCallable, Category=CamPawn)
	void Move(UPARAM(ref) FVector2D& Direction, float Multiplier = -1.f);

	/** @param UpdateMoveSpeed true=As you zoom out, the speed increases and vice versa. */
	UFUNCTION(BlueprintCallable, Category=CamPawn)
	void Zoom(float ZoomValue, float Multiplier = -1.f, bool UpdateMoveSpeed = true);
	
	/** Most Rotation works this way: Pulling down on the mouse=Cam goes into the air. Moving the mouse right, mean you see more to the right. @param AddRotation Normally, GetMouseX and Y */
	UFUNCTION(BlueprintCallable, Category=CamPawn)
	void Rotate(UPARAM(ref) FVector2D& AddRotation, float Multiplier = -1.f);

	UFUNCTION(BlueprintCallable, Category=CamPawn)
	void SetInputModeDefaultAndRestoreMousePos();

	UFUNCTION(BlueprintCallable, Category=CamPawn)
	void SetInputModeCaptureMouse();

	UPROPERTY(EditDefaultsOnly, Category=Camera)
	TObjectPtr<UInputMappingContext> DefaultInputMapping;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<USpringArmComponent> SpringArmComp; 

	UPROPERTY()
	FTimerHandle SendTransform_TimerHandle;

	UPROPERTY(VisibleAnywhere, ReplicatedUsing=OnRep_TransformSnapshot)
	FTransformSnapshot TransformSnapshot;

	/** How often the client player's location is sent to the server in FPS. */
	UPROPERTY(EditDefaultsOnly, meta=(Units="times", ClampMin=0.1f, ClampMax=60.f, UIMin=10.f, UIMax=30.f))
	float SendTransform_TimerFreq{30.f}; // todo: how low can I make this? What are reasonable nums? Make a setter to change durring play.

	/** The length of the SpringArm after interpolation. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category=Camera)
	float TargetArmLength;
	
	/** If bEnableCameraRotationLag is true, controls how quickly camera reaches target position. Low values are slower (more lag), high values are faster (less lag), while zero is instant (no lag). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category=Lag, meta=(editcondition = "bEnableCameraZoomLag", ClampMin="0", UIMin = "0", UIMax = "50")) // todo: use reasonable UI values.
	float CameraZoomLagSpeed{3.f};

	/** Speed is adjusted by zoom. This is the speed when zoomed all the way in. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category=Camera)
	float MinMoveSpeed{500.f};

	/** Speed is adjusted by zoom. This is the speed when zoomed all the way out. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category=Camera)
	float MaxMoveSpeed{5000.f};

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category=Debug) // todo: change category
	float MoveSpeed{800.f};

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category=Camera) // todo: units
	float MinZoom{300.f};

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category=Camera)
	float MaxZoom{7000.f};

	// FVector Velocity{FVector::ZeroVector};

	UPROPERTY() // todo does TimerHandle need UPROPERTY()?
	FTimerHandle TraceForCameraHeight_TimerHandle;

	/** How often the locally controlled pawn's height is updated in FPS. */
	UPROPERTY(EditDefaultsOnly, Category=Camera, meta=(Units="times", ClampMin=0.1f, ClampMax=60.f, UIMin=10.f, UIMax=30.f))
	float TraceForCameraHeight_TimerFreq{30.f};

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category=Camera)
	bool bDebugCamPawn{false};





	/** true for Humans only */
	UPROPERTY(VisibleAnywhere, Category=Debug)
	bool bDebug_IsTracingForCameraHeight{false};
	
	/** true for Humans only */
	UPROPERTY(VisibleAnywhere, Category=Debug)
	bool bDebug_IsRunningPlayerTickLogic{false};

	/** true for Human Clients only */
	UPROPERTY(VisibleAnywhere, Category=Debug)
	bool bDebug_IsSendingTransformTimer{false};
	
	/** true for Human Client only */
	UPROPERTY(VisibleAnywhere, Category=Debug)
	bool bDebug_IsRunningClientOnlyPlayerTickLogic{false};
	
	/** true for server only & !Human */
	UPROPERTY(VisibleAnywhere, Category=Debug)
	bool bDebug_IsServer_SetTrans{false};
	
	/** true for client Only & !Human. */
	UPROPERTY(VisibleAnywhere, Category=Debug)
	bool bDebug_IsOnRep_Trans{false};
	
	/** true for !Human only. */
	UPROPERTY(VisibleAnywhere, Category=Debug)
	bool bDebug_IsRunningNonPlayerTickLogic{false};

private:
	
	FVector2D MousePos;

public:
	static void ToggleDebugCamPawns();
};
