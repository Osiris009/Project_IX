// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "IXWidgetController.h"
#include "WC_PlayerHud.generated.h"

class UIX_AttributeSet;
struct FOnAttributeChangeData;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnHealthChangedSign, float, NewHealth);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnMaxHealthChangedSign,float,NewMaxHealth);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnManaChangedSign, float, NewMana);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnMaxManaChangedSign,float,NewMaxMana);

UCLASS(BlueprintType, Blueprintable)
class PROJECT_IX_API UWC_PlayerHud : public UIXWidgetController
{
	GENERATED_BODY()

public:
	UIX_AttributeSet* GetIXAttributeSet() const;
	virtual void BroadcastInitValues() override;
	
	
	virtual void BindCallbacksToDependencies() override;
	
	UPROPERTY(BlueprintAssignable, Category="Gas|Attribute")
	FOnHealthChangedSign OnHealthChangedSign;
	
	UPROPERTY(BlueprintAssignable, Category="Gas|Attribute")
	FOnMaxHealthChangedSign OnMaxHealthChangedSign;

	UPROPERTY(BlueprintAssignable, Category="Gas|Attribute")
	FOnManaChangedSign OnManaChangedSign;
	
	UPROPERTY(BlueprintAssignable, Category="Gas|Attribute")
	FOnMaxManaChangedSign OnMaxManaChangedSign;
	
protected:
	
	void HealthChanged(const FOnAttributeChangeData& Data) const;
	void MaxHealthChanged(const FOnAttributeChangeData& Data) const;
	
	void ManaChanged(const FOnAttributeChangeData& Data) const;
	void MaxManaChanged(const FOnAttributeChangeData& Data) const;
};
