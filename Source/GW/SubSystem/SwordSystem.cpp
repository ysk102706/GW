// Fill out your copyright notice in the Description page of Project Settings.


#include "SwordSystem.h" 
#include "../interface/Hitable.h" 

void USwordSystem::Tick(float DeltaTime)
{ 
	Super::Tick(DeltaTime); 
	
	for (auto Handle : ActiveSword_List)
	{ 
		auto& Sword = Sword_List[Handle]; 
		auto& LastData = Sword.LastBladeData; 
		auto CurData = ISword::Execute_GetBladeData(Sword.Object.GetObject());
		FTransform MidTransform; 
		MidTransform.Blend(LastData.SwordTransform, CurData.SwordTransform, 0.5f); 

		FCollisionShape Shape = FCollisionShape::MakeSphere(LastData.Interval); 

		AttackCheck(LastData, MidTransform, Shape, Sword_List[Handle].CQP); 
		AttackCheck(CurData, MidTransform, Shape, Sword_List[Handle].CQP); 

		LastData = CurData; 
	}
}

void USwordSystem::RegistSword(FSwordHandle& Handle, UObject* Object)
{ 
	if (!Object->Implements<USword>()) 
	{ 
		Handle = -1; 
		return; 
	}

	Handle = Sword_List.Num(); 
	
	TScriptInterface<ISword> Interface; 
	Interface.SetObject(Object); 
	Interface.SetInterface(Cast<ISword>(Object)); 

	Sword_List.Add(FSwordData(Interface)); 
} 

void USwordSystem::ActiveSword(const FSwordHandle& Handle)
{ 
	if (Handle == -1) return; 

	ActiveCount++; 
	ActiveSword_List.Add(Handle); 

	auto Interface = Sword_List[Handle].Object; 
	Sword_List[Handle].LastBladeData = ISword::Execute_GetBladeData(Interface.GetObject());
	Sword_List[Handle].CQP.AddIgnoredActor(Cast<AActor>(Interface.GetObjectRef())); 
}

void USwordSystem::DeactiveSword(const FSwordHandle& Handle)
{ 
	if (Handle == -1) return;

	ActiveCount--;
	ActiveSword_List.Remove(Handle); 

	Sword_List[Handle].CQP = FCollisionQueryParams(); 
}

void USwordSystem::AttackCheck(const FBladeData& BladeData, const FTransform& Transform, const FCollisionShape& Shape, FCollisionQueryParams& CQP)
{ 
	for (int i = 0; i < 3; i++)
	{ 
		FVector Point1(0.0f, 0.0f, BladeData.Forte + BladeData.Interval * 2 * i);
		Point1 = BladeData.SwordTransform.TransformVector(Point1) + BladeData.SwordTransform.GetLocation();
		FVector Point2(0.0f, 0.0f, BladeData.Forte + BladeData.Interval * 2 * i);
		Point2 = Transform.TransformVector(Point2) + BladeData.SwordTransform.GetLocation();

		TArray<FHitResult> Hit_List;
		GetWorld()->SweepMultiByChannel(Hit_List, Point1, Point2, FQuat::Identity, ECollisionChannel::ECC_GameTraceChannel3, Shape, CQP);

		DrawDebugLine(GetWorld(), Point1, Point2, FColor::Red, false, 9999.0f); 

		for (auto Hit : Hit_List)
		{
			auto Actor = Hit.GetActor();
			if (Actor->Implements<UHitable>())
			{
				FAttackInfo Info(10.0f);
				IHitable::Execute_Hit(Actor, Info);

				CQP.AddIgnoredActor(Actor);
			}
		}
	}
}
