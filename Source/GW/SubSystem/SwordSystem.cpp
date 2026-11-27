// Fill out your copyright notice in the Description page of Project Settings.


#include "SwordSystem.h" 
#include "../interface/Hitable.h" 

#include "Chaos/GJK.h" 

void USwordSystem::Tick(float DeltaTime)
{ 
	Super::Tick(DeltaTime); 

	if (!ActiveRequest_List.IsEmpty())
	{ 
		for (auto Handle : ActiveRequest_List)
		{
			ActiveSword_List.Add(Handle);
		}
		ActiveRequest_List.Empty();
	} 

	for (auto Handle : ActiveSword_List)
	{ 
		auto& Sword = Sword_List[Handle]; 
		auto& LastData = Sword.LastBladeData; 
		auto CurData = ISword::Execute_GetBladeData(Sword.Object.Get());
		
		FTransform MidTransform; 
		MidTransform.Blend(LastData.SwordTransform, CurData.SwordTransform, 0.5f); 
		FBladeData MidData((LastData.Forte + CurData.Forte) / 2.0f, (LastData.Interval + CurData.Interval) / 2.0f, LastData.SampleCount, MidTransform); 
		
		FCollisionShape Shape = FCollisionShape::MakeSphere(LastData.Interval); 

		AttackCheck(LastData, MidData.SwordTransform, Shape, Sword_List[Handle].CQP); 
		AttackCheck(MidData, CurData.SwordTransform, Shape, Sword_List[Handle].CQP); 

		//ClashQuad_List.Add(FBladeClashQuadPerFrame(Handle, LastData, MidData, CurData)); 
		ClashQuad_List.Add(FBladeClashQuadPerFrame(Handle, LastData, CurData, CurData)); 

		LastData = CurData; 
	} 

	ClashCheck(); 

	if (!DeactiveRequest_List.IsEmpty())
	{ 
		for (auto Handle : DeactiveRequest_List)
		{
			ActiveSword_List.Remove(Handle); 

			Sword_List[Handle].bActive = false; 
			Sword_List[Handle].CQP = FCollisionQueryParams(); 
		}
		DeactiveRequest_List.Empty();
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

	Sword_List.Add(FSwordData(Object)); 
} 

void USwordSystem::ActiveSword(const FSwordHandle& Handle)
{ 
	if (Handle == -1) return; 
	if (Sword_List[Handle].bActive) return; 

	if (IsTickable()) ActiveRequest_List.Add(Handle); 
	else ActiveSword_List.Add(Handle); 

	auto& Sword = Sword_List[Handle]; 
	Sword.bActive = true; 
	Sword.LastBladeData = ISword::Execute_GetBladeData(Sword.Object.Get());
	Sword.CQP.AddIgnoredActor(Cast<AActor>(Sword.Object.Get()));
	Sword.CQP.AddIgnoredActor(ISword::Execute_GetOwner(Sword.Object.Get())); 
}

void USwordSystem::DeactiveSword(const FSwordHandle& Handle)
{ 
	if (Handle == -1) return;

	DeactiveRequest_List.Add(Handle); 
}

void USwordSystem::AttackCheck(const FBladeData& BladeData, const FTransform& Transform, const FCollisionShape& Shape, FCollisionQueryParams& CQP)
{ 
	for (int i = 0; i < BladeData.SampleCount; i++) 
	{ 
		FVector Point(0.0f, 0.0f, BladeData.Forte + BladeData.Interval * 2 * i);
		FVector Point1 = BladeData.SwordTransform.TransformPosition(Point); 
		FVector Point2 = Transform.TransformPosition(Point);

		TArray<FHitResult> Hit_List;
		GetWorld()->SweepMultiByChannel(Hit_List, Point1, Point2, FQuat::Identity, ECollisionChannel::ECC_GameTraceChannel3, Shape, CQP);

		DrawDebugLine(GetWorld(), Point1, Point2, FColor::Red, false, 9999.0f); 

		for (auto Hit : Hit_List)
		{
			if (auto Actor = Hit.GetActor())
			{ 
				if (Actor->Implements<UHitable>())
				{
					if (CQP.GetIgnoredActors().Contains(Actor->GetUniqueID())) continue;

					FAttackInfo Info(10.0f);
					IHitable::Execute_Hit(Actor, Info);

					CQP.AddIgnoredActor(Actor);
				}
			} 
		}
	}
}

void USwordSystem::ClashCheck()
{ 
	for (int i = 0; i < ClashQuad_List.Num(); i++)
	{ 
		auto& A = ClashQuad_List[i]; 

		for (int j = i + 1; j < ClashQuad_List.Num(); j++)
		{
			auto& B = ClashQuad_List[j]; 

			if (GJKCheck(A.Quad1, B.Quad1))
			{ 
				DeactiveSword(A.SwordHandle); 
				DeactiveSword(B.SwordHandle); 

				GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, TEXT("Clash")); 

				continue; 
			} 

			if (GJKCheck(A.Quad2, B.Quad2))
			{
				DeactiveSword(A.SwordHandle);
				DeactiveSword(B.SwordHandle);

				GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, TEXT("Clash")); 
			} 
		}
	} 

	ClashQuad_List.Empty(); 
}

bool USwordSystem::GJKCheck(const FBladeClashQuad& A, const FBladeClashQuad& B)
{ 
	if (!A.GetBounds().ExpandBy(0.5f).Intersect(B.GetBounds())) return false; 

	const Chaos::FVec3 InitialV = A.GetCenter() - B.GetCenter(); 

	double Distance = 0.0;
	Chaos::FVec3 NearestA(0);
	Chaos::FVec3 NearestB(0);
	Chaos::FVec3 NormalA(0);

	auto Result = Chaos::GJKDistance(A, B, InitialV, Distance, NearestA, NearestB, NormalA);
	return Result != Chaos::EGJKDistanceResult::Separated || Distance <= 0.5f; 
}
