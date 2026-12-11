// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MagicRankBase.h"
#include "MagicRank4.generated.h"

UCLASS()
class GW_API UMagicRank4 : public UMagicRankBase
{
	GENERATED_BODY()

public:
	virtual bool TryMagicCast(class ACharacterBase* Caster, class ACharacterBase* Target, const FMagicData& Data) override;

};
