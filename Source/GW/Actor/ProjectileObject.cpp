// Fill out your copyright notice in the Description page of Project Settings.


#include "ProjectileObject.h" 
#include "GameFramework/ProjectileMovementComponent.h" 

#include "../Interface/Hitable.h" 

AProjectileObject::AProjectileObject()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = false;

	MovementComponent = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("MovementComponent")); 
	MovementComponent->ProjectileGravityScale = 0.0f; 
	MovementComponent->MaxSpeed = 100000.0f; 

	InitialLifeSpan = 15.0f; 
}

void AProjectileObject::BeginPlay()
{
	Super::BeginPlay();

	Shape = FCollisionShape::MakeSphere(Radius); 
}

void AProjectileObject::EndPlay(const EEndPlayReason::Type EndPlayReason)
{ 
	Super::EndPlay(EndPlayReason); 

	GetWorld()->GetTimerManager().ClearTimer(ShotTimerHandle); 
}

void AProjectileObject::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	TArray<FHitResult> Hit_List;
	GetWorld()->SweepMultiByChannel(Hit_List, LastLocation, GetActorLocation(), FQuat::Identity, ECollisionChannel::ECC_GameTraceChannel3, Shape, CQP);

	DrawDebugLine(GetWorld(), LastLocation, GetActorLocation(), FColor::Green, false, 9999.0f);

	LastLocation = GetActorLocation(); 

	for (auto Hit : Hit_List)
	{
		if (auto Actor = Hit.GetActor())
		{
			if (Actor->Implements<UHitable>())
			{
				if (CQP.GetIgnoredActors().Contains(Actor->GetUniqueID())) continue;

				FAttackInfo Info(5.0f);
				IHitable::Execute_Hit(Actor, Info);

				CQP.AddIgnoredActor(Actor);
			}
		}
	} 
}

void AProjectileObject::DelayShot(AActor* Caster, float _Time, FVector _Direction, float _Speed)
{ 
	CQP = FCollisionQueryParams(); 
	CQP.AddIgnoredActor(Caster); 

	Time = _Time; 
	Direction = _Direction; 
	Speed = _Speed; 

	GetWorld()->GetTimerManager().SetTimer(ShotTimerHandle, [&]()
		{ 
			PrimaryActorTick.bCanEverTick = true; 
			SetActorTickEnabled(true); 

			LastLocation = GetActorLocation(); 
			MovementComponent->Velocity = Direction * Speed; 
		}, Time, false); 
}

