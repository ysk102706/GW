// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerWeaponBase.h" 

#include "../../Character/Player/MainPlayer.h" 
#include "../../Character/Player/Animation/AI_Player.h" 

APlayerWeaponBase::APlayerWeaponBase()
{
	PrimaryActorTick.bCanEverTick = true;

	BasicSkill_List.Add({ 0, FWeaponSkillDelegate() });
	BasicSkill_List.Add({ 1, FWeaponSkillDelegate() });
	BasicSkill_List.Add({ 2, FWeaponSkillDelegate() });

	CombinationSkillData_List.Add({}); 
	CombinationSkillData_List.Add({}); 
	CombinationSkillData_List.Add({}); 
	CombinationSkillData_List.Add({}); 
	CombinationSkillData_List.Add({}); 
	CombinationSkillData_List.Add({}); 
}

void APlayerWeaponBase::BeginPlay()
{
	Super::BeginPlay();
	
	BasicSkill_List[0].BindUObject(this, &APlayerWeaponBase::Basic_1); 
	BasicSkill_List[1].BindUObject(this, &APlayerWeaponBase::Basic_2); 
	BasicSkill_List[2].BindUObject(this, &APlayerWeaponBase::Basic_3); 
	
	CombinationSkillData_List[0].CombinationSkillDelegate.BindUObject(this, &APlayerWeaponBase::Combination_6); 
	CombinationSkillData_List[1].CombinationSkillDelegate.BindUObject(this, &APlayerWeaponBase::Combination_5); 
	CombinationSkillData_List[2].CombinationSkillDelegate.BindUObject(this, &APlayerWeaponBase::Combination_4); 
	CombinationSkillData_List[3].CombinationSkillDelegate.BindUObject(this, &APlayerWeaponBase::Combination_3); 
	CombinationSkillData_List[4].CombinationSkillDelegate.BindUObject(this, &APlayerWeaponBase::Combination_2); 
	CombinationSkillData_List[5].CombinationSkillDelegate.BindUObject(this, &APlayerWeaponBase::Combination_1); 
}

void APlayerWeaponBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void APlayerWeaponBase::TryCombinationSkill(int& Mana, int& Combination)
{ 
	for (auto& A : CombinationSkillData_List) 
	{ 
		if (Mana < A.Mana) continue; 
		if ((Combination & A.Combination) != A.Combination) continue; 

		A.CombinationSkillDelegate.Execute(); 
		
		Mana = 0; 
		Combination &= ~(0b000111 | A.Combination); 

		return; 
	} 

	for (int i = 0; i < 3; i++)
	{ 
		if ((Combination & (1 << i)) == (1 << i))
		{
			BasicSkill_List[i].Execute(); 
			
			Combination &= 0b111000; 

			if (auto AI = Player->GetAnimInstance<UAI_Player>())
			{ 
				AI->SetAttackDirection(AttackDirection); 
				AI->SetAttackState(true); 
			}
			
			break; 
		} 
	}
}
