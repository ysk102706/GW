// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerMoveComponent.h" 

#include "../MainPlayer.h" 
#include "GameFramework/CharacterMovementComponent.h" 
#include "Camera/CameraComponent.h" 

#include "EnhancedInputComponent.h" 
#include "../../../Utility/EnumUtility.h" 

UPlayerMoveComponent::UPlayerMoveComponent()
{
	PrimaryComponentTick.bCanEverTick = true;

}

void UPlayerMoveComponent::InitializeComponent()
{ 
	Super::InitializeComponent(); 

	MoveRate = 1.0f;
	MoveRateTarget = 1.0f;
	CameraRate = 1.0f;
	CameraRateTarget = 1.0f;

	Player->bUseControllerRotationPitch = false;
	Player->bUseControllerRotationYaw = true;
	Player->bUseControllerRotationRoll = false; 

	WalkSpeed = 600.0f; 
	RunSpeed = 1200.0f; 
	CrouchSpeed = 300.0f; 
	CrawlSpeed = 150.0f; 
	DashSpeed = 50000.0f; 
	DashPower = 3000.0f; 
	DashHoldTime = 0.15f; 
}

void UPlayerMoveComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{ 
	Super::EndPlay(EndPlayReason); 

	GetWorld()->GetTimerManager().ClearTimer(LaunchHoldTimerHandle); 
}

void UPlayerMoveComponent::BeginPlay()
{
	Super::BeginPlay();

	MoveSpeed_List.Add(EMoveState::Walk, WalkSpeed); 
	MoveSpeed_List.Add(EMoveState::Run, RunSpeed); 
	MoveSpeed_List.Add(EMoveState::Crouch, CrouchSpeed); 
	MoveSpeed_List.Add(EMoveState::Crawl, CrawlSpeed); 
	MoveSpeed_List.Add(EMoveState::Dash, DashSpeed); 

	ChangeMoveState(EMoveState::Walk); 
}

void UPlayerMoveComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	MoveRate = FMath::Lerp(MoveRate, MoveRateTarget, 0.25f); 
	CameraRate = FMath::Lerp(CameraRate, CameraRateTarget, 0.25f); 

	/*if (!MoveDir.IsNearlyZero())
	{ 
		FRotator Cur = Player->GetActorRotation(); 
		FRotator Tar = FRotator(0.0f, Player->GetControlRotation().Yaw, 0.0f); 

		FRotator Rot = FMath::RInterpTo(Cur, Tar, DeltaTime, 10.0f); 

		Player->SetActorRotation(Rot); 
	}*/
}

void UPlayerMoveComponent::InputSetup(UEnhancedInputComponent* EIC)
{ 
	EIC->BindAction(BasicIA_List[int(EMovementType::Move)], ETriggerEvent::Triggered, this, &UPlayerMoveComponent::OnMove); 
	EIC->BindAction(BasicIA_List[int(EMovementType::Move)], ETriggerEvent::Completed, this, &UPlayerMoveComponent::OnMoveEnd); 

	EIC->BindAction(BasicIA_List[int(EMovementType::Look)], ETriggerEvent::Triggered, this, &UPlayerMoveComponent::OnLook); 

	EIC->BindAction(BasicIA_List[int(EMovementType::Jump)], ETriggerEvent::Started, this, &UPlayerMoveComponent::OnJump); 

	EIC->BindAction(BasicIA_List[int(EMovementType::Run)], ETriggerEvent::Started, this, &UPlayerMoveComponent::OnRunStart); 
	EIC->BindAction(BasicIA_List[int(EMovementType::Run)], ETriggerEvent::Completed, this, &UPlayerMoveComponent::OnRunEnd); 
	
	EIC->BindAction(BasicIA_List[int(EMovementType::Crouch)], ETriggerEvent::Started, this, &UPlayerMoveComponent::OnCrouch); 

	EIC->BindAction(BasicIA_List[int(EMovementType::Dash)], ETriggerEvent::Started, this, &UPlayerMoveComponent::OnDash); 
}

void UPlayerMoveComponent::OnMove(const FInputActionValue& Value)
{ 
	MoveDir = Value.Get<FVector2D>().GetSafeNormal() * MoveRate;
	Player->AddMovementInput(Player->GetActorForwardVector(), MoveDir.X);
	Player->AddMovementInput(Player->GetActorRightVector(), MoveDir.Y);
}

void UPlayerMoveComponent::OnMoveEnd(const FInputActionValue& Value)
{ 
	MoveDir = FVector2D(0); 

	ChangeMoveState(EMoveState::Walk); 
}

void UPlayerMoveComponent::OnLook(const FInputActionValue& Value)
{ 
	FVector2D V = Value.Get<FVector2D>() * 0.35f * CameraRate; 
	Player->AddControllerPitchInput(-V.Y); 
	Player->AddControllerYawInput(V.X); 

	auto Camera = Player->CameraComponent; 
	FRotator Rot = Camera->GetRelativeRotation(); 
	Rot.Pitch = FMath::Clamp(Rot.Pitch + V.Y, -75.0f, 85.0f); 
	Rot.Yaw = 0.0f; 

	Camera->SetRelativeRotation(Rot); 
}

void UPlayerMoveComponent::OnJump(const FInputActionValue& Value)
{ 
	Player->Jump(); 
}

void UPlayerMoveComponent::OnRunStart(const FInputActionValue& Value)
{ 
	ChangeMoveState(EMoveState::Run); 
}

void UPlayerMoveComponent::OnRunEnd(const FInputActionValue& Value)
{
	ChangeMoveState(EMoveState::Walk); 
}

void UPlayerMoveComponent::OnCrouch(const FInputActionValue& Value)
{ 
	switch (MoveState)
	{
	case EMoveState::Walk:  
	case EMoveState::Run:  
		ChangeMoveState(EMoveState::Crouch); 
		break; 
	case EMoveState::Crouch: 
		ChangeMoveState(EMoveState::Crawl); 
		break; 
	case EMoveState::Crawl:
		ChangeMoveState(EMoveState::Walk); 
		break; 
	}

	PrintMoveState(); 
}

void UPlayerMoveComponent::OnDash(const FInputActionValue& Value)
{ 
	auto Hit = Player->CheckFloor();
	if (!Hit.bBlockingHit) return; 

	FVector F = Player->GetDirection(EDirectionType::Forward) * MoveDir.X; 
	FVector R = Player->GetDirection(EDirectionType::Right) * MoveDir.Y; 
	FVector Dir = F + R + FVector(0.0f, 0.0f, 0.025f); 
	
	LaunchPlayer(Dir, DashPower, DashHoldTime); 
}

void UPlayerMoveComponent::PrintMoveState()
{ 
	int V = int(MoveState); 
	FString E = StaticEnum<EMoveState>()->GetNameStringByValue(V); 
	GEngine->AddOnScreenDebugMessage(-1, 5, FColor::Red, *E); 
}

void UPlayerMoveComponent::ChangeMoveState(EMoveState State)
{ 
	MoveState = State; 
	Player->GetCharacterMovement()->MaxWalkSpeed = MoveSpeed_List[State]; 
}

void UPlayerMoveComponent::LaunchPlayer(FVector Dir, float Power, float HoldTime)
{ 
	ChangeMoveState(EMoveState::Dash);
	Player->LaunchCharacter(Dir * Power, false, false);

	GetWorld()->GetTimerManager().ClearTimer(LaunchHoldTimerHandle);
	GetWorld()->GetTimerManager().SetTimer(LaunchHoldTimerHandle, [&]()
		{
			Player->GetCharacterMovement()->Velocity /= 5.0f;
			ChangeMoveState(EMoveState::Walk);
		}, HoldTime, false);
}