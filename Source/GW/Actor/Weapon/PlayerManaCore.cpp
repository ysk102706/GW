// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerManaCore.h" 
#include "EnhancedInputComponent.h" 
#include "../../Character/Player/MainPlayer.h" 
#include "Camera/CameraComponent.h" 
#include "../../Character/Component/CharacterStatComponent.h" 

APlayerManaCore::APlayerManaCore()
{
}

void APlayerManaCore::BeginPlay()
{ 
	Super::BeginPlay(); 

	MagicSystem = GetWorld()->GetSubsystem<UMagicSystem>(); 
}

void APlayerManaCore::EndPlay(const EEndPlayReason::Type EndPlayReason)
{ 
	Super::EndPlay(EndPlayReason); 

}

void APlayerManaCore::Tick(float DeltaTime)
{ 
	Super::Tick(DeltaTime); 

}

void APlayerManaCore::InputSetup()
{ 
	if (auto EIC = Cast<UEnhancedInputComponent>(Player->EInputComponent))
	{
		EIC->BindAction(IA_CastMagic, ETriggerEvent::Started, this, &APlayerManaCore::OnCastMagic);
		EIC->BindAction(IA_CastMagic, ETriggerEvent::Completed, this, &APlayerManaCore::OnCastMagicEnd);
	}
}

void APlayerManaCore::Basic_1()
{
}

void APlayerManaCore::Basic_2()
{
}

void APlayerManaCore::Basic_3()
{
}

void APlayerManaCore::Combination_1()
{ 
	CastStart(); 
}

void APlayerManaCore::Combination_2()
{
}

void APlayerManaCore::Combination_3()
{
}

void APlayerManaCore::Combination_4()
{
}

void APlayerManaCore::Combination_5()
{
}

void APlayerManaCore::Combination_6()
{
}

void APlayerManaCore::OnCastMagic(const FInputActionValue& Value) 
{ 
	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, TEXT("Cast Input")); 

	float V = Value.Get<float>(); 
	if (CastStep++ == 0) MagicData.CircleType = ECircleType(V);
	else MagicData.Detail = V; 

	if (CastStep > 1) CastEnd(); 
}

void APlayerManaCore::OnCastMagicEnd(const FInputActionValue& Value)
{ 
	if (CastStep < 2) return; 

	Player->RemoveIMC(IMC_CastMagic); 
}

void APlayerManaCore::CastStart()
{ 
	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, TEXT("Cast Start")); 

	Player->AddIMC(IMC_CastMagic, 10);
    
	CastStep = 0; 
}

void APlayerManaCore::CastEnd()
{ 
	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, TEXT("Cast End")); 

	MagicData.Direction = Player->CameraComponent->GetForwardVector(); 
	MagicData.Elemental = Player->StatComponent->CoreElemental; 
	MagicSystem->TryMagicCast(MagicRank, Cast<ACharacterBase>(Player), nullptr, MagicData); 
}
