// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

class ABDI_Plan;
#include "../BDIDatabase.h"
#include "../BDI_Definitions.h"
#include "../Actor_Manager.h"
#include "GameFramework/Actor.h"

#include "BDI_Intention.generated.h"


USTRUCT(BlueprintType, Blueprintable)
struct FBeliefCaused
{
	GENERATED_BODY()
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BDI", meta = (AllowPrivateAccess = "true"))
	AgentID who;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BDI", meta = (AllowPrivateAccess = "true"))
	AgentID target;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BDI", meta = (AllowPrivateAccess = "true"))
	BeliefType type;
};

/**
 * 
 */
UCLASS(BlueprintType, Blueprintable)
class TFG2_API ABDI_Intention : public AActor
{
	GENERATED_BODY()
public:
	ABDI_Intention();
	~ABDI_Intention();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BDI")
	FString intentionID;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BDI")
	TSubclassOf<ABDI_Plan> plan;


	ABDI_Plan* real_plan = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BDI")
	IntentionType type;


	// EVENTO
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BDI")
	TArray<FBeliefCaused> beliefs;

	AgentID whoID;
	AgentID targetID;


	void addPlan(ABDI_Plan* p);

	void generatePlan(ABDI_Intention* i);

	void deletePlan();

	bool runPlan(AActor* who, AActor* target, UActor_Manager* m);

	void setAgents(AgentID w, AgentID t);
	void reset();

	/// <summary>
	/// devuelve el agente que hace la accion (generalmente será el propio actor)
	/// </summary>
	/// <returns></returns>
	AgentID getWho();
	AgentID getTarget();
};


