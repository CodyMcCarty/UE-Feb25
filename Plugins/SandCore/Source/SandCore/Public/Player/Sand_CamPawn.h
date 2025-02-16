// Copyright Just Wingin It Games

#pragma once

#include "CoreMinimal.h"
#include "ModularPawn.h"

#include "Sand_CamPawn.generated.h"

class ASand_PController;
class USpringArmComponent;

/** For sending a time stamp and transform. Useful in replication and roll back */
USTRUCT()
struct FTransformSnapshot
{
	GENERATED_BODY()

	UPROPERTY()
	FVector Location{FVector::ZeroVector};

	UPROPERTY()
	FRotator Rotation{FRotator::ZeroRotator};

	/** Is used to compare out of data packets. We only want the most recent transform. Increment this to compare. */
	UPROPERTY()
	float Sequence{UE_SMALL_NUMBER};
};

/**
 * The default starting pawn that is a camera (for RTS and top-down Squad-base RPGs).
 * Has "Client Authoritative" replicated movement is smooth even on poor connection for all clients.
 */
UCLASS()
class SANDCORE_API ASand_CamPawn : public AModularPawn
{
	GENERATED_BODY()
#pragma region Lifecycle

public:
	ASand_CamPawn();
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;

	/** Client Players make a TransformSnapshot and Server RPC it. timer instead of tick */
	void SendTransformSnapshotFromLocalPlayer_Timer();
#pragma endregion Lifecycle

protected:
	UFUNCTION(BlueprintCallable, Category=CamPawn)
	void Move(UPARAM(ref) FVector2D& Direction, const float Multiplier = -1.f);

	/** Most Rotation works this way: Pulling down on the mouse=Cam goes into the air. Moving the mouse right, mean you see more to the right. @param Value Normally, GetMouseX and Y */
	UFUNCTION(BlueprintCallable, Category=CamPawn)
	void Rotate(UPARAM(ref) FVector2D& Value, const float Multiplier = -1.f);

	UFUNCTION(BlueprintCallable, Category=CamPawn)
	void Zoom(UPARAM(ref) float& ZoomValue, float Multiplier = -1.f);

	/** Most of the time the mouse is used in game, but may need to be hidden/restored at times. For example during rotation. @see RestoreMousePos(). */
	UFUNCTION(BlueprintCallable, Category=Input, meta=(Keywords="Input Mode"))
	void HideMouseAndStorePos();

	/** Shows the mouse and sets the input mode to ASand_PController::SetInputModeToDefault(). @see HideMouseAndStorePos(). */
	UFUNCTION(BlueprintCallable, Category=Input, meta=(Keywords="Input Mode"))
	void RestoreMousePos();

	UFUNCTION(Server, Unreliable)
	void Server_SetTransformSnapshotFromLocalPlayer(const FTransformSnapshot& NewTransformSnapshot);

	UFUNCTION()
	void OnRep_TransformSnapshotFromLocalPlayer(const FTransformSnapshot& PrevTransformSnapshot);

	/** The Locally controlled pawn sends its location everyone else on the network. todo look into handles to reduce size. */
	UPROPERTY(ReplicatedUsing=OnRep_TransformSnapshotFromLocalPlayer)
	FTransformSnapshot TransformSnapshotFromLocalPlayer;

	FTimerHandle TransformSnapshotFromLocalPlayer_TimerHandle;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	TObjectPtr<USpringArmComponent> SpringArmComp;

	/** How often the client will update the server of its location. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(Units="s"))
	float TransformSnapshotFromLocalPlayer_TimerRate{0.5f};

	/** Speed is adjusted by zoom. This is the speed when zoomed all the way in. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MinMoveSpeed{500.f};

	/** Speed is adjusted by zoom. This is the speed when zoomed all the way out. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MaxMoveSpeed{5000.f};

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MinZoom{300.f};

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float MaxZoom{7000.f};

	/** Controls how quickly camera reaches target spring arm length. Low values are slower (more lag), high values are faster (less lag), while zero is instant (no lag). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category=Lag, meta=(ClampMin="0.0", ClampMax="1000.0", UIMin = "0.0", UIMax = "50.0"))
	float CameraZoomLagSpeed{3.f};


#pragma region NutsAndBolts

public:
	/** Returns whether the owning Controller is a locally controlled PlayerController. */
	UFUNCTION(BlueprintCallable, BlueprintPure=false, Category=Pawn, meta=(ExpandBoolAsExecs="ReturnValue")) // , meta=(ExpandBoolAsExecs)
	bool IsLocallyControlledByPlayer() const;

	UFUNCTION(BlueprintCallable, BlueprintPure=false, Category=Pawn, DisplayName="Get Owning PC IsValid", meta=(ExpandBoolAsExecs="ReturnValue", Keywords="Player Controller"))
	bool GetPCIsValid(ASand_PController*& AsPC) const;

	/**
	 * Useful locations. Can be used to set the location of a decal or other object
	 * @param OutPrevArmDesiredLoc	The location the player perceives the root of the spring arm before lag. Can be used to update the location of a decal
	 * @param OutPrevArmOrigin	is where the cam is going on the ground with lag
	 * @param OutPrevArmDesiredRot	Rotation todo doc
	 */
	UFUNCTION(BlueprintCallable, Category=Transformation, meta=(Keywords="Actor"))
	void GetLocationsUseful(FVector& OutPrevArmDesiredLoc, FVector& OutPrevArmOrigin, FRotator& OutPrevArmDesiredRot) const;

protected:
	void SetTransformSnapshotFromLocalPlayerIncrement(const FVector& InLocation, const FRotator& InRotation);
	float GetTargetArmLengthDesiredNormalized() const;
	FVector2D PrevMousePos;
	float TargetArmLengthDesired;
	float MoveSpeed;
#pragma endregion NutsAndBolts
};
