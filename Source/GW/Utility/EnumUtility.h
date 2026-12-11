// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EnumUtility.generated.h" 

UENUM(BlueprintType) 
enum class EDirectionType : uint8
{
	Forward, 
	Back, 
	Right, 
	Left, 
	Up, 
	Down 
}; 

UENUM(BlueprintType) 
enum class ECharacterPointType : uint8
{ 
	Center, 
	Chest, 
	Head, 
	Foot, 

	Count 
}; 
 
UENUM(BlueprintType) 
enum class ECharacterType : uint8
{ 
	Player, 
	Enemy, 
	Etc 
}; 

UENUM() 
enum class EColliderType : uint8
{ 
	Box, 
	Sphere, 
	Capsule 
}; 

UENUM() 
enum class EMovementType : uint8
{ 
	Move, 
	Look, 
	Jump, 
	Run, 
	Crouch, 
	Dash 
}; 

UENUM(BlueprintType) 
enum class EMoveState : uint8
{ 
	Walk, 
	Run, 
	Crouch, 
	Crawl, 
	Dash 
}; 

UENUM(BlueprintType) 
enum class ESkillType : uint8
{ 
	Dash, 
	ManaOffset,
	ManaControl, 
	ChangeElemental, 

	Count 
}; 

UENUM(BlueprintType) 
enum class EScrollType : uint8
{ 
	Scroll, 
	Click 
};

UENUM(BlueprintType) 
enum class EPlayerComponentType : uint8
{ 
	Move, 
}; 

UENUM(BlueprintType)
enum class EElementalType : uint8
{
	None,
	Fire,
	Water,
	Wind,
	Soil,
	Twilight,
	Sheen,
	Distortion,
	WhiteFlame,
	Freezing,
	BlueFlame,
	Thunderbolt,
	Zero,
	PureDarkness,
	PureLight,
	IncompleteDarkness,
	IncompleteLight,
	TwistedDistortion,
	Ashes,

	Count
}; 

UENUM(BlueprintType) 
enum class EWeaponType : uint8
{ 
	Sword, 
	PlayerManaCore 
}; 

UENUM(BlueprintType)
enum class EWeaponActionType : uint8
{
	BasicSkill,
	AttackDirection, 
	Change, 
	SwapHands 
}; 

UENUM(BlueprintType) 
enum class ECircleType : uint8 
{ 
	None, 
	Substance, 
	Enforce, 
	Change, 
	Grant
};