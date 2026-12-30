#pragma once

#include "CoreMinimal.h"
#include "AegisTypes.generated.h"

UENUM(BlueprintType)
enum class ESuitPhase : uint8
{
	Armored     UMETA(DisplayName = "Armored"),
	Exiting     UMETA(DisplayName = "Stepping Out"),
	OutOfSuit   UMETA(DisplayName = "Tony Stark"),
	Recalling   UMETA(DisplayName = "Suit Incoming"),
	Assembling  UMETA(DisplayName = "Locking On")
};

UENUM(BlueprintType)
enum class ENPCTrait : uint8
{
	Commuter UMETA(DisplayName = "Commuter"),
	Filmer   UMETA(DisplayName = "Filmer"),
	Timid    UMETA(DisplayName = "Timid"),
	Social   UMETA(DisplayName = "Social"),
	Curious  UMETA(DisplayName = "Curious")
};
