// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BDI_Definitions.generated.h"
/**
 * 
 */


UENUM(BlueprintType)
enum BeliefType {
	None,
	Has,
	Hate,
	Love
};

UENUM(BlueprintType)
enum class DesireType : uint8 {
	None,
	Kill,
	Kiss
};

UENUM(BlueprintType)
enum class IntentionType : uint8 {
	None,
	Kiss,
	Kill
};








// ------- no creo que haga falta esto
UCLASS(BlueprintType, Blueprintable)
class TFG2_API UBDI_Definitions : public UClass
{
	GENERATED_BODY()
public:
	UBDI_Definitions();
	~UBDI_Definitions();
};


