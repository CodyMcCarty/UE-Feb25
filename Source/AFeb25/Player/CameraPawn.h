// Copyright Just Wingin It Games

#pragma once

#include "CoreMinimal.h"
#include "ModularPawn.h"
#include "CameraPawn.generated.h"

class UInputAction;
class UInputMappingContext;
class USpringArmComponent;

USTRUCT(BlueprintType)
struct FCamPawnBlueprintConfig
{
	GENERATED_BODY()

	/** If supplied, will be added with 0 priority. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category=Camera)
	TObjectPtr<UInputMappingContext> DefaultInputMapping; // todo: make TSoftObjectPtr?

	/** The channel used to set the height. Should check against the ground so we don't fall through */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TEnumAsByte<ECollisionChannel> TerrainHeightTrace{ECC_Visibility}; // todo: test what happens if there's no floor.

	/** If bEnableCameraZoomLag is true, controls how quickly camera reaches target position. Low values are slower (more lag), high values are faster (less lag), while zero is instant (no lag). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category=Lag, meta=(ClampMin="0", UIMin = "0", UIMax = "10")) // todo: use reasonable UI values.
	float CameraZoomLagSpeed{3.f};

	/** Speed is adjusted by zoom. This is the speed when zoomed all the way in. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category=Camera)
	float MinMoveSpeed{500.f};

	/** Speed is adjusted by zoom. This is the speed when zoomed all the way out. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category=Camera)
	float MaxMoveSpeed{5000.f};

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category=Camera) // todo: units
	float MinZoom{300.f};

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category=Camera)
	float MaxZoom{7000.f};
	
	/** How often the client player's location is sent to the server in FPS. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta=(Units="times", ClampMin=0.1f, ClampMax=60.f, UIMin=5.f, UIMax=30.f))
	float SendTransform_TimerFreq{5.f}; // todo: how low can I make this? What are reasonable nums? Make a setter to change durring play.

	/** How often the locally controlled pawn's height is updated in FPS. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category=Camera, meta=(Units="times", ClampMin=0.1f, ClampMax=60.f, UIMin=10.f, UIMax=30.f))
	float TraceForCameraHeight_TimerFreq{10.f};

};

// todo: add config bitflags. meta=(editcondition = "bEnableCameraZoomLag"

/** For sending a time stamp and transform. Useful in replication and roll back */
USTRUCT(BlueprintType)
struct FTransformSnapshot
{
	GENERATED_BODY()

	// todo: consider FVector_NetQuantize100. pack struct

	UPROPERTY(VisibleAnywhere)
	FVector Location{FVector::ZeroVector};

	UPROPERTY(VisibleAnywhere)
	double Yaw{0};

	/** Is used to compare out of data packets. We only want the most recent transform. Increment this to compare. */
	UPROPERTY(VisibleAnywhere)
	uint32 Sequence{0}; // todo: test this with starting at a high number. should use int64/32/16, pack size?
};

/** todo doc class */
UCLASS(meta=(PrioritizeCategories="CamPawn"))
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

	/** @param UpdateMoveSpeed true=As you zoom out, the MoveSpeed increases and vice versa. */
	UFUNCTION(BlueprintCallable, Category=CamPawn)
	void Zoom(float ZoomValue, float Multiplier = -1.f, bool UpdateMoveSpeed = true);

	/** Most Rotation works this way: Pulling down on the mouse=Cam goes into the air. Moving the mouse right, mean you see more to the right. @param AddRotation Normally, GetMouseX and Y */
	UFUNCTION(BlueprintCallable, Category=CamPawn)
	void Rotate(UPARAM(ref) FVector2D& AddRotation, float Multiplier = -1.f);
	
	/** Shows the mouse and sets the input mode to APController::SetInputModeToDefault(). @see HideMouseAndStorePos(). */
	UFUNCTION(BlueprintCallable, Category=CamPawn, meta=(Keywords="Set Input Mode"))
	void SetInputModeDefaultAndRestoreMousePos(); // RestoreMousePos EnableCursorMode RestoreCursor

	// TODO: test this out with the BPFL.
	UFUNCTION(BlueprintCallable, Category=CamPawn, meta=(Keywords="Set Input Mode")) // todo: move these to BPFL
	void SetInputModeCaptureMouse(); // HideMouseAndStorePos DisableCursorMode

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category=CamPawn, meta=(DisplayName="Camera Pawn Config", DisplayPriority=1))
	FCamPawnBlueprintConfig BPConfig;
	
	UPROPERTY(VisibleAnywhere, Category="Default|CamPawn|Info", ReplicatedUsing=OnRep_TransformSnapshot)
	FTransformSnapshot TransformSnapshot;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<USpringArmComponent> SpringArmComp;
	
	FTimerHandle SendTransform_TimerHandle;
	FTimerHandle TraceForCameraHeight_TimerHandle;
	
	/** Zoom. The length of the SpringArm after interpolation. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="CamPawn|Info")
	float TargetArmLength;
	
	/** This value is calculated. based on Zoom, Min&MaxZoom, and Min&MaxMoveSpeed. Zoomed out goes faster. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="CamPawn|Info")
	float MoveSpeed{800.f};

	// todo: remove temp debug code
#pragma region TempDebug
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
#pragma endregion TempDebug

private:
	FIntPoint TempMousePos; // todo: do I need this and the accomping functions?

public:
	UFUNCTION(CallInEditor, BlueprintCallable, Category="CamPawn")
	static void ToggleDebugCamPawns();
};
