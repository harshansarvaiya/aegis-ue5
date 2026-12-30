#include "AegisNPCCharacter.h"
#include "AegisVisuals.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "EngineUtils.h"
#include "DrawDebugHelpers.h"

AAegisNPCCharacter::AAegisNPCCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	GetCapsuleComponent()->InitCapsuleSize(34.f, 88.f);

	VisualPivot = CreateDefaultSubobject<USceneComponent>(TEXT("VisualPivot"));
	VisualPivot->SetupAttachment(GetCapsuleComponent());
	VisualPivot->SetRelativeLocation(FVector(0.f, 0.f, -88.f));

	UCharacterMovementComponent* Move = GetCharacterMovement();
	Move->bOrientRotationToMovement = true;
	Move->RotationRate = FRotator(0.f, 420.f, 0.f);
	Move->MaxWalkSpeed = BaseWalkSpeed;
}

void AAegisNPCCharacter::BeginPlay()
{
	Super::BeginPlay();
	BaseWalkSpeed = FMath::FRandRange(145.f, 205.f);
	GetCharacterMovement()->MaxWalkSpeed = BaseWalkSpeed;
	BuildProceduralBody();
	PickNextWanderTarget();
}

void AAegisNPCCharacter::SetNPCTrait(ENPCTrait NewTrait)
{
	Trait = NewTrait;
}

void AAegisNPCCharacter::BuildProceduralBody()
{
	// Defer to custom SkeletalMesh / MetaHuman if artist drops one onto GetMesh() in Editor
	if (GetMesh() && GetMesh()->GetSkeletalMeshAsset()) return;

	const FLinearColor JacketPalette[] = {
		FLinearColor(0.18f, 0.24f, 0.34f),
		FLinearColor(0.45f, 0.16f, 0.14f),
		FLinearColor(0.22f, 0.32f, 0.24f),
		FLinearColor(0.32f, 0.28f, 0.22f),
		FLinearColor(0.14f, 0.16f, 0.22f)
	};
	const FLinearColor Jacket = JacketPalette[FMath::RandRange(0, UE_ARRAY_COUNT(JacketPalette) - 1)];
	const FLinearColor Pants(0.12f, 0.15f, 0.20f);
	const FLinearColor Skin(0.76f, 0.56f, 0.44f);
	const FLinearColor Hair(0.11f, 0.08f, 0.06f);

	TorsoPart = AegisVisuals::SpawnShape(this, VisualPivot, TEXT("/Engine/BasicShapes/Cube.Cube"), TEXT("NPCTorso"), FVector(0.f, 0.f, 112.f), FRotator::ZeroRotator, FVector(0.24f, 0.38f, 0.54f), Jacket);
	HeadPart = AegisVisuals::SpawnShape(this, VisualPivot, TEXT("/Engine/BasicShapes/Sphere.Sphere"), TEXT("NPCHead"), FVector(0.f, 0.f, 156.f), FRotator::ZeroRotator, FVector(0.22f, 0.20f, 0.24f), Skin);
	UStaticMeshComponent* HairCap = AegisVisuals::SpawnShape(this, VisualPivot, TEXT("/Engine/BasicShapes/Sphere.Sphere"), TEXT("NPCHair"), FVector(-2.f, 0.f, 161.f), FRotator::ZeroRotator, FVector(0.23f, 0.21f, 0.20f), Hair);

	LeftArmPart = AegisVisuals::SpawnShape(this, VisualPivot, TEXT("/Engine/BasicShapes/Cylinder.Cylinder"), TEXT("NPCArmL"), FVector(0.f, -26.f, 112.f), FRotator::ZeroRotator, FVector(0.11f, 0.11f, 0.52f), Jacket);
	RightArmPart = AegisVisuals::SpawnShape(this, VisualPivot, TEXT("/Engine/BasicShapes/Cylinder.Cylinder"), TEXT("NPCArmR"), FVector(0.f, 26.f, 112.f), FRotator::ZeroRotator, FVector(0.11f, 0.11f, 0.52f), Jacket);
	LeftLegPart = AegisVisuals::SpawnShape(this, VisualPivot, TEXT("/Engine/BasicShapes/Cylinder.Cylinder"), TEXT("NPCLegL"), FVector(0.f, -11.f, 44.f), FRotator::ZeroRotator, FVector(0.14f, 0.14f, 0.78f), Pants);
	RightLegPart = AegisVisuals::SpawnShape(this, VisualPivot, TEXT("/Engine/BasicShapes/Cylinder.Cylinder"), TEXT("NPCLegR"), FVector(0.f, 11.f, 44.f), FRotator::ZeroRotator, FVector(0.14f, 0.14f, 0.78f), Pants);

	LimbParts = { TorsoPart, HeadPart, LeftArmPart, RightArmPart, LeftLegPart, RightLegPart };
	(void)HairCap;
}

void AAegisNPCCharacter::PickNextWanderTarget()
{
	const FVector Loc = GetActorLocation();
	WanderTarget = Loc + FVector(FMath::FRandRange(-1600.f, 1600.f), FMath::FRandRange(-1600.f, 1600.f), 0.f);
	WanderCooldown = FMath::FRandRange(2.5f, 6.f);
}

void AAegisNPCCharacter::TriggerAlarm(const FVector& HazardOrigin)
{
	if (bKnockedOut) return;
	PanicTimer = 7.f;
	FVector Away = (GetActorLocation() - HazardOrigin);
	Away.Z = 0.f;
	if (!Away.Normalize()) Away = FVector::ForwardVector;
	WanderTarget = GetActorLocation() + Away * 2800.f;
}

void AAegisNPCCharacter::EnableChaosRagdoll(const FVector& Origin, float ImpulseStrength, const FVector& Dir)
{
	GetCharacterMovement()->DisableMovement();
	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	// 1. If a real SkeletalMesh asset is bound, trigger full UE5 Chaos ragdoll physics
	if (GetMesh() && GetMesh()->GetSkeletalMeshAsset())
	{
		GetMesh()->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
		GetMesh()->SetSimulatePhysics(true);
		GetMesh()->AddRadialImpulse(Origin, 800.f, ImpulseStrength, ERadialImpulseFalloff::RIF_Linear, true);
		return;
	}

	// 2. Otherwise burst & ragdoll-simulate every modular rigid body part cleanly in Chaos physics
	for (UStaticMeshComponent* Part : LimbParts)
	{
		if (!Part) continue;
		Part->DetachFromComponent(FDetachmentTransformRules::KeepWorldTransform);
		Part->SetCollisionProfileName(TEXT("PhysicsActor"));
		Part->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
		Part->SetSimulatePhysics(true);

		FVector PartPush = (Part->GetComponentLocation() - Origin);
		PartPush.Z = FMath::Max(PartPush.Z, 40.f);
		PartPush = (PartPush.GetSafeNormal() * 0.55f + Dir.GetSafeNormal() * 0.65f + FVector(0.f, 0.f, 0.6f)).GetSafeNormal();
		Part->AddImpulse(PartPush * ImpulseStrength * FMath::FRandRange(0.75f, 1.35f), NAME_None, true);
		Part->AddAngularImpulseInDegrees(FVector(FMath::FRandRange(-420.f, 420.f), FMath::FRandRange(-420.f, 420.f), FMath::FRandRange(-420.f, 420.f)), NAME_None, true);
	}
}

void AAegisNPCCharacter::RecoverFromKnockdown()
{
	bRecovering = false;
	if (GetCapsuleComponent())
	{
		GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	}
	GetCharacterMovement()->SetMovementMode(MOVE_Walking);
	PanicTimer = 8.f;
	if (TorsoPart)
	{
		TorsoPart->SetRelativeRotation(FRotator::ZeroRotator);
		TorsoPart->SetRelativeLocation(FVector(0.f, 0.f, 112.f));
	}
}

void AAegisNPCCharacter::ApplyImpact(const FVector& Origin, float Radius, float Damage, const FVector& ImpulseDir)
{
	const float Dist = FVector::Dist(GetActorLocation(), Origin);
	if (Dist > Radius || bKnockedOut) return;

	const float Falloff = FMath::Clamp(1.f - Dist / FMath::Max(1.f, Radius), 0.2f, 1.f);
	const float Applied = Damage * Falloff;
	Health = FMath::Max(0.f, Health - Applied);

	const FVector PushDir = (ImpulseDir.IsNearlyZero() ? (GetActorLocation() - Origin) : ImpulseDir).GetSafeNormal();
	const float LaunchForce = FMath::Clamp(Applied * 14.f + 380.f, 380.f, 1650.f);

	// Alert witnesses within 25 meters
	for (TActorIterator<AAegisNPCCharacter> It(GetWorld()); It; ++It)
	{
		if (*It != this && FVector::DistSquared(It->GetActorLocation(), Origin) < 2500.f * 2500.f)
		{
			It->TriggerAlarm(Origin);
		}
	}

	if (Health <= 0.f)
	{
		bKnockedOut = true;
		LimpSeverity = 1.f;
		EnableChaosRagdoll(Origin, LaunchForce, PushDir);
	}
	else if (Applied >= 25.f)
	{
		bRecovering = true;
		DownTimer = 2.6f;
		LimpSeverity = FMath::Clamp((85.f - Health) / 85.f, 0.25f, 0.85f);
		LaunchCharacter((PushDir + FVector(0.f, 0.f, 0.45f)).GetSafeNormal() * (LaunchForce * 0.65f), true, true);
		PanicTimer = 8.f;
	}
	else
	{
		LimpSeverity = FMath::Max(LimpSeverity, 0.25f);
		TriggerAlarm(Origin);
	}
}

void AAegisNPCCharacter::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (bKnockedOut) return;

	if (bRecovering)
	{
		DownTimer -= DeltaSeconds;
		if (TorsoPart)
		{
			TorsoPart->SetRelativeRotation(FRotator(-72.f, 0.f, 16.f));
			TorsoPart->SetRelativeLocation(FVector(0.f, 0.f, 45.f));
		}
		if (DownTimer <= 0.f) RecoverFromKnockdown();
		return;
	}

	PanicTimer = FMath::Max(0.f, PanicTimer - DeltaSeconds);
	const bool bPanicked = PanicTimer > 0.f;
	const float HurtScale = 1.f - 0.4f * LimpSeverity;
	GetCharacterMovement()->MaxWalkSpeed = (bPanicked ? 430.f : BaseWalkSpeed) * HurtScale;

	FVector ToTarget = WanderTarget - GetActorLocation();
	ToTarget.Z = 0.f;
	WanderCooldown -= DeltaSeconds;
	if (ToTarget.SizeSquared() < 140.f * 140.f || WanderCooldown <= 0.f)
	{
		PickNextWanderTarget();
		ToTarget = WanderTarget - GetActorLocation();
		ToTarget.Z = 0.f;
	}

	const FVector Dir = ToTarget.GetSafeNormal();
	const bool bFilm = (!bPanicked && Trait == ENPCTrait::Filmer);
	AddMovementInput(Dir, bFilm ? 0.25f : 1.f);

	// Procedural gait on modular limbs if skeletal mesh isn't assigned yet
	const float Speed = GetVelocity().Size2D();
	if (LeftLegPart && RightLegPart && TorsoPart)
	{
		GaitPhase += Speed * DeltaSeconds * 0.045f;
		const float Swing = FMath::Sin(GaitPhase) * FMath::Clamp(Speed / 220.f, 0.f, 1.f);
		const float LimpTilt = LimpSeverity * 12.f * FMath::Max(0.f, Swing);

		TorsoPart->SetRelativeLocation(FVector(0.f, 0.f, 112.f - LimpTilt * 0.4f - (bPanicked && Trait == ENPCTrait::Timid ? 18.f : 0.f)));
		TorsoPart->SetRelativeRotation(FRotator(bPanicked ? 14.f : 3.f, Swing * 8.f, LimpTilt));
		LeftLegPart->SetRelativeRotation(FRotator(Swing * 36.f, 0.f, 0.f));
		RightLegPart->SetRelativeRotation(FRotator(-Swing * 36.f, 0.f, 0.f));

		if (LeftArmPart && RightArmPart)
		{
			LeftArmPart->SetRelativeRotation(FRotator(-Swing * 34.f, 0.f, bPanicked ? -28.f : -6.f));
			RightArmPart->SetRelativeRotation(FRotator(bFilm ? -75.f : (Swing * 34.f), 0.f, bPanicked ? 28.f : 6.f));
		}
	}
}
