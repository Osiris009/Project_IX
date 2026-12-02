

#include "BaseClasses/IXPlayerCharacter.h"

#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"

#include "AbilitySystem/IXAbilitySystemComponent.h"
#include "GameplayAbilitySpec.h"
#include "AbilitySystem/PIXPlayerState.h"
#include "AbilitySystem/AttributSets/IX_AttributeSet.h"
#include "BaseClasses/BasePIXHUDClass.h"
#include "BaseClasses/BasePlayerController.h"


AIXPlayerCharacter::AIXPlayerCharacter()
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
	
	// Replication Mode:
	// - Full:    Replicate all GEs to all clients (for player-controlled characters)
	// - Mixed:   Only replicate GEs to owning client (used with PlayerState ASC pattern)
	// - Minimal: Don't replicate GEs to any clients (for AI, minions)
	 
}


// Called on the SERVER when a controller possesses this character
void AIXPlayerCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	// Server GAS init
	InitGas();
	// Grant abilities, but only on the server
	GrantDefaultAbilities();
}


// Called on the OWNING CLIENT when PlayerState replicates down
void AIXPlayerCharacter::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();
	// Client GAS init
	InitGas();
}
  


void AIXPlayerCharacter::InitGas()
{
	APIXPlayerState* PS = GetPlayerState<APIXPlayerState>();
	if (!PS) return;

	// Cache the pointer to the ASC from PlayerState
	AbilitySystemComponent = PS->GetAbilitySystemComponent();
	AttributeSet = PS->GetAttributeSet();

	// This call tells the ASC who owns it (PlayerState) and who
	// is the visible avatar in the world (this Character).
	// GAS uses both internally � Owner for replication,
	// Avatar for targeting and animations.
	if (!AbilitySystemComponent) return;

	AbilitySystemComponent->InitAbilityActorInfo(PS, this);
	
	if(ABasePlayerController* PlayerController = Cast<ABasePlayerController>(GetController()))
	{
		if(ABasePIXHUDClass* PlayerHUD = Cast<ABasePIXHUDClass>(PlayerController->GetHUD()))
		{
			PlayerHUD->InitPlayerHud(PlayerController,PS,AbilitySystemComponent,AttributeSet);
		}
	}
	

}

void AIXPlayerCharacter::GrantDefaultAbilities()
{
	// Only grant on server � GAS replicates ability specs to clients
	if (!HasAuthority() || !AbilitySystemComponent) return;


	for (const TSubclassOf<UGameplayAbility>& AbilityClass : DefaultAbilities)
	{
		if (!AbilityClass) continue;

		// FGameplayAbilitySpec is a handle to an ability instance.
		// It stores the class, level, and how it was activated.
		// Binding input is done here via the InputID parameter.
		FGameplayAbilitySpec AbilitySpec(AbilityClass, 1);
		AbilitySystemComponent->GiveAbility(AbilitySpec);
	}
}

// Called when the game starts or when spawned
void AIXPlayerCharacter::BeginPlay()
{
	Super::BeginPlay();
	
}


void AIXPlayerCharacter::Input_Attack_Pressed()
{
	
}

// Called every frame
void AIXPlayerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}


