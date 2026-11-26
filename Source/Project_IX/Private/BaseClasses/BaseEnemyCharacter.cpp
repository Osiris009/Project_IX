// Fill out your copyright notice in the Description page of Project Settings.

#include "BaseClasses/BaseEnemyCharacter.h"
#include "AbilitySystem/IXAbilitySystemComponent.h"
#include "AbilitySystem/AttributSets/IX_AttributeSet.h"


ABaseEnemyCharacter::ABaseEnemyCharacter()
{
	AbilitySystemComponent = CreateDefaultSubobject<UIXAbilitySystemComponent>("AbilitySystemComponent");
	AbilitySystemComponent->SetIsReplicated(true);
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Minimal);
	AttributeSet = CreateDefaultSubobject<UIX_AttributeSet>("AttributeSet");
	
}

void ABaseEnemyCharacter::BeginPlay()
{
	Super::BeginPlay();
	
	AbilitySystemComponent->InitAbilityActorInfo(this , this );
	
}

void ABaseEnemyCharacter::HightLightActor()
{
}

void ABaseEnemyCharacter::UnhightLightActor()
{
	
}
