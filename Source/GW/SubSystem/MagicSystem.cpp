// Fill out your copyright notice in the Description page of Project Settings.


#include "MagicSystem.h" 

#include "../Object/Magic/MagicRank0.h" 
#include "../Object/Magic/MagicRank1.h" 
#include "../Object/Magic/MagicRank2.h" 
#include "../Object/Magic/MagicRank3.h" 
#include "../Object/Magic/MagicRank4.h" 
#include "../Object/Magic/MagicRank5.h" 

void UMagicSystem::Initialize(FSubsystemCollectionBase& Collection)
{ 
	Super::Initialize(Collection); 

	MagicRank_List.Add(Cast<UMagicRankBase>(NewObject<UMagicRank0>(this))); 
	MagicRank_List.Add(Cast<UMagicRankBase>(NewObject<UMagicRank1>(this))); 
	MagicRank_List.Add(Cast<UMagicRankBase>(NewObject<UMagicRank2>(this))); 
	MagicRank_List.Add(Cast<UMagicRankBase>(NewObject<UMagicRank3>(this))); 
	MagicRank_List.Add(Cast<UMagicRankBase>(NewObject<UMagicRank4>(this))); 
	MagicRank_List.Add(Cast<UMagicRankBase>(NewObject<UMagicRank5>(this))); 
}

bool UMagicSystem::TryMagicCast(int Rank, ACharacterBase* Caster, ACharacterBase* Target, const FMagicData& Data)
{ 
	return MagicRank_List[Rank]->TryMagicCast(Caster, Target, Data);
}
