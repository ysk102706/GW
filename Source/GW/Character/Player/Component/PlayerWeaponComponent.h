// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PlayerComponentBase.h" 
#include "InputAction.h" 
#include "PlayerWeaponComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class GW_API UPlayerWeaponComponent : public UPlayerComponentBase 
{
	GENERATED_BODY()

public:	
	UPlayerWeaponComponent();
	virtual void InitializeComponent() override;
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	class APlayerWeaponBase* GetWeapon() { return CurrentWeapon; } 

	void BasicSkillForceEnd() { OnWeaponBasicSkillEnd(FInputActionValue()); }

protected:
	virtual void InputSetup(class UEnhancedInputComponent* EIC) override;

private: 
	void OnWeaponBasicSkillStart(const FInputActionValue& Value); 
	void OnWeaponAttackDirection(const FInputActionValue& Value); 
	void OnWeaponBasicSkillEnd(const FInputActionValue& Value); 
	void OnChangeWeapon(const FInputActionValue& Value); 

	UPROPERTY(EditAnywhere) 
	TArray<TSubclassOf<class APlayerWeaponBase>> WeaponClass_List; 
	UPROPERTY() 
	TArray<class APlayerWeaponBase*> WeaponObject_List; 

	UPROPERTY() 
	class APlayerWeaponBase* CurrentWeapon; 

	FVector2D AttackDirection; 
	UPROPERTY(EditAnywhere) 
	float AttackDirectionRate; 

	UPROPERTY(EditAnywhere) 
	class UMaterialParameterCollection* MPC;

};
