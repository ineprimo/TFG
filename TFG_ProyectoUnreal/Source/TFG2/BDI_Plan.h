// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include<list>
#include "CoreMinimal.h"

class BDI_Task;


#include "BDI_Plan.generated.h"

/**
 * 
 */
UCLASS()
class TFG2_API UBDI_Plan : public UClass
{
	GENERATED_BODY()
public:
	UBDI_Plan();
	~UBDI_Plan();


	// index de la tarea siewndo ejecutada, si es -1 no se esta ejecutando nada
	int current_task = -1;		
	std::list<BDI_Task> tasks;

	bool run();

	void nextTask();
	void cancelPlan();
};
