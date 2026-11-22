// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerSword.h" 

#include "../../SubSystem/SwordSystem.h" 

APlayerSword::APlayerSword()
{ 
	Forte = 10.0f; 
	Interval = 5.0f; 
	AdditionalInterval = 0.0f; 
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

FBladeData APlayerSword::GetBladeData_Implementation()
{ 
	return { Forte, Interval + AdditionalInterval, GetTransform() }; 
}

void APlayerSword::ActiveAttack(bool Value)
{ 
	if (Value) SwordSystem->ActiveSword(SwordHandle);
	else SwordSystem->DeactiveSword(SwordHandle); 
}

void APlayerSword::Basic_1()
{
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
