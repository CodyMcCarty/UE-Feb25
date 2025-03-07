// Copyright Just Wingin It Games

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "InventoryItemIconWidget.generated.h"

class UImage;
class UInventoryItemInstance;
/**
 * 
 */
UCLASS()
class AFEB25_API UInventoryItemIconWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	UPROPERTY(BlueprintReadOnly, meta=(BindWidget))
	UImage* Icon_Image;

	UPROPERTY(BlueprintReadOnly, meta=(ExposeOnSpawn=true))
	UInventoryItemInstance* ItemInstance;

	virtual void NativeConstruct() override;
	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;
	virtual void NativeOnDragDetected(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent, UDragDropOperation*& OutOperation) override;

	FVector2D DragOffset;
};
