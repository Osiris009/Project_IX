// Fill out your copyright notice in the Description page of Project Settings.


#include "IX_UI/Widgets/GASUI/Widget_IXGasUIBase.h"

void UWidget_IXGasUIBase::SetWidgetController(UObject* InWidgetController)
{
	WidgetController = InWidgetController;
	WidgetControllerSet();
}
