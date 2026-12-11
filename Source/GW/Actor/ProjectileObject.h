// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ProjectileObject.generated.h"

UCLASS()
class GW_API AProjectileObject : public AActor
{
	GENERATED_BODY()
	
public:	
	AProjectileObject();
	virtual void BeginPlay() override; 
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void Tick(float DeltaTime) override; 

	void DelayShot(AActor* Caster, float _Time, FVector _Direction, float _Speed); 

private: 
	UPROPERTY() 
	class UProjectileMovementComponent* MovementComponent; 

	FTimerHandle ShotTimerHandle; 
	FVector LastLocation; 

	FCollisionShape Shape;
	FCollisionQueryParams CQP; 

	UPROPERTY(EditAnywhere) 
	float Radius; 

	float Time; 
	FVector Direction; 
	float Speed; 

};
