#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "AegisCityManager.generated.h"

class UStaticMeshComponent;

UCLASS()
class AEGISUE5_API AAegisCityManager : public AActor
{
	GENERATED_BODY()

public:
	AAegisCityManager();

	UFUNCTION(BlueprintCallable, Category = "AEGIS|Destruction")
	int32 ApplyBlastDamage(const FVector& Origin, float Radius, float Damage, const FVector& ImpulseDir);

	int32 GetCollapsedChunkCount() const { return CollapsedChunks; }

protected:
	virtual void BeginPlay() override;

private:
	struct FCityBlockChunk
	{
		TWeakObjectPtr<UStaticMeshComponent> Comp;
		float Health = 100.f;
		bool bCollapsed = false;
	};

	TArray<FCityBlockChunk> Chunks;
	int32 CollapsedChunks = 0;

	void EnsureLumenEnvironment();
	void BuildRoadAndGround();
	void BuildSkylineBlocks();
	void SpawnNPCCrowd();
};
