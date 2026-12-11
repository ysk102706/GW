// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MagicRankBase.h"
#include "MagicRank1.generated.h"

UCLASS()
class GW_API UMagicRank1 : public UMagicRankBase 
{
	GENERATED_BODY()

public:
	virtual bool TryMagicCast(class ACharacterBase* Caster, class ACharacterBase* Target, const FMagicData& Data) override;

private:
	bool CircleSubstance(class ACharacterBase* Caster, const FMagicData& Data);

	void Line(class ACharacterBase* Caster, const FMagicData& Data); 
	void Cuboid(class ACharacterBase* Caster, const FMagicData& Data); 
	void Octahedron(class ACharacterBase* Caster, const FMagicData& Data); 
	void Sphere(class ACharacterBase* Caster, const FMagicData& Data); 

};
