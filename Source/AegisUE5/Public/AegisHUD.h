#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "AegisHUD.generated.h"

UCLASS()
class AEGISUE5_API AAegisHUD : public AHUD
{
	GENERATED_BODY()

public:
	virtual void DrawHUD() override;
};
