// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BDI_Desire_Intentions.h"
#include "BDI_Desire.generated.h"


/**
 * 
 */
UCLASS(BlueprintType, Blueprintable)
class TFG2_API UBDI_Desire : public UObject
{
	GENERATED_BODY()
public:
	UBDI_Desire();
	~UBDI_Desire();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FConnection desire;


	bool isEqual(DesireType_WIP d);
};
