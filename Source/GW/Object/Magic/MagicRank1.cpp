// Fill out your copyright notice in the Description page of Project Settings.


#include "MagicRank1.h"

bool UMagicRank1::TryMagicCast(ACharacterBase* Caster, ACharacterBase* Target, const FMagicData& Data)
{ 
	if (Data.CircleType == ECircleType::Substance) return CircleSubstance(Caster, Data); 

	return false;
}

bool UMagicRank1::CircleSubstance(ACharacterBase* Caster, const FMagicData& Data)
{
	if (Data.Detail > 3) return false; 

	if (Data.Detail == 0) Line(Caster, Data); 
	else if (Data.Detail == 1) Cuboid(Caster, Data); 
	else if (Data.Detail == 2) Octahedron(Caster, Data); 
	else if (Data.Detail == 3) Sphere(Caster, Data); 

	return true; 
}

void UMagicRank1::Line(ACharacterBase* Caster, const FMagicData& Data)
{
}

void UMagicRank1::Cuboid(ACharacterBase* Caster, const FMagicData& Data)
{
}

void UMagicRank1::Octahedron(ACharacterBase* Caster, const FMagicData& Data)
{
}

void UMagicRank1::Sphere(ACharacterBase* Caster, const FMagicData& Data)
{
}
