// Fill out your copyright notice in the Description page of Project Settings.


#include "Actors/IXEffectActor.h"

#include "AbilitySystemComponent.h"
#include "AbilitySystemBlueprintLibrary.h"

AIXEffectActor::AIXEffectActor()
{
	PrimaryActorTick.bCanEverTick = false;
	
	SetRootComponent(CreateDefaultSubobject<USceneComponent>("SceneRoot"));
	
}



void AIXEffectActor::BeginPlay()
{
	Super::BeginPlay();
	
}

void AIXEffectActor::ApplyEffectToTarget(AActor* TargetActor, TSubclassOf<UGameplayEffect> Effect)
{
	UAbilitySystemComponent* TargetsASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(TargetActor);
	if (TargetsASC == nullptr) return;
	
	check(Effect);
	
	FGameplayEffectContextHandle EffectContextHandle = TargetsASC->MakeEffectContext();
	EffectContextHandle.AddSourceObject(this);
	const FGameplayEffectSpecHandle EffectSpecHandle = TargetsASC->MakeOutgoingSpec(Effect,1.0f, EffectContextHandle);
	
	TargetsASC->ApplyGameplayEffectSpecToSelf(*EffectSpecHandle.Data.Get());
	
}

