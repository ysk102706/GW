// Fill out your copyright notice in the Description page of Project Settings.


#include "BeamObject.h" 
#include "../Interface/Hitable.h" 

ABeamObject::ABeamObject()
{
 	PrimaryActorTick.bCanEverTick = false;

}

void ABeamObject::BeginPlay()
{
	Super::BeginPlay();

	Shape = FCollisionShape::MakeSphere(Radius);
}

void ABeamObject::EndPlay(const EEndPlayReason::Type EndPlayReason)
{ 
	Super::EndPlay(EndPlayReason); 

	GetWorld()->GetTimerManager().ClearTimer(AttackTimerHandle); 
	GetWorld()->GetTimerManager().ClearTimer(BeamTimerHandle); 
}

void ABeamObject::StartAttack(AActor* Caster, FVector Direction, float Length, float Duration, float Interval)
{ 
	Start = GetActorLocation(); 
	End = Start + Direction * Length; 

	CQP = FCollisionQueryParams(); 
	CQP.AddIgnoredActor(Caster);

	GetWorld()->GetTimerManager().SetTimer(AttackTimerHandle, this, &ABeamObject::Attack, Interval, true); 
	GetWorld()->GetTimerManager().SetTimer(BeamTimerHandle, [&]()
		{
			Destroy(); 
		}, Duration, false); 
}

void ABeamObject::Attack()
{ 
	auto LocalCQP = CQP; 

	TArray<FHitResult> Hit_List; 
	GetWorld()->SweepMultiByChannel(Hit_List, Start, End, FQuat::Identity, ECollisionChannel::ECC_GameTraceChannel3, Shape, LocalCQP);

	DrawDebugLine(GetWorld(), Start, End, FColor::Blue, false, 9999.0f);

	for (auto Hit : Hit_List) 
	{ 
		if (auto Actor = Hit.GetActor())
		{ 
			if (Actor->Implements<UHitable>())
			{
				if (LocalCQP.GetIgnoredActors().Contains(Actor->GetUniqueID())) continue;

				FAttackInfo Info(2.0f);
				IHitable::Execute_Hit(Actor, Info);

				LocalCQP.AddIgnoredActor(Actor);
			}
		}
	}
}