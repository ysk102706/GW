// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "Sword.generated.h"

using FSwordHandle = UINT64; 

USTRUCT(BlueprintType)
struct FBladeData
{
	GENERATED_BODY()

public:
	float Forte;
	float Interval;

	FTransform SwordTransform;

	FBladeData() {} 
	FBladeData(float _Forte, float _Interval, const FTransform& _Transform)
		: Forte(_Forte), Interval(_Interval), SwordTransform(_Transform) {} 
}; 

UINTERFACE(MinimalAPI)
class USword : public UInterface
{
	GENERATED_BODY()
};

class GW_API ISword
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintNativeEvent) 
	FBladeData GetBladeData(); 

};
