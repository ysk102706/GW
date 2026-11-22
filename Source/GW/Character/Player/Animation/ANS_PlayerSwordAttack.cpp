// Fill out your copyright notice in the Description page of Project Settings.


#include "ANS_PlayerSwordAttack.h"

#include "../MainPlayer.h" 
#include "../Component/PlayerWeaponComponent.h" 
#include "../../../Actor/Weapon/PlayerSword.h" 

void UANS_PlayerSwordAttack::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference)
{ 
	if (auto Player = Cast<AMainPlayer>(MeshComp->GetOwner()))
	{ 
		Sword = Cast<APlayerSword>(Player->WeaponComponent->GetWeapon()); 
		if (!IsValid(Sword)) return; 

		Sword->ActiveAttack(true); 
	}
}

void UANS_PlayerSwordAttack::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{ 
	if (auto Player = Cast<AMainPlayer>(MeshComp->GetOwner()))
	{
		Sword = Cast<APlayerSword>(Player->WeaponComponent->GetWeapon());
		if (!IsValid(Sword)) return;

		Sword->ActiveAttack(false);
	}
}
