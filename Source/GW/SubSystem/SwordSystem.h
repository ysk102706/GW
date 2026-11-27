// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h" 
#include "../Interface/Sword.h" 
#include "SwordSystem.generated.h" 

USTRUCT() 
struct FSwordData
{ 
	GENERATED_BODY() 

public: 
	TWeakObjectPtr<UObject> Object;
	bool bActive; 

	FBladeData LastBladeData; 

	FCollisionQueryParams CQP; 

	FSwordData() = default; 
	FSwordData(UObject* _Object, bool _bActive = false) 
		: Object(_Object), bActive(_bActive) {} 

}; 

USTRUCT()
struct FBladeClashQuad
{ 
	GENERATED_BODY()

public: 
	FVector Quad[4]; 

	FBladeClashQuad() = default; 
	FBladeClashQuad(const FBladeData& Pre, const FBladeData& Cur) 
	{
		Quad[0] = Pre.SwordTransform.TransformPosition(FVector(0.0f, 0.0f, Pre.Forte - Pre.Interval));
		Quad[1] = Pre.SwordTransform.TransformPosition(FVector(0.0f, 0.0f, Pre.Forte + Pre.Interval * (Pre.SampleCount * 2 - 1)));
		Quad[2] = Cur.SwordTransform.TransformPosition(FVector(0.0f, 0.0f, Cur.Forte + Cur.Interval * (Cur.SampleCount * 2 - 1)));
		Quad[3] = Cur.SwordTransform.TransformPosition(FVector(0.0f, 0.0f, Cur.Forte - Cur.Interval)); 
	}

	FVector GetCenter() const 
	{
		return (Quad[0] + Quad[1] + Quad[2] + Quad[3]) * 0.25;
	} 

	FBox GetBounds() const
	{
		FBox Bounds(ForceInit);

		for (const FVector& Point : Quad)
		{
			Bounds += Point;
		}

		return Bounds;
	}
	
	Chaos::FReal GetMargin() const
	{
		return 0.0;
	}

	Chaos::FVec3 InverseTransformPositionNoScale(const Chaos::FVec3& Position) const
	{
		return Position;
	}

	Chaos::FVec3 SupportCore(const Chaos::FVec3& Direction, const Chaos::FReal InMargin, Chaos::FReal* OutSupportDelta, int32& VertexIndex) const
	{
		VertexIndex = 0; 
		double BestDot = FVector::DotProduct(Quad[0], Direction);

		for (int i = 1; i < 4; ++i)
		{
			double Dot = FVector::DotProduct(Quad[i], Direction); 
			if (Dot > BestDot)
			{
				BestDot = Dot;
				VertexIndex = i;
			}
		}

		if (OutSupportDelta)
		{
			*OutSupportDelta = 0;
		}

		return Quad[VertexIndex];
	}
}; 

USTRUCT()
struct FBladeClashQuadPerFrame  
{ 
	GENERATED_BODY() 

public: 
	FSwordHandle SwordHandle; 
	FBladeClashQuad Quad1; 
	FBladeClashQuad Quad2;

	FBladeClashQuadPerFrame() = default; 
	FBladeClashQuadPerFrame(const FSwordHandle& Handle, const FBladeData& Pre, const FBladeData& Mid, const FBladeData& Cur) 
		: SwordHandle(Handle), Quad1(Pre, Mid), Quad2(Mid, Cur) {} 

}; 

UCLASS()
class GW_API USwordSystem : public UTickableWorldSubsystem
{
	GENERATED_BODY()
	
public: 
	virtual TStatId GetStatId() const override { RETURN_QUICK_DECLARE_CYCLE_STAT(USwordSystem, STATGROUP_Tickables); }

	virtual bool IsTickable() const override { return !ActiveSword_List.IsEmpty() || !ActiveRequest_List.IsEmpty(); }
	virtual void Tick(float DeltaTime) override;

	void RegistSword(FSwordHandle& Handle, UObject* Object); 

	void ActiveSword(const FSwordHandle& Handle); 
	void DeactiveSword(const FSwordHandle& Handle); 

private: 
	void AttackCheck(const FBladeData& BladeData, const FTransform& Transform, const FCollisionShape& Shape, FCollisionQueryParams& CQP);
	void ClashCheck(); 
	bool GJKCheck(const FBladeClashQuad& A, const FBladeClashQuad& B);

	UPROPERTY() 
	TArray<FSwordData> Sword_List; 

	TArray<FSwordHandle> ActiveSword_List; 

	TArray<FSwordHandle> ActiveRequest_List; 
	TArray<FSwordHandle> DeactiveRequest_List; 

	TArray<FBladeClashQuadPerFrame> ClashQuad_List; 

};
