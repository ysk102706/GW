// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BeamObject.generated.h"

UCLASS()
class GW_API ABeamObject : public AActor
{
	GENERATED_BODY()
	
public:	
	ABeamObject(); 
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; 
	
	void StartAttack(AActor* Caster, FVector Direction, float Length, float Duration, float Interval);

private: 
	void Attack(); 

	FVector Start; 
	FVector End; 

	FTimerHandle AttackTimerHandle; 
	FTimerHandle BeamTimerHandle; 

	FCollisionShape Shape;
	FCollisionQueryParams CQP;

	UPROPERTY(EditAnywhere)
	float Radius; 

};
