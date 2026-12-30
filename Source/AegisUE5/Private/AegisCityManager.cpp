#include "AegisCityManager.h"
#include "AegisNPCCharacter.h"
#include "AegisVisuals.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/SkyLightComponent.h"
#include "Components/SkyAtmosphereComponent.h"
#include "Components/VolumetricCloudComponent.h"
#include "Components/ExponentialHeightFogComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/DirectionalLight.h"
#include "Engine/SkyLight.h"
#include "Engine/ExponentialHeightFog.h"
#include "Kismet/GameplayStatics.h"
#include "EngineUtils.h"
#include "Engine/World.h"

AAegisCityManager::AAegisCityManager()
{
	PrimaryActorTick.bCanEverTick = false;
}

void AAegisCityManager::BeginPlay()
{
	Super::BeginPlay();
	EnsureLumenEnvironment();
	BuildRoadAndGround();
	BuildSkylineBlocks();
	SpawnNPCCrowd();
}

void AAegisCityManager::EnsureLumenEnvironment()
{
	UWorld* World = GetWorld();
	if (!World) return;

	if (!UGameplayStatics::GetActorOfClass(World, ADirectionalLight::StaticClass()))
	{
		ADirectionalLight* Sun = World->SpawnActor<ADirectionalLight>(FVector(0.f, 0.f, 5000.f), FRotator(-24.f, -40.f, 0.f));
		if (UDirectionalLightComponent* DLC = Sun ? Sun->FindComponentByClass<UDirectionalLightComponent>() : nullptr)
		{
			DLC->SetIntensity(8.f);
			DLC->SetLightColor(FLinearColor(1.f, 0.88f, 0.72f));
			DLC->SetAtmosphereSunLight(true);
		}
	}

	if (!UGameplayStatics::GetActorOfClass(World, ASkyLight::StaticClass()))
	{
		ASkyLight* SkyLight = World->SpawnActor<ASkyLight>(FVector::ZeroVector, FRotator::ZeroRotator);
		if (USkyLightComponent* SLC = SkyLight ? SkyLight->GetLightComponent() : nullptr)
		{
			SLC->bRealTimeCapture = true;
			SLC->SetIntensity(1.35f);
		}
	}

	if (!UGameplayStatics::GetActorOfClass(World, ASkyAtmosphere::StaticClass()))
	{
		World->SpawnActor<ASkyAtmosphere>(FVector::ZeroVector, FRotator::ZeroRotator);
	}
	if (!UGameplayStatics::GetActorOfClass(World, AVolumetricCloud::StaticClass()))
	{
		World->SpawnActor<AVolumetricCloud>(FVector::ZeroVector, FRotator::ZeroRotator);
	}
	if (!UGameplayStatics::GetActorOfClass(World, AExponentialHeightFog::StaticClass()))
	{
		AExponentialHeightFog* Fog = World->SpawnActor<AExponentialHeightFog>(FVector::ZeroVector, FRotator::ZeroRotator);
		if (UExponentialHeightFogComponent* EFC = Fog ? Fog->GetComponent() : nullptr)
		{
			EFC->bEnableVolumetricFog = true;
			EFC->SetFogDensity(0.008f);
		}
	}
}

void AAegisCityManager::BuildRoadAndGround()
{
	USceneComponent* Root = GetRootComponent();
	if (!Root)
	{
		Root = NewObject<USceneComponent>(this, TEXT("CityRoot"));
		SetRootComponent(Root);
		Root->RegisterComponent();
	}

	// Main city ground slab (UE units in cm: 600m x 600m city grid)
	AegisVisuals::SpawnShape(this, Root, TEXT("/Engine/BasicShapes/Cube.Cube"), TEXT("GroundAsphalt"),
		FVector(0.f, 0.f, -50.f), FRotator::ZeroRotator, FVector(650.f, 650.f, 1.f),
		FLinearColor(0.045f, 0.052f, 0.065f), true);

	// Central wide avenue lane strips & sidewalks
	for (int32 i = -3; i <= 3; ++i)
	{
		AegisVisuals::SpawnShape(this, Root, TEXT("/Engine/BasicShapes/Cube.Cube"), *FString::Printf(TEXT("Avenue_%d"), i + 10),
			FVector(i * 4500.f, 0.f, 2.f), FRotator::ZeroRotator, FVector(12.f, 620.f, 0.04f),
			FLinearColor(0.08f, 0.09f, 0.11f), true);
	}
}

void AAegisCityManager::BuildSkylineBlocks()
{
	USceneComponent* Root = GetRootComponent();
	const FLinearColor GlassColors[] = {
		FLinearColor(0.14f, 0.24f, 0.34f),
		FLinearColor(0.22f, 0.25f, 0.30f),
		FLinearColor(0.10f, 0.18f, 0.26f),
		FLinearColor(0.28f, 0.24f, 0.22f)
	};

	// Spawn 18 multi-storey Chaos-destructible skyscraper stacks cleanly outside central spawn lane
	int32 BlockIdx = 0;
	for (int32 gx = -2; gx <= 2; ++gx)
	{
		for (int32 gy = -2; gy <= 2; ++gy)
		{
			if (gx == 0 && FMath::Abs(gy) <= 1) continue; // Keep central avenue clear for takeoff & street tests

			const float BX = gx * 4500.f + 1600.f;
			const float BY = gy * 4500.f;
			const int32 Floors = FMath::RandRange(4, 10);
			const FLinearColor Color = GlassColors[BlockIdx++ % UE_ARRAY_COUNT(GlassColors)];
			const float WidthScale = FMath::FRandRange(12.f, 18.f);

			for (int32 f = 0; f < Floors; ++f)
			{
				const float FZ = 200.f + f * 410.f;
				UStaticMeshComponent* Slab = AegisVisuals::SpawnShape(
					this, Root, TEXT("/Engine/BasicShapes/Cube.Cube"),
					*FString::Printf(TEXT("Tower_%d_%d"), BlockIdx, f),
					FVector(BX, BY, FZ), FRotator::ZeroRotator,
					FVector(WidthScale, WidthScale, 3.85f),
					Color * (0.85f + 0.03f * f), true);

				Slab->SetCollisionProfileName(TEXT("BlockAll"));
				Slab->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
				Chunks.Add({ Slab, 90.f, false });
			}
		}
	}
}

void AAegisCityManager::SpawnNPCCrowd()
{
	UWorld* World = GetWorld();
	if (!World) return;

	const ENPCTrait AllTraits[] = {
		ENPCTrait::Commuter, ENPCTrait::Filmer, ENPCTrait::Timid, ENPCTrait::Social, ENPCTrait::Curious
	};

	for (int32 i = 0; i < 36; ++i)
	{
		const float X = FMath::FRandRange(-4200.f, 4200.f);
		const float Y = FMath::FRandRange(-5500.f, 5500.f);
		FActorSpawnParameters Params;
		Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
		if (AAegisNPCCharacter* NPC = World->SpawnActor<AAegisNPCCharacter>(AAegisNPCCharacter::StaticClass(), FVector(X, Y, 95.f), FRotator(0.f, FMath::FRandRange(-180.f, 180.f), 0.f), Params))
		{
			NPC->SetNPCTrait(AllTraits[i % UE_ARRAY_COUNT(AllTraits)]);
		}
	}
}

int32 AAegisCityManager::ApplyBlastDamage(const FVector& Origin, float Radius, float Damage, const FVector& ImpulseDir)
{
	int32 CollapsedNow = 0;
	for (FCityBlockChunk& Chunk : Chunks)
	{
		UStaticMeshComponent* Comp = Chunk.Comp.Get();
		if (!Comp || Chunk.bCollapsed) continue;

		const float Dist = FVector::Dist(Comp->GetComponentLocation(), Origin);
		if (Dist > Radius + 600.f) continue;

		const float Factor = FMath::Clamp(1.f - Dist / (Radius + 600.f), 0.15f, 1.f);
		Chunk.Health -= Damage * Factor;

		if (Chunk.Health <= 0.f)
		{
			Chunk.bCollapsed = true;
			CollapsedNow++;
			CollapsedChunks++;

			Comp->DetachFromComponent(FDetachmentTransformRules::KeepWorldTransform);
			Comp->SetSimulatePhysics(true);
			const FVector BlastOut = (Comp->GetComponentLocation() - Origin + ImpulseDir * 200.f).GetSafeNormal();
			Comp->AddImpulse(BlastOut * FMath::Clamp(Damage * 18.f, 800.f, 3400.f), NAME_None, true);

			// Collapsing masonry injures NPCs on the sidewalk underneath
			if (UWorld* World = GetWorld())
			{
				const FVector HitFloor(Comp->GetComponentLocation().X, Comp->GetComponentLocation().Y, 80.f);
				for (TActorIterator<AAegisNPCCharacter> It(World); It; ++It)
				{
					It->ApplyImpact(HitFloor, 950.f, 85.f, BlastOut);
				}
			}
		}
	}
	return CollapsedNow;
}
