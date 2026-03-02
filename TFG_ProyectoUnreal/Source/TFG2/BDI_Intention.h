// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

class UBDI_Plan;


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

	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category = "BDI")
	TSubclassOf<UBDI_Plan> plan;

	void addPlan(UBDI_Plan* p);
	void deletePlan();

	bool runPlan();
};
