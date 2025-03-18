// Copyright Just Wingin It Games

#pragma once

#include "CoreMinimal.h"
#include "CommonishPlayerController.h"

#include "MyPlayerController.generated.h"

class UInputMappingContext;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnPCtrlActorSignature, AActor*, NewActor, AActor*, PrevActor);

USTRUCT(BlueprintType)
struct FPCtrlBlueprintConfig
{
	GENERATED_BODY()

	/** If supplied, will be added with 0 priority. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UInputMappingContext> DefaultInputMapping;
};

/**
 * 
 */
UCLASS()
class AFEB25_API AMyPlayerController : public ACommonishPlayerController
{
	GENERATED_BODY()

public:
	AMyPlayerController();
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;

protected:
	virtual void SetupInputComponent() override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category=UserOptions, meta=(ShowOnlyInnerProperties, DisplayName="Player Controller Config"))
	FPCtrlBlueprintConfig BPConfig;

public:
	UFUNCTION(BlueprintCallable, Category=PController)
	void SetClickedActor(AActor* NewClickedActor);

	UPROPERTY(BlueprintAssignable, Category=PController)
	FOnPCtrlActorSignature OnClickedActorChanged;

	UFUNCTION(BlueprintCallable, Category=PController)
	void SetSelectedMembers(TArray<APawn*> InMembers);

protected:
	UPROPERTY(VisibleInstanceOnly, Getter, Setter, Category=Info)
	TArray<APawn*> SelectedMembers{};

	UPROPERTY(ReplicatedUsing=OnRep_ClickedActor, VisibleInstanceOnly, Category=Info)
	TObjectPtr<AActor> ClickedActor{};

public:
	UFUNCTION(BlueprintCallable, Category=PController)
	AActor* GetClickedActor() const { return ClickedActor; }

	UFUNCTION(BlueprintCallable, Category=PController)
	TArray<APawn*> GetSelectedMembers() const { return SelectedMembers; }

protected:
	UFUNCTION(Server, Reliable)
	void Server_SetClickedActor(AActor* NewClickedActor);

	UFUNCTION(BlueprintCallable, Category=PController)
	void OnRep_ClickedActor(AActor* PrevClickedActor);
};
