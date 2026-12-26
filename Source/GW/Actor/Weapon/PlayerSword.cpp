// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerSword.h" 

#include "../../SubSystem/SwordSystem.h" 
#include "../../Character/Player/MainPlayer.h" 
#include "../../Character/Player/Animation/AI_Player.h" 

APlayerSword::APlayerSword()
{ 
	Forte = 27.5f; 
	Interval = 17.5f; 
	AdditionalInterval = 0.0f; 
	SampleCount = 3; 
}

void APlayerSword::BeginPlay()
{ 
	Super::BeginPlay(); 

	SwordSystem = GetWorld()->GetSubsystem<USwordSystem>(); 
	SwordSystem->RegistSword(SwordHandle, this);  
}

void APlayerSword::Tick(float DeltaTime)
{ 
	Super::Tick(DeltaTime); 

}

AActor* APlayerSword::GetOwner_Implementation()
{
	return Cast<AActor>(Player); 
}

FBladeData APlayerSword::GetBladeData_Implementation()
{ 
	return { Forte, Interval + AdditionalInterval, SampleCount, GetTransform() }; 
}

void APlayerSword::ActiveAttack(bool Value)
{ 
	if (Value) SwordSystem->ActiveSword(SwordHandle);
	else SwordSystem->DeactiveSword(SwordHandle); 
}

void APlayerSword::Basic_1()
{ 
	bool bMove = Player->GetLastMovementInputVector().IsNearlyZero();
	Player->GetAnimInstance<UAI_Player>()->Montage_Play(bMove ? AM_AttackTest : AM_AttackMoveTest);
}

void APlayerSword::Basic_2()
{
}

void APlayerSword::Basic_3()
{
}

void APlayerSword::Combination_1()
{
}

void APlayerSword::Combination_2()
{
}

void APlayerSword::Combination_3()
{
}

void APlayerSword::Combination_4()
{
}

void APlayerSword::Combination_5()
{
}

void APlayerSword::Combination_6()
{
}
