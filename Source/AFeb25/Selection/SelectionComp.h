// Copyright Just Wingin It Games

#pragma once

#include "CoreMinimal.h"
#include "Components/GameFrameworkComponent.h"
#include "SelectionComp.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnSectionCompPStateSignature, APlayerState*, NewPlayerState, APlayerState*, PrevPlayer, USelectionComp*, FromSelectionComp);

/**
 * todo: doc
 */
UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class AFEB25_API USelectionComp : public UGameFrameworkComponent
{
	GENERATED_BODY()

public:
	USelectionComp(const FObjectInitializer& ObjectInitializer);
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void InitializeComponent() override;

protected:
	virtual void BeginPlay() override;

public:
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	void NotifyBeginMarqueeOver(APlayerState* PlayerState);
	void NotifyEndMarqueeOver(APlayerState* PlayerState);

	/** Cosmetic. Called on the locally controlled player only */
	UPROPERTY(BlueprintAssignable, Category=SelectionComp)
	FOnSectionCompPStateSignature OnBeginMarqueeOver;
	
	/** Cosmetic. Called on the locally controlled player only */
	UPROPERTY(BlueprintAssignable, Category=SelectionComp)
	FOnSectionCompPStateSignature OnEndMarqueeOver;
	
	UFUNCTION(BlueprintAuthorityOnly, BlueprintCallable, Category=SelectionComp)
	void SetSelectingPlayer(APlayerState* NewPlayerState);

	/** Called on server and client. */
	UPROPERTY(BlueprintAssignable, Category=SelectionComp)
	FOnSectionCompPStateSignature OnSelectingPlayerChanged;
	
	/** Name and DisplayName were already taken. A word or combination of words by which a person or thing is regularly known such as John Smith, table, or AK-47. defaults to class name without prefix. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category=Info)
	FText NameAppellation;

protected:
	UPROPERTY(ReplicatedUsing=OnRep_SelectingPlayer, VisibleInstanceOnly, Getter, Setter, Category=Info)
	TObjectPtr<APlayerState> SelectingPlayer;
	
	UFUNCTION()
	void OnRep_SelectingPlayer(APlayerState* PrevPlayer);

	UFUNCTION(Server, Reliable)
	void Server_SetSelectingPlayer(APlayerState* PlayerState);

public:
	UFUNCTION(BlueprintCallable, Category=SelectionComp)
	APlayerState* GetSelectingPlayer() const { return SelectingPlayer; }
	
	UFUNCTION(BlueprintPure, Category=SelectionComp)
	static USelectionComp* GetSelectionComp(const AActor* FromActor);
};
