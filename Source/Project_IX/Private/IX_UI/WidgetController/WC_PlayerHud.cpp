// Fill out your copyright notice in the Description page of Project Settings.


#include "IX_UI/WidgetController/WC_PlayerHud.h"

#include "AbilitySystem/AttributSets/IX_AttributeSet.h"

UIX_AttributeSet* UWC_PlayerHud::GetIXAttributeSet() const
{
	return Cast<UIX_AttributeSet>(AttributeSet);
}

void UWC_PlayerHud::BroadcastInitValues()
{
	OnHealthChangedSign.Broadcast(GetIXAttributeSet()->GetHealth());
	OnMaxHealthChangedSign.Broadcast(GetIXAttributeSet()->GetMaxHealth());
	OnManaChangedSign.Broadcast(GetIXAttributeSet()->GetMana());
	OnMaxManaChangedSign.Broadcast(GetIXAttributeSet()->GetMaxMana());
}

void UWC_PlayerHud::BindCallbacksToDependencies()
{
	
	//const UIX_AttributeSet* CharacterAttributeSet = CastChecked<UIX_AttributeSet>(AttributeSet);
	
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(
		GetIXAttributeSet()->GetHealthAttribute()).AddUObject(this, &ThisClass::HealthChanged);

	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(
		GetIXAttributeSet()->GetMaxHealthAttribute()).AddUObject(this, &ThisClass::MaxHealthChanged);
	
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(
		GetIXAttributeSet()->GetManaAttribute()).AddUObject(this, &ThisClass::ManaChanged);
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(
		GetIXAttributeSet()->GetMaxManaAttribute()).AddUObject(this, &ThisClass::MaxManaChanged);
}

          

void UWC_PlayerHud::HealthChanged(const FOnAttributeChangeData& Data) const
{
	OnHealthChangedSign.Broadcast(Data.NewValue);
	
}

void UWC_PlayerHud::MaxHealthChanged(const FOnAttributeChangeData& Data) const
{
	OnMaxHealthChangedSign.Broadcast(Data.NewValue);
}

void UWC_PlayerHud::ManaChanged(const FOnAttributeChangeData& Data) const
{
	OnManaChangedSign.Broadcast(Data.NewValue);
}

void UWC_PlayerHud::MaxManaChanged(const FOnAttributeChangeData& Data) const
{
	OnMaxManaChangedSign.Broadcast(Data.NewValue);
}
