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
	int SampleCount; 

	FTransform SwordTransform;

	FBladeData() = default; 
	FBladeData(float _Forte, float _Interval, int _SampleCount, const FTransform& _Transform)
		: Forte(_Forte), Interval(_Interval), SampleCount(_SampleCount), SwordTransform(_Transform) {}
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
	AActor* GetOwner(); 
	UFUNCTION(BlueprintNativeEvent)
	FBladeData GetBladeData();

};
