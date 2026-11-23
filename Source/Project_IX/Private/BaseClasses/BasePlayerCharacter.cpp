

#include "BaseClasses/BasePlayerCharacter.h"

#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"

#include "AbilitySystem/PIXAbilitySystemComponent.h"
#include "GameplayAbilitySpec.h"
#include "AbilitySystem/PIXPlayerState.h"
#include "AbilitySystem/AttributSets/AS_CharacterAttributs.h"




ABasePlayerCharacter::ABasePlayerCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	// Create a camera boom (pulls in towards the player if there is a collision)
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 400.0f; // The camera follows at this distance behind the character	
	CameraBoom->bUsePawnControlRotation = true; // Rotate the arm based on the controller

	// Create a follow camera
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName); // Attach the camera to the end of the boom and let the boom adjust to match the controller orientation
	FollowCamera->bUsePawnControlRotation = false; // Camera does not rotate relative to arm

	// Create the Ability System Component
	

	// Replication Mode:
	// - Full:    Replicate all GEs to all clients (for player-controlled characters)
	// - Mixed:   Only replicate GEs to owning client (used with PlayerState ASC pattern)
	// - Minimal: Don't replicate GEs to any clients (for AI, minions)
	
}

UAbilitySystemComponent* ABasePlayerCharacter::GetAbilitySystemComponent() const
{
	return PIXAbilitySystemComponent;
}

// Called on the SERVER when a controller possesses this character
void ABasePlayerCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	// Server GAS init
	InitGas();
	// Grant abilities, but only on the server
	GrantDefaultAbilities();
}


// Called on the OWNING CLIENT when PlayerState replicates down
void ABasePlayerCharacter::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();
	// Client GAS init
	InitGas();
}
  


void ABasePlayerCharacter::InitGas()
{
	APIXPlayerState* PS = GetPlayerState<APIXPlayerState>();
	if (!PS) return;

	// Cache the pointer to the ASC from PlayerState
	PIXAbilitySystemComponent = PS->GetPIXAbilitySystemComponent();
	ChAttributeSet = PS->GetAttributeSet();

	// This call tells the ASC who owns it (PlayerState) and who
   // is the visible avatar in the world (this Character).
   // GAS uses both internally � Owner for replication,
   // Avatar for targeting and animations.
	PIXAbilitySystemComponent->InitAbilityActorInfo(PS, this);

}

void ABasePlayerCharacter::GrantDefaultAbilities()
{
	// Only grant on server � GAS replicates ability specs to clients
	if (!HasAuthority() || !PIXAbilitySystemComponent) return;


	for (const TSubclassOf<UGameplayAbility>& AbilityClass : DefaultAbilities)
	{
		if (!AbilityClass) continue;

		// FGameplayAbilitySpec is a handle to an ability instance.
		// It stores the class, level, and how it was activated.
		// Binding input is done here via the InputID parameter.
		FGameplayAbilitySpec AbilitySpec(AbilityClass, 1);
		PIXAbilitySystemComponent->GiveAbility(AbilitySpec);
	}
}

// Called when the game starts or when spawned
void ABasePlayerCharacter::BeginPlay()
{
	Super::BeginPlay();
	
}



void ABasePlayerCharacter::Input_Attack_Pressed()
{
	if (!PIXAbilitySystemComponent) return;

	// Activate by tag � this is the preferred AAA pattern.
	// You don't hardcode a class reference; you ask GAS to
	// activate whatever ability has this tag.
	FGameplayTagContainer TagContainer;
	TagContainer.AddTag(
		FGameplayTag::RequestGameplayTag(FName("Ability.Attack.Melee")));

	PIXAbilitySystemComponent->TryActivateAbilitiesByTag(TagContainer);
}

// Called every frame
void ABasePlayerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input

