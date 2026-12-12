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
}

void UWC_PlayerHud::BindCallbacksToDependencies()
{
	
	const UIX_AttributeSet* CharacterAttributeSet = CastChecked<UIX_AttributeSet>(AttributeSet);
	
	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(
		CharacterAttributeSet->GetHealthAttribute()).AddUObject(this, &ThisClass::HealthChanged);

	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(
		CharacterAttributeSet->GetMaxHealthAttribute()).AddUObject(this, &ThisClass::MaxHealthChanged);
}

          

void UWC_PlayerHud::HealthChanged(const FOnAttributeChangeData& Data) const
{
	OnHealthChangedSign.Broadcast(Data.NewValue);
	
}

void UWC_PlayerHud::MaxHealthChanged(const FOnAttributeChangeData& Data) const
{
	OnMaxHealthChangedSign.Broadcast(Data.NewValue);
}
