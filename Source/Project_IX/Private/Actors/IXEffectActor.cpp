// Fill out your copyright notice in the Description page of Project Settings.


#include "Actors/IXEffectActor.h"

#include "AbilitySystemComponent.h"
#include "AbilitySystemInterface.h"
#include "AbilitySystem/AttributSets/IX_AttributeSet.h"
#include "Components/SphereComponent.h"


AIXEffectActor::AIXEffectActor()
{
	PrimaryActorTick.bCanEverTick = false;
	
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>("Mesh");
	SetRootComponent(Mesh);
	
	Sphere = CreateDefaultSubobject<USphereComponent>("Sphere");
	Sphere->SetupAttachment(GetRootComponent());
	
}

void AIXEffectActor::OnOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	//TODO : Change in to the Gameplay Effect When Learn 
	
	if (IAbilitySystemInterface* ASCInterface = Cast<IAbilitySystemInterface>(OtherActor))
	{
		const UIX_AttributeSet* AuraAttributeSet = Cast<UIX_AttributeSet>(ASCInterface->GetAbilitySystemComponent()->GetAttributeSet(UIX_AttributeSet::StaticClass()));

		UIX_AttributeSet* MutableAuraAttributeSet = const_cast<UIX_AttributeSet*>(AuraAttributeSet);
		MutableAuraAttributeSet->SetHealth(AuraAttributeSet->GetHealth() + 25.f);
		Destroy();
	}     
	
}

void AIXEffectActor::EndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	
}

void AIXEffectActor::BeginPlay()
{
	Super::BeginPlay();
	
	Sphere->OnComponentBeginOverlap.AddDynamic(this, &AIXEffectActor::OnOverlap);
	Sphere->OnComponentEndOverlap.AddDynamic(this, &AIXEffectActor::EndOverlap);
	
}

