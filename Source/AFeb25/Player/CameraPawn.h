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
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category=UserOptions)
	TObjectPtr<UInputMappingContext> DefaultInputMapping;

	/** Controls how quickly camera reaches target position. Low values are slower (more lag), high values are faster (less lag), while zero is instant (no lag). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category=UserOptions, meta=(ClampMin="0", UIMin = "0", UIMax = "10"))
	float CameraZoomLagSpeed{5.f};

	/** Speed is adjusted by zoom. This is the speed when zoomed all the way in. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category=UserOptions, meta=(ClampMin="50", UIMin = "200", UIMax = "4000", Units="cm/s"))
	float MinMoveSpeed{1100.f};

	/** Speed is adjusted by zoom. This is the speed when zoomed all the way out. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category=UserOptions, meta=(ClampMin="50", UIMin = "1000", UIMax = "30000", Units="cm/s"))
	float MaxMoveSpeed{15000.f};

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category=UserOptions, meta=(ClampMin="50", UIMin = "50", UIMax = "500", Units="cm"))
	float MinZoom{200.f};

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category=UserOptions, meta=(ClampMin="50", UIMin = "1000", UIMax = "15000", Units="cm"))
	float MaxZoom{5000.f};

	/** Used to make non-human pawns move more smoothly. Lower values are slower. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category=UserOptions, AdvancedDisplay, meta=(ClampMin=0.01f, UIMin=0.01f, UIMax=2.f, Units="times"))
	float ProxyCameraLagSpeedMultiplier{0.33f};

	/** How often the client player's location is sent to the server in FPS. Lower for better performance. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category=UserOptions, AdvancedDisplay, meta=(ClampMin=0.1f, ClampMax=60.f, UIMin=1.f, UIMax=30.f, Units="times"))
	float SendTransform_TimerFreq{3.f};

	/** How often the locally controlled pawn's height is updated in FPS. Lower for better performance. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category=UserOptions, AdvancedDisplay, meta=(ClampMin=0.1f, ClampMax=60.f, UIMin=1.f, UIMax=30.f, Units="times"))
	float TraceForCameraHeight_TimerFreq{5.f};

	/** The channel used to set the height. Should check against the ground or building floors so we don't fall through */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category=UserOptions)
	TEnumAsByte<ECollisionChannel> TerrainHeightTraceChannel{ECC_Visibility};
};

/** For sending a time stamp and transform. Useful in replication and roll back */
USTRUCT(BlueprintType)
struct FTransformSnapshot
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere)
	FVector_NetQuantize100 Location{FVector::ZeroVector};

	UPROPERTY(VisibleAnywhere)
	float Yaw{0};

	/** Is used to compare out of data packets. We only want the most recent transform. Increment this before sending. */
	UPROPERTY(VisibleAnywhere)
	uint32 Sequence{0}; //~uint32=this is like 3 years of 24hr days of gameplay. uint16=20minutes
};

/** Is an RTS style Camera pawn. */
UCLASS()
class AFEB25_API ACameraPawn : public AModularPawn
{
	GENERATED_BODY()

public:
	ACameraPawn();
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void PostInitializeComponents() override;
	virtual void NotifyControllerChanged() override;
	virtual void PossessedBy(AController* NewController) override;
	virtual void OnRep_Controller() override;
	virtual void OnRep_PlayerState() override;
	virtual void OnPlayerStateChanged(APlayerState* NewPlayerState, APlayerState* OldPlayerState) override;

protected:
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	virtual void BeginPlay() override;

	UFUNCTION(BlueprintImplementableEvent, Category=CamPawn, meta=(Keywords="Player State"))
	void BP_PStateChanged(APlayerState* NewPlayerState, APlayerState* OldPlayerState);

public:
	virtual void Tick(float DeltaTime) override;

protected:
	// todo: frame pacing with just timers, use thread?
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

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category=UserOptions, meta=(ShowOnlyInnerProperties, DisplayName="Camera Pawn Config"))
	FCamPawnBlueprintConfig BPConfig;

	UPROPERTY(VisibleAnywhere, Category=Info, ReplicatedUsing=OnRep_TransformSnapshot)
	FTransformSnapshot TransformSnapshot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components|Native")
	TObjectPtr<USpringArmComponent> SpringArmComp;

	FTimerHandle SendTransform_TimerHandle;
	FTimerHandle TraceForCameraHeight_TimerHandle;

	/** Zoom. The length of the SpringArm after interpolation. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category=Info)
	float TargetArmLength;

	/** This value is calculated. based on Zoom, Min&MaxZoom, and Min&MaxMoveSpeed. Zoomed out goes faster. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category=Info)
	float MoveSpeed{800.f};

	// todo: remove temp debug code
#pragma region TempDebug
	/** true for Humans only */
	UPROPERTY(VisibleAnywhere, Category="Info|Debug")
	bool bDebug_IsTracingForCameraHeight{false};

	/** true for Humans only */
	UPROPERTY(VisibleAnywhere, Category="Info|Debug")
	bool bDebug_IsRunningPlayerTickLogic{false};

	/** true for Human Clients only */
	UPROPERTY(VisibleAnywhere, Category="Info|Debug")
	bool bDebug_IsSendingTransformTimer{false};

	/** true for Human Client only */
	UPROPERTY(VisibleAnywhere, Category="Info|Debug")
	bool bDebug_IsRunningClientOnlyPlayerTickLogic{false};

	/** true for server only & !Human */
	UPROPERTY(VisibleAnywhere, Category="Info|Debug")
	bool bDebug_IsServer_SetTrans{false};

	/** true for client Only & !Human. */
	UPROPERTY(VisibleAnywhere, Category="Info|Debug")
	bool bDebug_IsOnRep_Trans{false};

	/** true for !Human only. */
	UPROPERTY(VisibleAnywhere, Category="Info|Debug")
	bool bDebug_IsRunningNonPlayerTickLogic{false};
#pragma endregion TempDebug

public:
	UFUNCTION(CallInEditor, BlueprintCallable, Category="UserOptionsFunctions")
	static void ToggleDebugCamPawns();

	/** Gets the Player Controller associated with this pawn */
	UFUNCTION(BlueprintCallable, Category=Pawn, meta=(Keywords="Player Controller PC"))
	APlayerController* GetOwningPlayerController() const;
};
