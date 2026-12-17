// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/AttributSets/IX_AttributeSet.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "GameFramework/Character.h"

#include "GameplayEffectExtension.h"
#include "Net/UnrealNetwork.h" 

UIX_AttributeSet::UIX_AttributeSet()
{
	// Sensible defaults � real values typically come from a
   // GameplayEffect applied at spawn (we'll do this properly in 3.x Part 2)

	InitHealth(50.f);
	InitMaxHealth(100.f);
	InitStamina(100.f);
	InitMaxStamina(100.f);
	//Simple initialize the attributes to 100.0f, this will be changed by the GameplayEffect applied at spawn.
	InitMana(50.f);
	InitMaxMana(100.f);
}
          
void UIX_AttributeSet::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	//Allows gamecode to specify RepNotify condition: REPNOTIFY_OnChanged (default) or 
	//REPNOTIFY_Always for when repnotify function is called  */
	DOREPLIFETIME_CONDITION_NOTIFY(UIX_AttributeSet, Health, COND_None, REPNOTIFY_Always);

	DOREPLIFETIME_CONDITION_NOTIFY(UIX_AttributeSet, MaxHealth, COND_None, REPNOTIFY_Always);

	DOREPLIFETIME_CONDITION_NOTIFY(UIX_AttributeSet, Stamina, COND_None, REPNOTIFY_Always);

	DOREPLIFETIME_CONDITION_NOTIFY(UIX_AttributeSet, MaxStamina, COND_None, REPNOTIFY_Always);

	DOREPLIFETIME_CONDITION_NOTIFY(UIX_AttributeSet, Mana, COND_None, REPNOTIFY_Always);
	
	DOREPLIFETIME_CONDITION_NOTIFY(UIX_AttributeSet, MaxMana, COND_None, REPNOTIFY_Always);

}

void UIX_AttributeSet::PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue)
{
	Super::PreAttributeChange(Attribute, NewValue);

	// Clamp CurrentValue here. This runs for BOTH permanent changes
	// and temporary modifier changes � it's the universal safety net.

	if(Attribute == GetHealthAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.f, GetMaxHealth());
	}
	
	else if(Attribute == GetStaminaAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.f, GetMaxStamina());
	}
	
}



void UIX_AttributeSet::SetEffectProperties(const FGameplayEffectModCallbackData& Data, FEffectProperties& Props)
{
	Props.EffectContextHandle = Data.EffectSpec.GetContext();
	Props.SourceASC = Props.EffectContextHandle.GetOriginalInstigatorAbilitySystemComponent();

	if (IsValid(Props.SourceASC) && Props.SourceASC->AbilityActorInfo.IsValid() && Props.SourceASC->AbilityActorInfo->AvatarActor.IsValid())
	{
		Props.SourceAvatarActor = Props.SourceASC->AbilityActorInfo->AvatarActor.Get();
		Props.SourceController = Props.SourceASC->AbilityActorInfo->PlayerController.Get();
		if (Props.SourceController == nullptr && Props.SourceAvatarActor != nullptr)
		{
			if (const APawn* Pawn = Cast<APawn>(Props.SourceAvatarActor))
			{
				Props.SourceController = Pawn->GetController();
			}
		}
		if (Props.SourceController)
		{
			ACharacter* SourceCharacter = Cast<ACharacter>(Props.SourceController->GetPawn());
		}
	}

	if (Data.Target.AbilityActorInfo.IsValid() && Data.Target.AbilityActorInfo->AvatarActor.IsValid())
	{
		Props.TargetAvatarActor = Data.Target.AbilityActorInfo->AvatarActor.Get();
		Props.TargetController = Data.Target.AbilityActorInfo->PlayerController.Get();
		Props.TargetCharacter = Cast<ACharacter>(Props.TargetAvatarActor);
		Props.TargetASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(Props.TargetAvatarActor);
	}
}

void UIX_AttributeSet::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data)
{
	Super::PostGameplayEffectExecute(Data);
	// We'll build this out fully in Section 3 Part 2 and Section 7
   // (this is where damage->death logic and UI broadcast hooks live)
	FEffectProperties Props;
	SetEffectProperties(Data, Props);
	if (Data.EvaluatedData.Attribute == GetDamageAttribute())
	{
		// Read how much damage came in, then immediately zero the meta attribute
		const float LocalDamage = GetDamage();
		SetDamage(0.f);

		if (LocalDamage > 0.f)
		{
			// Apply it to real Health, clamped to valid range.
			const float NewHealth = FMath::Clamp(
				GetHealth() - LocalDamage, 0.f, GetMaxHealth());
			SetHealth(NewHealth);

			// Death detection — the hook we promised in Part 1.
			// We'll flesh out the death response fully in Section 7.
			if (NewHealth <= 0.f)
			{
				// e.g. broadcast an OnDeath delegate, grant a "Dead" tag, etc.
				UE_LOG(LogTemp, Warning, TEXT("%s has died."),
					*Data.Target.GetAvatarActor()->GetName());
			}
		}
	}
}

void UIX_AttributeSet::OnRep_Health(const FGameplayAttributeData& OldHealth) const 
{
	// GAMEPLAYATTRIBUTE_REPNOTIFY For Inform ASC of the change So it can do Under the hood Bookkeeping of networking 
	GAMEPLAYATTRIBUTE_REPNOTIFY(UIX_AttributeSet, Health, OldHealth);
}

void UIX_AttributeSet::OnRep_MaxHealth(const FGameplayAttributeData& OldMaxHealth) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UIX_AttributeSet, MaxHealth, OldMaxHealth);
}

void UIX_AttributeSet::OnRep_Stamina(const FGameplayAttributeData& OldStamina) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UIX_AttributeSet, Stamina, OldStamina);	
}

void UIX_AttributeSet::OnRep_MaxStamina(const FGameplayAttributeData& OldMaxStamina) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UIX_AttributeSet, MaxStamina, OldMaxStamina);
}

void UIX_AttributeSet::OnRep_Mana(const FGameplayAttributeData& OldMana) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UIX_AttributeSet, Mana, OldMana);
}

void UIX_AttributeSet::OnRep_MaxMana(const FGameplayAttributeData& OldMaxMana) const
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UIX_AttributeSet, MaxMana, OldMaxMana);
}


