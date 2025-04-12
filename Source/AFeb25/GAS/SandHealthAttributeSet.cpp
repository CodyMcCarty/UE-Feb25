// Copyright Just Wingin It Games


#include "SandHealthAttributeSet.h"

#include "GameplayEffectExtension.h"
#include "AFeb25/Global/GameLog.h"
#include "Net/UnrealNetwork.h"

USandHealthAttributeSet::USandHealthAttributeSet()
{
	InitHealth(100.f);
	InitMaxHealth(100.f);
}

void USandHealthAttributeSet::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	// DOREPLIFETIME_CONDITION_NOTIFY(USandHealthAttributeSet, Health, COND_None, REPNOTIFY_Always); // should I do it this way?
	DOREPLIFETIME(USandHealthAttributeSet, Health);
	DOREPLIFETIME(USandHealthAttributeSet, MaxHealth);
}

void USandHealthAttributeSet::PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue)
{
	// Super::PreAttributeChange(Attribute, NewValue); does nothing.
	LOG_GAME(Log, "Pre %s Attribute Change to %f from %f", *Attribute.AttributeName, NewValue, Attribute.GetNumericValue(this));

	if (Attribute == GetHealthAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.f, GetMaxHealth());
	}
}

void USandHealthAttributeSet::PostAttributeChange(const FGameplayAttribute& Attribute, float OldValue, float NewValue)
{
	// Super::PostAttributeChange(Attribute, OldValue, NewValue); does nothing.
	LOG_GAME(Log, "Post %s Attribute Change to %f from %f", *Attribute.AttributeName, NewValue, Attribute.GetNumericValue(this));

	if (Attribute == GetHealthAttribute())
	{
		OnHealthChanged.Broadcast(this, OldValue, NewValue);
	}
	else if (Attribute == GetMaxHealthAttribute())
	{
		OnMaxHealthChanged.Broadcast(this, OldValue, NewValue);
	}
}

void USandHealthAttributeSet::PreAttributeBaseChange(const FGameplayAttribute& Attribute, float& NewValue) const
{
	// Super::PreAttributeBaseChange(Attribute, NewValue); does nothing.
	LOG_GAME(Log, "Pre %s Attribute Base Change to %f from %f", *Attribute.AttributeName, NewValue, Attribute.GetGameplayAttributeData(this)->GetBaseValue());

	if (Attribute == GetHealthAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.f, GetMaxHealth());
	}
}

void USandHealthAttributeSet::PostAttributeBaseChange(const FGameplayAttribute& Attribute, float OldValue, float NewValue) const
{
	// Super::PostAttributeBaseChange(Attribute, OldValue, NewValue); // does nothing.
	LOG_GAME(Log, "Post %s Attribute Base Change to %f from %f", *Attribute.AttributeName, NewValue, Attribute.GetGameplayAttributeData(this)->GetBaseValue());
	
	if (Attribute == GetHealthAttribute())
	{
		OnBaseHealthChanged.Broadcast(this, OldValue, NewValue);
	}
	else if (Attribute == GetMaxHealthAttribute())
	{
		OnMaxHealthChanged.Broadcast(this, OldValue, NewValue);
	}
}

void USandHealthAttributeSet::PostGameplayEffectExecute(const struct FGameplayEffectModCallbackData& Data)
{
	// Super::PostGameplayEffectExecute(Data); // does nothing.
	LOG_GAME(Log, "Post Gameplay %s Effect for %s", *GetNameSafe(Data.EffectSpec.Def.GetClass()), *Data.EvaluatedData.ToSimpleString());
}

void USandHealthAttributeSet::OnRep_Health(const FGameplayAttributeData& OldData)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(USandHealthAttributeSet, Health, OldData);
	FGameplayAttribute ThisAttribute = GetHealthAttribute();
	
	const FGameplayAttributeData& NewData = *ThisAttribute.GetGameplayAttributeData(this);
	LOG_GAME(Log, "%s Changed to %f|%f from %f|%f (Curr|Base)", *ThisAttribute.AttributeName, NewData.GetCurrentValue(), NewData.GetBaseValue(), OldData.GetCurrentValue(), OldData.GetBaseValue());
	OnHealthChanged.Broadcast(this, OldData.GetCurrentValue(), NewData.GetCurrentValue());
	OnBaseHealthChanged.Broadcast(this, OldData.GetBaseValue(), NewData.GetBaseValue());
}

void USandHealthAttributeSet::OnRep_MaxHealth(const FGameplayAttributeData& OldData)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(USandHealthAttributeSet, MaxHealth, OldData);
	FGameplayAttribute ThisAttribute = GetMaxHealthAttribute();
	
	const FGameplayAttributeData& NewData = *ThisAttribute.GetGameplayAttributeData(this);
	LOG_GAME(Log, "%s Changed to %f|%f from %f|%f (Curr|Base)", *ThisAttribute.AttributeName, NewData.GetCurrentValue(), NewData.GetBaseValue(), OldData.GetCurrentValue(), OldData.GetBaseValue());
	OnMaxHealthChanged.Broadcast(this, OldData.GetCurrentValue(), NewData.GetCurrentValue());
	OnBaseMaxHealthChanged.Broadcast(this, OldData.GetBaseValue(), NewData.GetBaseValue());
}
