// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/PIXPlayerState.h"
#include "AbilitySystem/IXAbilitySystemComponent.h"
#include "AbilitySystem/AttributSets/IX_AttributeSet.h"


APIXPlayerState::APIXPlayerState()
{
	// Create the ASC as a subobject � it will replicate automatically

	AbilitySystemComponent = CreateDefaultSubobject<UIXAbilitySystemComponent>(TEXT("IXAbilitySystemComponent"));
	AbilitySystemComponent->SetIsReplicated(true);
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);
	// Create the AttributeSet � the ASC automatically discovers and registers
	// any AttributeSet subobjects found on its owner

	AttributeSet = CreateDefaultSubobject<UIX_AttributeSet>(TEXT("AttributeSet"));

	// PlayerState ticks frequently � we can reduce this since
	// GAS manages its own update cadence
	//NetUpdateFrequency = 100.f; It Was Deprecated 
	SetNetUpdateFrequency(100.f);
	
}
 
UAbilitySystemComponent* APIXPlayerState::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

