// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PlayerWeaponBase.h"
#include "PlayerManaCore.generated.h"

UCLASS()
class GW_API APlayerManaCore : public APlayerWeaponBase
{
	GENERATED_BODY()
	
public: 
	APlayerManaCore();
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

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

};
