// Fill out your copyright notice in the Description page of Project Settings.


#include "IX_UI/WidgetController/IXWidgetController.h"

void UIXWidgetController::SetWidgetControllerParams(const FWidgetControllerParams& WCParams)
{
	//
	PlayerController = WCParams.PlayerController;
	PlayerState = WCParams.PlayerState;
	AbilitySystemComponent = WCParams.AbilitySystemComponent;
	AttributeSet = WCParams.AttributeSet;
}

void UIXWidgetController::BroadcastInitValues()
{
}

void UIXWidgetController::BindCallbacksToDependencies()
{
}
