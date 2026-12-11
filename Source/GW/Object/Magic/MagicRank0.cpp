// Fill out your copyright notice in the Description page of Project Settings.


#include "MagicRank0.h" 

#include "../../Character/CharacterBase.h" 

#include "../../Actor/ProjectileObject.h" 
#include "../../Actor/BeamObject.h" 

UMagicRank0::UMagicRank0()
{ 
	ConstructorHelpers::FClassFinder<AProjectileObject> ProjectileBP(TEXT("/Game/Blueprint/Magic/BP_ProjectileObject")); 
	if (ProjectileBP.Succeeded())
	{ 
		ProjectileTest = ProjectileBP.Class;
	} 

	ConstructorHelpers::FClassFinder<ABeamObject> BeamBP(TEXT("/Game/Blueprint/Magic/BP_BeamObject"));
	if (BeamBP.Succeeded())
	{ 
		BeamTest = BeamBP.Class;
	}
}

bool UMagicRank0::TryMagicCast(ACharacterBase* Caster, ACharacterBase* Target, const FMagicData& Data)
{ 
	if (Data.CircleType == ECircleType::None) return CircleNone(Caster, Data); 

	return false;
}

bool UMagicRank0::CircleNone(ACharacterBase* Caster, const FMagicData& Data)
{ 
	if (Data.Detail < 1 || Data.Detail > 3) return false; 
	
	if (Data.Detail == 1) ManaBullet(Caster, Data); 
	else if (Data.Detail == 2) ManaBarrier(Caster, Data); 
	else if (Data.Detail == 3) AbsoluteArea(Caster, Data); 

	return true; 
}

void UMagicRank0::ManaBullet(ACharacterBase* Caster, const FMagicData& Data)
{ 
	auto World = Caster->GetWorld(); 
	FVector Location = Caster->GetActorLocation() + FVector(0, 0, 90.0f); 
	FRotator Rotation = Data.Direction.Rotation(); 
	auto Projectile = Cast<AProjectileObject>(World->SpawnActor(ProjectileTest, &Location, &Rotation)); 
	Projectile->DelayShot(Caster, 1.0f, Data.Direction, 5000.0f); 
} 

void UMagicRank0::ManaBarrier(ACharacterBase* Caster, const FMagicData& Data)
{ 
	auto World = Caster->GetWorld();
	FVector Location = Caster->GetActorLocation() + FVector(0, 0, 90.0f);
	FRotator Rotation = Data.Direction.Rotation();
	auto Beam = Cast<ABeamObject>(World->SpawnActor(BeamTest, &Location, &Rotation));
	Beam->StartAttack(Caster, Data.Direction, 1000.0f, 5.0f, 0.2f);
}

void UMagicRank0::AbsoluteArea(ACharacterBase* Caster, const FMagicData& Data)
{
}
