// Copyright Just Wingin It Games

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "Sand_Hud.generated.h"

UENUM(BlueprintType)
enum class EMarqueeState : uint8
{
	InitStarted,
	DrawingTriggeredOnGoing,
	Stop
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnPawnMarqueeStatusSignature, APawn*, MarqueePawn, bool, bIsSelected);

/**
 * todo doc
 * Manages MarqueePawns, the selected pawns the player moves around.
 * Updates the PC->ClickedActor.
 */
UCLASS()
class SANDCORE_API ASand_Hud : public AHUD
{
	GENERATED_BODY()
#pragma region Lifecycle

public:
	ASand_Hud();

protected:
	virtual void BeginPlay() override;

public:
	virtual void DrawHUD() override;
#pragma endregion Lifecycle

public:
	/** Called to box select actors. Typically, this would be called when the player presses the left mouse button. */
	UFUNCTION(BlueprintCallable, Category=SandHud, meta=(Keywords="box select click add"))
	void DrawMarquee(EMarqueeState MarqueeState);

protected:
	void DrawMarquee_Impl();

	/** The Pawns under the Marquee box selection or selected in general. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Getter)
	TArray<APawn*> MarqueePawns{};

public:
	/** Call this to add a pawn to MarqueePawns such as when clicking the actor in game or their portrait in a widget. If the ctrl key isn't down, then `MarqueePawns` will be reset. Can also set the PController's clicked actor*/
	UFUNCTION(BlueprintCallable, Category=SandHud, meta=(Keywords="Add Pawn Marquee"))
	void MarqueePawnsAddAndNotify(APawn* MarqueePawn, const bool bSetPCsClickedActor = true);

	/** Called when a Pawn is added or removed from MarqueePawns. Useful in widgets */
	UPROPERTY(BlueprintAssignable, Category=SandHud, meta=(Keywords="On Marquee Pawn Selected"))
	FOnPawnMarqueeStatusSignature OnPawnMarqueeStatusChanged;

protected:
	void MarqueePawnsAddAndNotify_Impl(APawn* MarqueePawn);
	/** Removes by index if provided, or finds the pawn. @param Index will search for MarqueePawn if it's INDEX_NONE. if you have the index pass it in. */
	void MarqueePawnsRemoveAndNotify_Impl(APawn* MarqueePawn, int32 Index = INDEX_NONE);
	void MarqueePawnsClearAndNotify();
	void MarqueePawnsSort();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FLinearColor MarqueeColor = FLinearColor::Blue.CopyWithNewOpacity(0.2f);

#pragma region NutsAndBolts

public:
	TArray<APawn*> GetMarqueePawns() const { return MarqueePawns; }

	/** Returns the PlayerController for this HUD's player. */
	template <class T>
	T* GetOwningPC() const
	{
		static_assert(TPointerIsConvertibleFromTo<T, APlayerController>::Value, "'T' template parameter to GetOwningPC must be derived from APlayerController");
		return Cast<T>(GetOwningPlayerController());
	}

	/** Returns the PlayerController for this HUD's player. */
	template <class T>
	T* GetOwningPCChecked() const
	{
		static_assert(TPointerIsConvertibleFromTo<T, APlayerController>::Value, "'T' template parameter to GetOwningPC must be derived from APlayerController");
		return CastChecked<T>(GetOwningPlayerController());
	}

protected:
	bool IsCtrlKeyDown() const;
	FVector2D StartMousePos;
	FVector2D CurrMousePos;
	bool bShouldDrawMarquee{false};
#pragma endregion NutsAndBolts
};
