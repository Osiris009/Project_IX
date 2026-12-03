     

#include "BaseClasses/BasePIXHUDClass.h"
#include "IX_UI/WidgetController/WC_PlayerHud.h"


UWC_PlayerHud* ABasePIXHUDClass::GetPlayerHUDWidgetController(const FWidgetControllerParams& WCParams)
{
	if (PlayerHUDWidgetController == nullptr)
	{
		PlayerHUDWidgetController = NewObject<UWC_PlayerHud>(this, WC_PlayerHudClass);
		PlayerHUDWidgetController->SetWidgetControllerParams(WCParams);
		PlayerHUDWidgetController->BindCallbacksToDependencies();
		
		return PlayerHUDWidgetController;
	}
	return PlayerHUDWidgetController;
}

void ABasePIXHUDClass::InitPlayerHud(APlayerController* PC, APlayerState* PS, UAbilitySystemComponent* ASC,
	UAttributeSet* ASet)
{
	
	const FWidgetControllerParams WidgetControllerParams(PC,PS,ASC,ASet);
	
	UWC_PlayerHud* PlayerWidgetController = GetPlayerHUDWidgetController(WidgetControllerParams); 
	
	//TODO I was goign to set my WC in blueprint where my Widget was pushing in to the stack in to before push 
	
}
