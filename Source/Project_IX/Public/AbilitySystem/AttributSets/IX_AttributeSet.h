// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "AbilitySystemComponent.h"
#include "IX_AttributeSet.generated.h"

// This macro pair generates getter/setter/initter boilerplate for every
// attribute. Writing this by hand for every stat is tedious and error-prone,
// so GAS provides this macro. ATTRIBUTE_ACCESSORS expands to:
//   GetHealth(), GetHealthAttribute(), SetHealth(), InitHealth()

#define ATTRIBUTE_ACCESSORS(ClassName, PropertyName) \
    GAMEPLAYATTRIBUTE_PROPERTY_GETTER(ClassName, PropertyName) \
    GAMEPLAYATTRIBUTE_VALUE_GETTER(PropertyName) \
    GAMEPLAYATTRIBUTE_VALUE_SETTER(PropertyName) \
    GAMEPLAYATTRIBUTE_VALUE_INITTER(PropertyName)

USTRUCT()
struct PROJECT_IX_API FEffectProperties
{
	GENERATED_BODY()
	
	FEffectProperties(){}
	
	FGameplayEffectContextHandle EffectContextHandle;
	
	UPROPERTY()
	UAbilitySystemComponent* SourceASC = nullptr;
	UPROPERTY()
	AActor* SourceAvatarActor = nullptr;
	UPROPERTY()
	AController* SourceController = nullptr;
	UPROPERTY()
	ACharacter* SourceCharacter = nullptr;
	UPROPERTY()
	UAbilitySystemComponent* TargetASC = nullptr;
	UPROPERTY()
	AActor* TargetAvatarActor = nullptr;
	UPROPERTY()
	AController* TargetController = nullptr;
	UPROPERTY()
	ACharacter* TargetCharacter = nullptr;

	
};

UCLASS()
class PROJECT_IX_API UIX_AttributeSet : public UAttributeSet
{
	GENERATED_BODY()
	
public:

	UIX_AttributeSet();


	//Replicated properties
	 // Required override — tells the engine which properties to replicate
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	//Health
	UPROPERTY(BlueprintReadOnly, Category = "HealthAttributes", ReplicatedUsing = OnRep_Health)
	FGameplayAttributeData Health; 
	ATTRIBUTE_ACCESSORS(UIX_AttributeSet, Health)

	UPROPERTY(BlueprintReadOnly, Category = "HealthAttributes", ReplicatedUsing = OnRep_MaxHealth)
	FGameplayAttributeData MaxHealth;
	ATTRIBUTE_ACCESSORS(UIX_AttributeSet, MaxHealth)

	// ---- Meta Attributes (NOT replicated, transient) ----
	// Damage is an "inbox". Effects add to it; PostGameplayEffectExecute
	// consumes it and applies the result to Health. It resets every time.
	UPROPERTY(BlueprintReadOnly, Category="Meta")
	FGameplayAttributeData Damage;
	ATTRIBUTE_ACCESSORS(UIX_AttributeSet, Damage)
	
	//Stamina
	UPROPERTY(BlueprintReadOnly, Category = "StaminaAttributes", ReplicatedUsing = OnRep_Stamina)
	FGameplayAttributeData Stamina;
	ATTRIBUTE_ACCESSORS(UIX_AttributeSet, Stamina)

	UPROPERTY(BlueprintReadOnly, Category = "StaminaAttributes", ReplicatedUsing = OnRep_MaxStamina)
	FGameplayAttributeData MaxStamina;
	ATTRIBUTE_ACCESSORS(UIX_AttributeSet, MaxStamina)

	UPROPERTY(BlueprintReadOnly, Category = "ManaAttributes", ReplicatedUsing = OnRep_Mana)
	FGameplayAttributeData Mana;
	ATTRIBUTE_ACCESSORS(UIX_AttributeSet, Mana)

	UPROPERTY(BlueprintReadOnly, Category = "ManaAttributes", ReplicatedUsing = OnRep_MaxMana)
	FGameplayAttributeData MaxMana;
	ATTRIBUTE_ACCESSORS(UIX_AttributeSet, MaxMana)
	
protected:
	// Critical override — this is where we CLAMP values.
   // Called BEFORE a GameplayEffect modification is applied.
	virtual void PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue) override;

	//RepNotify functions
	 // Called AFTER a GameplayEffect has been fully applied (base value change).
	// This is where we clamp Health to MaxHealth after permanent changes,
	// and where we'll hook death detection later.S

	virtual void PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data) override;

	UFUNCTION()//RepNotify function for Health
	void OnRep_Health(const FGameplayAttributeData& OldHealth) const;

	UFUNCTION()//RepNotify function for MaxHealthS
	void OnRep_MaxHealth(const FGameplayAttributeData& OldMaxHealth) const;

	UFUNCTION()//RepNotify function for Stamina
	void OnRep_Stamina(const FGameplayAttributeData& OldStamina) const;

	UFUNCTION()//RepNotify function for MaxStamina
	void OnRep_MaxStamina(const FGameplayAttributeData& OldMaxStamina) const;
	
	UFUNCTION()//RepNotify function for Mana
	void OnRep_Mana(const FGameplayAttributeData& OldMana) const;

	UFUNCTION()//RepNotify function for MaxMana
	void OnRep_MaxMana(const FGameplayAttributeData& OldMaxMana) const;
	
private:
	
	void SetEffectProperties(const FGameplayEffectModCallbackData& Data, FEffectProperties& Props);
	
};
