// Fill out your copyright notice in the Description page of Project Settings.


#include "BaseClasses/BasePlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Camera/CameraActor.h"
#include "IX_UI/Extra/ConsumableTypes.h"
#include "GameplayTagContainer.h"
#include "InputActionValue.h"
#include "IX_UI/Widgets/Consumable/Widget_ConsumableSelector.h"
#include "IX_UI/IX_UISubsystem.h"
#include "IXProjectSettings/PIXGameUserSettings.h"
#include "Components/InputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "IXInterface/EnemyInterface.h"

ABasePlayerController::ABasePlayerController()
{
	bReplicates = true;                         
}


void ABasePlayerController::BeginPlay()
{
	Super::BeginPlay();


	TArray<AActor*>FoundCamera;
	UGameplayStatics::GetAllActorsOfClassWithTag(this, ACameraActor::StaticClass(),FName("Default"),FoundCamera);

	if (!FoundCamera.IsEmpty())
	{
		SetViewTarget(FoundCamera[0]);
	}
	
	UPIXGameUserSettings* GameUserSettings = UPIXGameUserSettings::Get();
	
	if (GameUserSettings->GetLastCPUBenchmarkResult() == -1.f || GameUserSettings->GetLastGPUBenchmarkResult() == -1.f)
	{
		GameUserSettings->RunHardwareBenchmark();
		GameUserSettings->ApplyHardwareBenchmarkResults();
	}
	
	//SettingUp Enhanced Inputs
	check(PIXMappingContext);
	
	UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer());
    	check(Subsystem);
    	Subsystem->AddMappingContext(PIXMappingContext, 0);
    
    	bShowMouseCursor = false;
    	DefaultMouseCursor = EMouseCursor::Default;
    
    	
	
}

void ABasePlayerController::PlayerTick(float DeltaTime)
{
	Super::PlayerTick(DeltaTime);
}


void ABasePlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	if(UEnhancedInputComponent* EIC = CastChecked<UEnhancedInputComponent>(InputComponent.Get()))
	{
		EIC->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ABasePlayerController::Move);
		EIC->BindAction(LookAction, ETriggerEvent::Triggered, this, &ABasePlayerController::Look);	

		/* 
		EIC->BindAction(JumpAction, ETriggerEvent::Started, this, GetCharacter()->Jump());
		EIC->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);
		
		EIC->BindAction(AttackInputAction, ETriggerEvent::Triggered,
			this, &ABasePlayerCharacter	::Input_Attack_Pressed);
		*/
	}

}


void ABasePlayerController::EnsureConsumableSelectorCreated()
{
    if (ConsumableSelectorWidget || ConsumableSelectorClass.IsNull()) return;

    UClass* SelectorClass = ConsumableSelectorClass.LoadSynchronous();
    if (!SelectorClass) return;

    ConsumableSelectorWidget = CreateWidget<UWidget_ConsumableSelector>(this, SelectorClass);
    if (!ConsumableSelectorWidget) return;

    // Wire delegates
    ConsumableSelectorWidget->OnConsumableConfirmed.AddDynamic(
        this, &ABasePlayerController::OnConsumableConfirmed);
    ConsumableSelectorWidget->OnConsumableUsed.AddDynamic(
        this, &ABasePlayerController::OnConsumableUsed);

    // ── Build runtime items from data assets ──────────────────────────
    TArray<FConsumableRuntimeData> RuntimeItems;

    for (const FConsumableSlotConfig& Config : ConsumableSlotConfigs)
    {
        if (Config.ItemData.IsNull()) continue;

        // LoadSynchronous is fine here — called once at startup, small assets
        UConsumableItemData* Asset = Config.ItemData.LoadSynchronous();
        if (!Asset) continue;

        // MakeRuntimeData is the helper we put on the data asset
        FConsumableRuntimeData RuntimeData = Asset->MakeRuntimeData(Config.InitialCount);
        RuntimeItems.Add(RuntimeData);
    }

    if (RuntimeItems.IsEmpty())
    {
        UE_LOG(LogTemp, Warning, TEXT("[Consumable] No valid items in ConsumableSlotConfigs!"));
        return;
    }

    ConsumableSelectorWidget->InitializeItems(RuntimeItems);
}

void ABasePlayerController::Move(const FInputActionValue& Value) 
{
	// input is a Vector2D
	FVector2D MovementVector = Value.Get<FVector2D>();
	
	
		// find out which way is forward
	const FRotator Rotation = this->GetControlRotation();
	const FRotator YawRotation(0, Rotation.Yaw, 0);

		// get forward vector
	const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);

	// get right vector 
	const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

	// add movement 
	if (APawn* ControlledPawn = Cast<APawn>(this->GetPawn()))
	{
		ControlledPawn->AddMovementInput(ForwardDirection, MovementVector.Y);
		ControlledPawn->AddMovementInput(RightDirection, MovementVector.X);
	}
	
}

void ABasePlayerController::Look(const FInputActionValue& Value)
{
	// input is a Vector2D
	FVector2D LookAxisVector = Value.Get<FVector2D>();
	if (this)
	{
		AddYawInput(LookAxisVector.X);
		AddPitchInput(LookAxisVector.Y);
	}
}

void ABasePlayerController::CursorTrace()
{
	FHitResult CursorHitResult;
	GetHitResultUnderCursor(ECC_Visibility, false ,CursorHitResult);
	if (!CursorHitResult.bBlockingHit) return;
	
	LastActor = ThisActor;
	ThisActor = CursorHitResult.GetActor();
	
	/**
	 * Line trace from cursor. There are several scenarios:
	 *  A. LastActor is null && ThisActor is null
	 *		- Do nothing
	 *	B. LastActor is null && ThisActor is valid
	 *		- Highlight ThisActor
	 *	C. LastActor is valid && ThisActor is null
	 *		- UnHighlight LastActor
	 *	D. Both actors are valid, but LastActor != ThisActor
	 *		- UnHighlight LastActor, and Highlight ThisActor
	 *	E. Both actors are valid, and are the same actor
	 *		- Do nothing
	 */

	if (LastActor == nullptr)
	{
		if (ThisActor != nullptr)
		{
			// Case B
			ThisActor->HightLightActor();
		}
		else
		{
			// Case A - both are null, do nothing
		}
	}
	else // LastActor is valid
	{
		if (ThisActor == nullptr)
		{
			// Case C
			LastActor->UnhightLightActor();
		}
		else // both actors are valid
		{
			if (LastActor != ThisActor)
			{
				// Case D
				LastActor->UnhightLightActor();
				ThisActor->HightLightActor();
			}
			else
			{
				// Case E - do nothing
			}
		}
	}
}


UWidget_ConsumableSelector* ABasePlayerController::GetConsumableSelector() const
{
    return ConsumableSelectorWidget;
}

// ── Delegate receivers ────────────────────────────────────────────────────────

void ABasePlayerController::OnConsumableConfirmed(const FConsumableRuntimeData& Item)
{
    UE_LOG(LogTemp, Log, TEXT("[Consumable] Confirmed: %s"), *Item.ItemID.ToString());
	
}

void ABasePlayerController::OnConsumableUsed(const FConsumableRuntimeData& Item)
{
    UE_LOG(LogTemp, Log, TEXT("[Consumable] Used: %s  Type: %d"),
        *Item.ItemID.ToString(), (int32)Item.Type);

    switch (Item.Type)
    {
    case EConsumableType::Herb:
        // Cast<ADurgaCharacter>(GetPawn())->ApplyHeal(Item.HealAmount);
        break;
    case EConsumableType::Fruit:
        // Cast<ADurgaCharacter>(GetPawn())->ApplyBuff(FruitBuffTag);
        break;
    case EConsumableType::Throwable:
        // Cast<ADurgaCharacter>(GetPawn())->EnterThrowMode(Item);
        break;
    default:
        break;
    }
}

// ── Input handlers ────────────────────────────────────────────────────────────

void ABasePlayerController::Handle_Tab_Pressed()
{
    if (GetWorldTimerManager().IsTimerActive(TabHoldTimerHandle)) return;

    bTabHoldDetected = false;

    GetWorldTimerManager().SetTimer(
        TabHoldTimerHandle,
        [this]()
        {
            bTabHoldDetected = true;
            // Blueprint pushes + activates the widget via CommonUI stack
            OnHoldDetected();
        },
        0.2f,
        false);
}

void ABasePlayerController::Handle_Tab_Released()
{
    GetWorldTimerManager().ClearTimer(TabHoldTimerHandle);

    UIX_UISubsystem* UI = UIX_UISubsystem::Get(this);
    UWidget_ConsumableSelector* Sel = UI ? UI->GetConsumableSelector() : nullptr;

    if (bTabHoldDetected)
    {
        // Hold release — confirm whatever is selected, use it, close
        if (Sel && Sel->IsSelectorOpen())
        {
            Sel->ConfirmSelection();
            Sel->UseConfirmedItem(); // renamed from UseSelectedItem
        }
        OnHoldReleased(); // BP pops the widget off the CommonUI stack
    }
    else
    {
        // Quick tap — use last confirmed item, selector never opened
        if (Sel) Sel->UseConfirmedItem();
    }

    bTabHoldDetected = false;
}

void ABasePlayerController::Handle_ScrollNext()
{
    if (!ConsumableSelectorWidget || !ConsumableSelectorWidget->IsSelectorOpen()) return;
    ConsumableSelectorWidget->ScrollNext();
}

void ABasePlayerController::Handle_ScrollPrev()
{
    if (!ConsumableSelectorWidget || !ConsumableSelectorWidget->IsSelectorOpen()) return;
    ConsumableSelectorWidget->ScrollPrev();
}

