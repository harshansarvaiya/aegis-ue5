#include "AegisGameMode.h"
#include "AegisStarkCharacter.h"
#include "AegisHUD.h"
#include "AegisCityManager.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInterface.h"
#include "UObject/ConstructorHelpers.h"
#include "EngineUtils.h"
#include "Engine/World.h"

AAegisGameMode::AAegisGameMode()
{
	DefaultPawnClass = AAegisStarkCharacter::StaticClass();
	HUDClass = AAegisHUD::StaticClass();

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeFinder(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (CubeFinder.Succeeded()) CubeAsset = CubeFinder.Object;

	static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereFinder(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
	if (SphereFinder.Succeeded()) SphereAsset = SphereFinder.Object;

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CylFinder(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
	if (CylFinder.Succeeded()) CylinderAsset = CylFinder.Object;

	static ConstructorHelpers::FObjectFinder<UStaticMesh> ConeFinder(TEXT("/Engine/BasicShapes/Cone.Cone"));
	if (ConeFinder.Succeeded()) ConeAsset = ConeFinder.Object;

	static ConstructorHelpers::FObjectFinder<UMaterialInterface> MatFinder(TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
	if (MatFinder.Succeeded()) BasicColorMatAsset = MatFinder.Object;
}

void AAegisGameMode::BeginPlay()
{
	Super::BeginPlay();

	// Auto-spawn city, Lumen sky/sun, destructible skyline & interactive NPCs if opening a blank default level
	UWorld* World = GetWorld();
	if (!World) return;

	bool bHasCity = false;
	for (TActorIterator<AAegisCityManager> It(World); It; ++It)
	{
		bHasCity = true;
		break;
	}
	if (!bHasCity)
	{
		World->SpawnActor<AAegisCityManager>(AAegisCityManager::StaticClass(), FVector::ZeroVector, FRotator::ZeroRotator);
	}
}
