// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "../BDI_Definitions.h"
#include "../Actor_Manager.h"
class ABDI_Task;


#include "BDI_Plan.generated.h"

/**
 * 
 */
UCLASS(Blueprintable)
class TFG2_API ABDI_Plan : public AActor
{
	GENERATED_BODY()
public:
	ABDI_Plan();
	~ABDI_Plan();

	// index de la tarea siendo ejecutada, si es -1 no se esta ejecutando nada
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int current_task = -1;		


	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TArray<TSubclassOf<ABDI_Task>> tasks;

	// real tasks that get executed
	std::vector<ABDI_Task*> real_tasks = std::vector<ABDI_Task*>();

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool ended = false;
	bool next = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool processingTask = false;



	bool run(AActor* who, AActor* target, UActor_Manager* m);

	void generateTasks(ABDI_Plan* p);
	void endPlan();

	void nextTask();
	void cancelPlan();
	bool planEnded();
	void setCurrentTask(int i);

	void reset();
};
