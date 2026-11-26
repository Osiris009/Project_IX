// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "IX_UI/Widgets/Consumable/ConsumableItemData.h"
#include "InputActionValue.h"
#include "BasePlayerController.generated.h"


class UInputMappingContext;
class UInputAction;
class UWidget_ConsumableSelector;
class IEnemyInterface;

// Add this struct above the class — pairs an asset with its initial count
USTRUCT(BlueprintType)
struct FConsumableSlotConfig
{
	GENERATED_BODY()

	// Assign DA_Herb / DA_Fruit / DA_Throwable here in BP defaults
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSoftObjectPtr<UConsumableItemData> ItemData;

	// Starting count — override from inventory later via UpdateItemCounts
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	int32 InitialCount = 0;
};




UCLASS()
class  ABasePlayerController : public APlayerController
{
	GENERATED_BODY()
	
public:
	
	ABasePlayerController();
	
	// ── Selector access ───────────────────────────────────────────────────
	UFUNCTION(BlueprintPure, Category = "Consumable|Input")
	UWidget_ConsumableSelector* GetConsumableSelector() const;

	// ── Delegate receivers ────────────────────────────────────────────────
	// Updated to FConsumableRuntimeData — matches new selector delegates
	UFUNCTION()
	void OnConsumableConfirmed(const FConsumableRuntimeData& Item);

	UFUNCTION()
	void OnConsumableUsed(const FConsumableRuntimeData& Item);

	// ── Input handlers (called from Enhanced Input bindings or BP) ────────
	UFUNCTION(BlueprintCallable, Category = "Consumable|Input")
	void Handle_Tab_Pressed();

	UFUNCTION(BlueprintCallable, Category = "Consumable|Input")
	void Handle_Tab_Released();

	
	UFUNCTION(BlueprintCallable, Category = "Consumable|Input")
	void Handle_ScrollNext();

	UFUNCTION(BlueprintCallable, Category = "Consumable|Input")
	void Handle_ScrollPrev();

	

	// ── Blueprint events ──────────────────────────────────────────────────
	UFUNCTION(BlueprintImplementableEvent, Category = "Consumable|Input")
	void OnHoldDetected();

	UFUNCTION(BlueprintImplementableEvent, Category = "Consumable|Input")
	void OnHoldReleased();

	UPROPERTY(Transient)
	TObjectPtr<UWidget_ConsumableSelector> ConsumableSelectorWidget;
	
	// Set these in BP_DurgaPlayerController Class Defaults
	UPROPERTY(EditDefaultsOnly, Category = "Consumable|Config")
	TArray<FConsumableSlotConfig> ConsumableSlotConfigs;
	
protected:

	virtual void BeginPlay() override;
	virtual void PlayerTick(float DeltaTime) override;
	
	// Called to bind functionality to input
	virtual void SetupInputComponent() override;
	
	UPROPERTY(EditDefaultsOnly, Category = "Consumable|Config")
	TSoftClassPtr<UWidget_ConsumableSelector> ConsumableSelectorClass;

	void EnsureConsumableSelectorCreated();

	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);
	
	// Maps our Input Action to an ability activation by tag
	void Input_Attack_Pressed();
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* MoveAction;

	/** Look Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputAction> LookAction;

	/** Jump Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputAction> JumpAction;

	/** Sprint Input Action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputAction> SprintAction;

	/** Attack Input Action */
	UPROPERTY(EditDefaultsOnly, Category = "Input", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputAction> AttackInputAction;
	
private:
	FTimerHandle TabHoldTimerHandle;
	bool         bTabHoldDetected = false;
	
	UPROPERTY(EditAnywhere, Category = "Input")
	TObjectPtr<UInputMappingContext> PIXMappingContext;
	
	//This function was used in S.U. Topdown RPG curse which I don't need but writing because i like to code or maybe when 
	//I think to convert it into top down then maybe I'll use it 
	
	UFUNCTION()
	void CursorTrace();
	
	TScriptInterface<IEnemyInterface>LastActor;
	TScriptInterface<IEnemyInterface>ThisActor;
	
	
	
};
