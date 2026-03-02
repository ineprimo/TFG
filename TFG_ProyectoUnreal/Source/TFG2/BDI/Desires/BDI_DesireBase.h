// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

class UBDI_Desire;
#include "BDI_Desire_Intentions.h"
#include "BDI_DesireBase.generated.h"
/**
 * 
 */


UCLASS(BlueprintType, Blueprintable)
class TFG2_API UBDI_DesireBase : public UObject
{
	GENERATED_BODY()
public:
	UBDI_DesireBase();
	~UBDI_DesireBase();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FDesire_Intention connections;


};



