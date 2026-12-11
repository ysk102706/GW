// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PlayerWeaponBase.h" 
#include "../../SubSystem/MagicSystem.h" 
#include "PlayerManaCore.generated.h"

UCLASS()
class GW_API APlayerManaCore : public APlayerWeaponBase
{
	GENERATED_BODY()
	
public: 
	APlayerManaCore();
	virtual void BeginPlay() override; 
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; 
	virtual void Tick(float DeltaTime) override;
	virtual void InputSetup() override; 

protected:
	virtual void Basic_1() override; 
	virtual void Basic_2() override; 
	virtual void Basic_3() override; 

	virtual void Combination_1() override; 
	virtual void Combination_2() override; 
	virtual void Combination_3() override; 
	virtual void Combination_4() override; 
	virtual void Combination_5() override; 
	virtual void Combination_6() override;  

private: 
	UFUNCTION() 
	void OnCastMagic(const FInputActionValue& Value); 
	UFUNCTION() 
	void OnCastMagicEnd(const FInputActionValue& Value); 
	void CastStart(); 
	void CastEnd(); 

	UPROPERTY()
	class UMagicSystem* MagicSystem; 

	UPROPERTY(EditAnywhere)
	class UInputMappingContext* IMC_CastMagic;
	UPROPERTY(EditAnywhere)
	class UInputAction* IA_CastMagic; 

	int MagicRank; 
	int CastStep; 
	FMagicData MagicData; 
	
};
