// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h" 
#include "../../Utility/EnumUtility.h" 
#include "MagicRankBase.generated.h"

USTRUCT() 
struct FMagicData
{ 
	GENERATED_BODY() 

public: 
	ECircleType CircleType; 
	int Detail; 
	EElementalType Elemental; 
	FVector Direction; 

	FMagicData() = default; 
	FMagicData(ECircleType _CircleType, int _Detail, EElementalType _Elemental, FVector _Direction)
		: CircleType(_CircleType), Detail(_Detail), Elemental(_Elemental), Direction(_Direction) {} 

};

UCLASS()
class GW_API UMagicRankBase : public UObject
{
	GENERATED_BODY()
	
public: 
	virtual bool TryMagicCast(class ACharacterBase* Caster, class ACharacterBase* Target, const FMagicData& Data) { return false; }

};
