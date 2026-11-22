// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h" 
#include "../Interface/Sword.h" 
#include "SwordSystem.generated.h" 

USTRUCT() 
struct FSwordData
{ 
	GENERATED_BODY() 

public: 
	TScriptInterface<ISword> Object; 
	bool bActive; 

	FBladeData LastBladeData; 

	FCollisionQueryParams CQP; 

	FSwordData() {} 
	FSwordData(const TScriptInterface<ISword>& _Object, bool _bActive = false, FBladeData _LastBladeData = FBladeData(), FCollisionQueryParams _CQP = FCollisionQueryParams())
		: Object(_Object), bActive(_bActive), LastBladeData(_LastBladeData), CQP(_CQP) {} 
};

UCLASS()
class GW_API USwordSystem : public UTickableWorldSubsystem
{
	GENERATED_BODY()
	
public: 
	virtual TStatId GetStatId() const override { RETURN_QUICK_DECLARE_CYCLE_STAT(USwordSystem, STATGROUP_Tickables); }

	virtual bool IsTickable() const override { return /*bool(ActiveCount) &&*/ true; } 
	virtual void Tick(float DeltaTime) override;

	void RegistSword(FSwordHandle& Handle, UObject* Object); 

	void ActiveSword(const FSwordHandle& Handle); 
	void DeactiveSword(const FSwordHandle& Handle); 

private: 
	void AttackCheck(const FBladeData& BladeData, const FTransform& Transform, const FCollisionShape& Shape, FCollisionQueryParams& CQP);

	UPROPERTY() 
	TArray<FSwordData> Sword_List; 

	int ActiveCount; 
	TArray<FSwordHandle> ActiveSword_List; 

};
