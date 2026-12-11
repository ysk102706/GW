// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MagicRankBase.h"
#include "MagicRank0.generated.h"

UCLASS()
class GW_API UMagicRank0 : public UMagicRankBase 
{
	GENERATED_BODY()
	
public: 
	UMagicRank0(); 
	virtual bool TryMagicCast(class ACharacterBase* Caster, class ACharacterBase* Target, const FMagicData& Data) override; 

private: 
	bool CircleNone(class ACharacterBase* Caster, const FMagicData& Data); 

	void ManaBullet(class ACharacterBase* Caster, const FMagicData& Data);
	void ManaBarrier(class ACharacterBase* Caster, const FMagicData& Data);
	void AbsoluteArea(class ACharacterBase* Caster, const FMagicData& Data); 

	UPROPERTY(EditAnywhere) 
	TSubclassOf<class AProjectileObject> ProjectileTest; 
	UPROPERTY(EditAnywhere) 
	TSubclassOf<class ABeamObject> BeamTest; 
	
};
