// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BaseClasses/PIXBaseCharacter.h"
#include "IXInterface/EnemyInterface.h"
#include "BaseEnemyCharacter.generated.h"


UCLASS()
class PROJECT_IX_API ABaseEnemyCharacter : public APIXBaseCharacter, public IEnemyInterface
{
	GENERATED_BODY()
	
public:
	ABaseEnemyCharacter();
	
	virtual void BeginPlay() override;
	
protected:
	
	virtual void HightLightActor() override;
	virtual void UnhightLightActor() override;
};
