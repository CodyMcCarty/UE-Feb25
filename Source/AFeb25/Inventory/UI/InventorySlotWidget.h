// Copyright Just Wingin It Games

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "InventorySlotWidget.generated.h"

class USpacer;
class UCommonBorder;
/**
 * 
 */
UCLASS()
class AFEB25_API UInventorySlotWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "InventorySlotWidget")
	void HighlightSlot(bool bShouldHighlight);

protected:
	virtual void NativeConstruct() override;
	
	UPROPERTY(BlueprintReadOnly, meta=(BindWidget))
	TObjectPtr<UCommonBorder> Slot_CommonBorder;

	UPROPERTY(BlueprintReadOnly, meta=(BindWidget))
	TObjectPtr<USpacer> Size_Spacer;
};
