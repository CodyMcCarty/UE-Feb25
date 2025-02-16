// Copyright Just Wingin It Games

#pragma once

#include "CoreMinimal.h"
#include "Components/GameFrameworkComponent.h"
#include "Sand_ActorComp.generated.h"


DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPawnMarqueeStatusChangedSignature, APawn*, NewPawn);

/** This is a catch-all component for actors in the game that share functionality(Characters, Animals, Vehicles, containers, buildings, etc.). Functionality Can be refactored out of this class. */
UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class SANDCORE_API USand_ActorComp : public UGameFrameworkComponent
{
	GENERATED_BODY()

#pragma region Lifecycle
public:
	USand_ActorComp(const FObjectInitializer& ObjectInitializer);
	virtual void InitializeComponent() override;

protected:
	virtual void BeginPlay() override;

public:
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
#pragma endregion Lifecycle
public:
	/** Called when the mouse is marqueed, dragged selected, over this actor. Use ActorOnMarqueeSelected for the owner, this is for other classes like widgets */
	UPROPERTY(BlueprintAssignable)
	FOnPawnMarqueeStatusChangedSignature OnMarqueeSelected;
	/** Event when this actor is Marqueed, drag selected, by the mouse. */
	virtual void NotifyActorMarqueeSelected();
	/** todo, if I'm not using this, remove it. Event when this actor is Marqueed, drag selected, by the mouse. */
	UFUNCTION(BlueprintImplementableEvent, Category=Sand)
	void ReceiveActorMarqueeSelected();

	/** Called when the Marquee, mouse is dragged selected, is no longer over this actor. Use ActorOnMarqueeReleased for the owner, this is for other classes like widgets*/
	UPROPERTY(BlueprintAssignable)
	FOnPawnMarqueeStatusChangedSignature OnMarqueeReleased;
	/** Event when this actor is no longer Marqueed, drag selected, by the mouse. */
	virtual void NotifyActorMarqueeReleased();
	/** Event when this actor is no longer Marqueed, drag selected, by the mouse. */
	UFUNCTION(BlueprintImplementableEvent, meta=(DisplayName = "ActorOnMarqueeReleased"))
	void ReceiveActorMarqueeReleased();

	/** todo, can I override this in BP_Person? By default, only the pawns in the player's faction can be MarqueeSelected. Override to change */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, meta=(ExpandBoolAsExecs=ReturnValue))
	bool CanBeMarqueeSelected();
	virtual bool CanBeMarqueeSelected_Implementation();

	/** Takes a new Selfie and updates the `Selfie` field. Location and Rotation are generally the ActorEyesViewPoint()  */
	UFUNCTION(BlueprintCallable, meta=(Keywords="Get Selfie", ReturnDisplayName="NewSelfie")) // todo make the scene cap class a field
	UTexture2D* GetNewSelfie(const FVector SubjectLocation, const FRotator SubjectRotation, const float OffsetDistance = 85.f, const float Brightness = 100.f);
	
	/** Name was already taken. A word or combination of words by which a person or thing is regularly known such as John Smith, table, or AK-47. defaults to class name without prefix. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FText NameAppellation;

	/** Can be generated at runtime. see... todo bool, bShouldTakeDynamicSelfie, hides (dropdown options flags). see NameAFunction? waiting on refactor of TakeSelfie() */
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UTexture2D> Selfie{};

	/** todo doc */
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TObjectPtr<UTextureRenderTarget2D> TextureRenderTarget;

	/** todo remove this once have faction system. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bShouldJoinPlayerFaction{false};

#pragma region NutsAndBolts

public:
	UFUNCTION(BlueprintPure)
	static USand_ActorComp* GetSandActorComp(AActor* FromActor);

	UFUNCTION(BlueprintCallable, meta=(ExpandBoolAsExecs=ReturnValue))
	static bool GetSandActorCompIsValid(USand_ActorComp*& AsSandActorComp, AActor* FromActor);

	/** Gets the Actor that owns the component, this will always be valid during gameplay but can return null in the editor */
	template <class T>
	T* GetOwnerChecked() const
	{
		static_assert(TPointerIsConvertibleFromTo<T, AActor>::Value, "'T' template parameter to GetOwnerActor must be derived from AActor");
		return CastChecked<T>(GetOwner());
	}

#pragma endregion NutsAndBolts
};

// CamPawn.Decal.tick[], DecalSize
// BPC_Actor_Sand RT
// todo. remove the requirement for the interface?
