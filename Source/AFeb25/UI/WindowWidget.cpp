// Copyright Just Wingin It Games


#include "WindowWidget.h"

#include "CommonBorder.h"
#include "Components/CanvasPanelSlot.h"
#include "Slate/SGameLayerManager.h"

UWindowWidget::UWindowWidget(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	// LeftMouseButton = FKey(FName("LeftMouseButton"));

	SetIsFocusable(true);
}

void UWindowWidget::NativeConstruct()
{
	if (Root_CommonBorder)
	{
		Root_CommonBorder->SetPadding(4.f); //~Content padding.

		CanvasSlot = Cast<UCanvasPanelSlot>(Root_CommonBorder->Slot);
		ensureAlwaysMsgf(CanvasSlot, TEXT("The root of the hierarchy of %s must be a Canvas Panel instead of %s."), *GetName(), *GetNameSafe(Slot));

		CanvasSlot->SetAnchors(FAnchors(0.5f, 0.5f, 0.5f, 0.5f));
		CanvasSlot->SetPosition(FVector2D(0.0f, 0.0f));
		CanvasSlot->SetAlignment(FVector2D(0.5f, 0.5f));
		CanvasSlot->SetAutoSize(true);
	}
	if (TitleBar_CommonBorder)
	{
		TitleBar_CommonBorder->OnMouseButtonDownEvent.BindDynamic(this, &ThisClass::TitleBarCommonBorderOnMouseButtonDown);
		TitleBar_CommonBorder->SetVisibility(ESlateVisibility::Visible);
	}

	Super::NativeConstruct(); //~ Super calls BPEvents.

	// todo: set starting position
}

FReply UWindowWidget::NativeOnMouseButtonUp(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	FTimerManager& TimerManager = GetWorld()->GetTimerManager();
	if (TimerManager.IsTimerActive(DragWindow_TimerHandle))
	{
		TimerManager.ClearTimer(DragWindow_TimerHandle);
	}

	FReply Reply = FEventReply(true).NativeReply;
	Reply = Reply.ReleaseMouseCapture();

	Super::NativeOnMouseButtonUp(InGeometry, InMouseEvent); //~Super calls BPEvent
	return Reply;
}

FEventReply UWindowWidget::TitleBarCommonBorderOnMouseButtonDown(FGeometry MyGeometry, const FPointerEvent& MouseEvent)
{
	FEventReply Reply = FEventReply(false);
	const UWorld* World = GetWorld();
	if (!World || !World->IsGameWorld())
	{
		return Reply;
	}

	if (MouseEvent.GetEffectingButton() == EKeys::LeftMouseButton)
	{
		const FGeometry& ViewportGeometry = World->GetGameViewport()->GetGameLayerManager()->GetViewportWidgetHostGeometry();
		DragOffset = ViewportGeometry.AbsoluteToLocal(MouseEvent.GetScreenSpacePosition());
		DragOffset -= CanvasSlot->GetPosition();

		World->GetTimerManager().SetTimer(DragWindow_TimerHandle, this, &UWindowWidget::DragWindow_Timer, 1 / WindowDragUpdateFrequency,
			FTimerManagerTimerParameters{.bLoop = true, .bMaxOncePerFrame = true, .FirstDelay = 1 / WindowDragUpdateFrequency});

		Reply.NativeReply = Reply.NativeReply.Handled();
	}

	return Reply;
}

void UWindowWidget::DragWindow_Timer()
{
	const UWorld* World = GetWorld();
	if (!World || !World->IsGameWorld())
	{
		return;
	}

	FVector2D MousePosition = FSlateApplication::Get().GetCursorPos();
	const FGeometry& ViewportGeometry = World->GetGameViewport()->GetGameLayerManager()->GetViewportWidgetHostGeometry();
	FVector2D ViewportPos = ViewportGeometry.AbsoluteToLocal(MousePosition);
	MousePosition = ViewportPos - DragOffset;

	//~prevent leaving the screen or viewport
	FVector2D ViewportSize; // todo: revisit limiting the Window from leaving the screen.
	World->GetGameViewport()->GetViewportSize(ViewportSize);
	FVector2D PixelPos = (ViewportPos / ViewportGeometry.GetLocalSize()) * ViewportSize;
	const FVector2D WidgetSize = CanvasSlot->GetSize();
	const FVector2D WidgetTopLeft = PixelPos - (WidgetSize * CanvasSlot->GetAlignment());
	const FVector2D WidgetBottomRight = WidgetTopLeft + WidgetSize;
	if (WidgetTopLeft.X < 0.f || WidgetTopLeft.Y < 0.f || WidgetBottomRight.X > ViewportSize.X || WidgetBottomRight.Y > ViewportSize.Y)
	{
		// NativeOnMouseButtonUp(FGeometry(), FPointerEvent());
		return;
	}

	// todo: snap to screen corners

	CanvasSlot->SetPosition(MousePosition);
}
