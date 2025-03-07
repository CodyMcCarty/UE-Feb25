// Copyright Just Wingin It Games

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "WindowWidget.generated.h"

class UCommonBorder;
class UCanvasPanelSlot;

/**
 * Acts like a window similar to an operating system, that can be draged around.
 * Hierarchy expectation: CanvasPanel -> Root_CommonBorder -> panels? -> TitleBar_CommonBorder -> panels?, Text?, buttons? ... NamedSlot
 */
UCLASS()
class AFEB25_API UWindowWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UWindowWidget(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	/** Like FPS, but for how frequently the window's Position is updated while dragging it around(It doesn't need to update 120 times a second) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Default", meta=(UIMin=5, UIMax=60, ClampMin=1, ClampMax=120, Units="times"))
	float WindowDragUpdateFrequency{10.f};

protected:
	virtual void NativeConstruct() override;
	virtual FReply NativeOnMouseButtonUp(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;

	UFUNCTION()
	FEventReply TitleBarCommonBorderOnMouseButtonDown(FGeometry MyGeometry, const FPointerEvent& MouseEvent);

	void DragWindow_Timer();

	// FKey LeftMouseButton;
	FVector2D DragOffset{FVector2D::ZeroVector};
	FTimerHandle DragWindow_TimerHandle;

	UPROPERTY()
	UCanvasPanelSlot* CanvasSlot;

	UPROPERTY(BlueprintReadOnly, meta=(BindWidget))
	UCommonBorder* Root_CommonBorder;

	UPROPERTY(BlueprintReadOnly, meta=(BindWidget))
	UCommonBorder* TitleBar_CommonBorder;
};
