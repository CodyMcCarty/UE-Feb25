// Copyright Just Wingin It Games

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "AttributeSet.h"
#include "SandHealthAttributeSet.generated.h"

#define ATTRIBUTE_ACCESSORS(ClassName, PropertyName) \
	GAMEPLAYATTRIBUTE_PROPERTY_GETTER(ClassName, PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_GETTER(PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_SETTER(PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_INITTER(PropertyName)

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FAttributeChangedEvent, const UAttributeSet*, AttributeSet, float, OldValue, float, NewValue);

/**
 * todo doc
 */
UCLASS()
class AFEB25_API USandHealthAttributeSet : public UAttributeSet
{
	GENERATED_BODY()

public:
	USandHealthAttributeSet();
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue) override;
	virtual void PostAttributeChange(const FGameplayAttribute& Attribute, float OldValue, float NewValue) override;
	virtual void PreAttributeBaseChange(const FGameplayAttribute& Attribute, float& NewValue) const override;
	virtual void PostAttributeBaseChange(const FGameplayAttribute& Attribute, float OldValue, float NewValue) const override;
	virtual void PostGameplayEffectExecute(const struct FGameplayEffectModCallbackData& Data) override;


	
	UPROPERTY(ReplicatedUsing=OnRep_Health, VisibleAnywhere, BlueprintReadOnly, Replicated)
	FGameplayAttributeData Health;
	ATTRIBUTE_ACCESSORS(USandHealthAttributeSet, Health);
	UFUNCTION()
	void OnRep_Health(const FGameplayAttributeData& OldData);
	UPROPERTY(BlueprintAssignable)
	FAttributeChangedEvent OnHealthChanged;
	UPROPERTY(BlueprintAssignable)
	FAttributeChangedEvent OnBaseHealthChanged;
	
	UPROPERTY(ReplicatedUsing=OnRep_MaxHealth, VisibleAnywhere, BlueprintReadOnly, Replicated)
	FGameplayAttributeData MaxHealth;
	ATTRIBUTE_ACCESSORS(USandHealthAttributeSet, MaxHealth);
	UFUNCTION()
	void OnRep_MaxHealth(const FGameplayAttributeData& OldData);
	UPROPERTY(BlueprintAssignable)
	FAttributeChangedEvent OnMaxHealthChanged;
	UPROPERTY(BlueprintAssignable)
	FAttributeChangedEvent OnBaseMaxHealthChanged;
};
