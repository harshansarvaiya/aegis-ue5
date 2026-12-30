#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AegisTypes.h"
#include "AegisNPCCharacter.generated.h"

class UStaticMeshComponent;

UCLASS()
class AEGISUE5_API AAegisNPCCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AAegisNPCCharacter();

	virtual void Tick(float DeltaSeconds) override;

	UFUNCTION(BlueprintCallable, Category = "AEGIS|NPC")
	void ApplyImpact(const FVector& Origin, float Radius, float Damage, const FVector& ImpulseDir);

	UFUNCTION(BlueprintCallable, Category = "AEGIS|NPC")
	void TriggerAlarm(const FVector& HazardOrigin);

	void SetNPCTrait(ENPCTrait NewTrait);
	bool IsKnockedOut() const { return bKnockedOut; }

protected:
	virtual void BeginPlay() override;

private:
	UPROPERTY(EditAnywhere, Category = "AEGIS|NPC")
	ENPCTrait Trait = ENPCTrait::Commuter;

	UPROPERTY(EditAnywhere, Category = "AEGIS|NPC")
	float Health = 100.f;

	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USceneComponent> VisualPivot;

	UPROPERTY(VisibleAnywhere)
	TArray<TObjectPtr<UStaticMeshComponent>> LimbParts;

	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> TorsoPart;

	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> HeadPart;

	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> RightArmPart;

	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> LeftArmPart;

	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> LeftLegPart;

	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> RightLegPart;

	bool bKnockedOut = false;
	bool bRecovering = false;
	float DownTimer = 0.f;
	float PanicTimer = 0.f;
	float LimpSeverity = 0.f;
	float GaitPhase = 0.f;
	float BaseWalkSpeed = 165.f;
	FVector WanderTarget = FVector::ZeroVector;
	float WanderCooldown = 0.f;

	void BuildProceduralBody();
	void EnableChaosRagdoll(const FVector& Origin, float ImpulseStrength, const FVector& Dir);
	void RecoverFromKnockdown();
	void PickNextWanderTarget();
};
