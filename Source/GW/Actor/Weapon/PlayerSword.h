// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PlayerWeaponBase.h" 
#include "../../Interface/Sword.h" 
#include "PlayerSword.generated.h"

UCLASS()
class GW_API APlayerSword : public APlayerWeaponBase, public ISword 
{
	GENERATED_BODY()
	
public: 
	APlayerSword();
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override; 

	virtual AActor* GetOwner_Implementation() override;
	virtual FBladeData GetBladeData_Implementation() override; 
	void ActiveAttack(bool Value); 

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
	UPROPERTY(EditAnywhere) 
	float Forte; 
	UPROPERTY(EditAnywhere)
	float Interval; 
	float AdditionalInterval; 
	UPROPERTY(EditAnywhere) 
	int SampleCount; 

	UPROPERTY() 
	class USwordSystem* SwordSystem; 
	FSwordHandle SwordHandle; 

	UPROPERTY(EditAnywhere) 
	class UAnimMontage* AM_AttackTest; 
	UPROPERTY(EditAnywhere) 
	class UAnimMontage* AM_AttackMoveTest; 

};
