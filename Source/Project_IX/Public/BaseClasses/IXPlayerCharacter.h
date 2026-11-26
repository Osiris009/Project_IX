// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BaseClasses/PIXBaseCharacter.h"

#include "IXPlayerCharacter.generated.h"



class USpringArmComponent;
class UCameraComponent;

class UGameplayAbility;
class UGameplayEffect;


UENUM(BlueprintType)
enum class EGaitState : uint8
{
	Walk       UMETA(DisplayName = "Walk"),
	Run        UMETA(DisplayName = "Run"),
	Sprint     UMETA(DisplayName = "Sprint")
};


UCLASS()
class PROJECT_IX_API AIXPlayerCharacter : public APIXBaseCharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AIXPlayerCharacter();

	// Called by the Character to hand its identity to the ASC.
	// The ASC needs two actors: the Owner (PlayerState) and the Avatar (the visible Character).
	virtual void PossessedBy(AController* NewController) override;       // Server
	virtual void OnRep_PlayerState() override;                           // Client
	
	virtual void Tick(float DeltaTime) override;
	
	// Abilities to grant on spawn
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "GAS|Abilities")
	TArray<TSubclassOf<UGameplayAbility>> DefaultAbilities;
	
	// Effects to apply on spawn (e.g., set initial attribute values)
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "GAS|Effects")
	TArray<TSubclassOf<UGameplayEffect>> DefaultEffects;

	// Grant all abilities in DefaultAbilities to the ASC
	virtual void GrantDefaultAbilities();
	
	//Movement state	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Gait")
	EGaitState GaitState;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	void Input_Attack_Pressed();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera", meta = (AllowPrivateAccess = "true"))
	USpringArmComponent* CameraBoom;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera", meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FollowCamera;

private:	
	
	// Called on both server and client once PlayerState is valid for initializing ASC and AttributeSets
	virtual void InitGas();
	
};
