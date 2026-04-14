// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

//#include "BDI_DesireBase.h"
#include "../Intentions/BDI_Intention.h"
#include "CoreMinimal.h"
#include "BDI_Desire_Intentions.generated.h"


UENUM(BlueprintType)
enum class DesireType_WIP : uint8 
{
	NONE	UMETA(Hidden),
	LET_IT_BE_KNOWN_THAT_IM_A_DIVA	UMETA(DisplayName = "LET_IT_BE_KNOWN_THAT_IM_A_DIVA"),
	DANCE	UMETA(DisplayName = "DANCE")
};

USTRUCT(BlueprintType)
struct FConnection
{
	GENERATED_BODY()


	UPROPERTY(EditAnywhere)
	DesireType_WIP type;

	UPROPERTY(EditAnywhere)
	TArray<TSubclassOf<ABDI_Intention>> intentions;

};


USTRUCT(BlueprintType)
struct FDesire_Intention 
{
	GENERATED_BODY()


	UPROPERTY(EditAnywhere)
	TArray<FConnection> connections;
};


