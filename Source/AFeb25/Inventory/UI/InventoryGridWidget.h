// Copyright Just Wingin It Games

#pragma once

#include "CoreMinimal.h"
#include "CommonUserWidget.h"
#include "InventoryGridWidget.generated.h"

class UInventorySlotWidget;
class UInventoryGridComp;
/**
 * 
 */
UCLASS()
class AFEB25_API UInventoryGridWidget : public UCommonUserWidget
{
	GENERATED_BODY()
protected:
	virtual void NativeConstruct() override;
	virtual bool NativeOnDragOver(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation) override;
	virtual bool NativeOnDrop(const FGeometry& InGeometry, const FDragDropEvent& InDragDropEvent, UDragDropOperation* InOperation) override;
	
	UFUNCTION()
	void PCtrlClickActorChangedEvent(AActor* NewActor, AActor* PrevActor);

	UPROPERTY(BlueprintReadOnly, meta=(ExposeOnSpawn=true))
	TObjectPtr<UInventoryGridComp> InventoryGridComp;

	UPROPERTY(BlueprintReadOnly)
	TArray<UInventorySlotWidget*> SlotWidgets;
};
