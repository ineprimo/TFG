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


	// index de la tarea siewndo ejecutada, si es -1 no se esta ejecutando nada
	UPROPERTY(EditAnywhere)
	int current_task = -1;		
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<TSubclassOf<UBDI_Task>> tasks;

	bool run();

	void nextTask();
	void cancelPlan();
};
