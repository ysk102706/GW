// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"  
#include "../Object/Magic/MagicRankBase.h" 
#include "MagicSystem.generated.h"

UCLASS()
class GW_API UMagicSystem : public UWorldSubsystem 
{
	GENERATED_BODY()

public: 
	virtual void Initialize(FSubsystemCollectionBase& Collection) override; 

	bool TryMagicCast(int Rank, class ACharacterBase* Caster, class ACharacterBase* Target, const FMagicData& Data); 

private: 
	UPROPERTY() 
	TArray<UMagicRankBase*> MagicRank_List; 

};
