// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
class UBDI_Task;


#include "BDI_Plan.generated.h"

/**
 * 
 */
UCLASS(Blueprintable)
class TFG2_API UBDI_Plan : public UObject
{
	GENERATED_BODY()
public:
	UBDI_Plan();
	~UBDI_Plan();

	//void PostInitProperties() override;

	// index de la tarea siendo ejecutada, si es -1 no se esta ejecutando nada
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int current_task = -1;		
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<TSubclassOf<UBDI_Task>> tasks;

	bool run();

	void nextTask();
	void cancelPlan();
	bool planEnded();
	void setCurrentTask(int i);
};
