// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

class UBDI_Plan;
#include "../BDIDatabase.h"
#include "../BDI_Definitions.h"

#include "BDI_Intention.generated.h"



/**
 * 
 */
UCLASS(BlueprintType, Blueprintable)
class TFG2_API UBDI_Intention : public UObject
{
	GENERATED_BODY()
public:
	UBDI_Intention();
	~UBDI_Intention();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BDI")
	FString intentionID;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BDI")
	TSubclassOf<UBDI_Plan> plan;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BDI")
	IntentionType type;

	void addPlan(UBDI_Plan* p);
	void deletePlan();

	bool runPlan();
};
