// Fill out your copyright notice in the Description page of Project Settings.


#include "BaseClasses/PIXBaseCharacter.h"

#include "AbilitySystem/IXAbilitySystemComponent.h"


// Sets default values
APIXBaseCharacter::APIXBaseCharacter()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	
	GetMesh()->SetReceivesDecals(false);
}

UAbilitySystemComponent* APIXBaseCharacter::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

// Called when the game starts or when spawned
void APIXBaseCharacter::BeginPlay()
{
	Super::BeginPlay();
	
}


