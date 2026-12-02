// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "BasePIXHUDClass.generated.h"


struct FWidgetControllerParams;
class UWC_PlayerHud;
class APlayerState;
class UAbilitySystemComponent;
class UAttributeSet;
class APlayerController;

UCLASS()
class PROJECT_IX_API ABasePIXHUDClass : public AHUD
{
	GENERATED_BODY()

public:
	
	UWC_PlayerHud* GetPlayerHUDWidgetController(const FWidgetControllerParams& WCParams);
	
	void InitPlayerHud(APlayerController* PC, APlayerState* PS, UAbilitySystemComponent* ASC, UAttributeSet* ASet);
	
protected:
	
	UPROPERTY(BlueprintReadOnly)
	TObjectPtr<UWC_PlayerHud> PlayerHUDWidgetController;
	
private:
	
	UPROPERTY(EditAnywhere)
	TSubclassOf<UWC_PlayerHud> WC_PlayerHudClass;
	
};
