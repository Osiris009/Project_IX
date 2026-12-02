// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "IX_UI/Widgets/Widget_ActivatableBase.h"
#include "Widget_IXGasUIBase.generated.h"

/**
 * 
 */
UCLASS()
class PROJECT_IX_API UWidget_IXGasUIBase : public UWidget_ActivatableBase
{
	GENERATED_BODY()
	
public:
	
	UFUNCTION(BlueprintCallable)
	void SetWidgetController(UObject* InWidgetController);
	
	UPROPERTY(BlueprintReadOnly)
	TObjectPtr<UObject> WidgetController;
	
protected:
	
	UFUNCTION(BlueprintImplementableEvent)
	void WidgetControllerSet();
	
};
