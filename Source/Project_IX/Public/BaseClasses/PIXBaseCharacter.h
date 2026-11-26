// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"

#include "GameFramework/Character.h"
#include "PIXBaseCharacter.generated.h"

class UAbilitySystemComponent;
class UAttributeSet;

UCLASS()
class PROJECT_IX_API APIXBaseCharacter : public ACharacter,public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	APIXBaseCharacter();
	
	//~from Interface IAbilitySystemInterface to get ASC
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	
	UAttributeSet* GetAttributeSet() const { return AttributeSet; }
	
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	// The ability system component — the brain of GAS for this actor
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GAS")
	TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;
	
	// The attribute set — we'll create this in Section 3
	UPROPERTY()
	TObjectPtr<UAttributeSet> AttributeSet;
};
