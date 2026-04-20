// Fill out your copyright notice in the Description page of Project Settings.


#include "BDI_Plan.h"
#include <list>
#include "BDI_Task.h"


UBDI_Plan::UBDI_Plan()
{
	ended = false;
}

UBDI_Plan::~UBDI_Plan()
{
}

bool UBDI_Plan::run(AActor* who, AActor* target, UActor_Manager* m) {



	// si el indice NO es valido
	if (!tasks.IsValidIndex(current_task)) {
		ended = true;

		GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Emerald, FString::Printf(TEXT("current_task es invalido")));
		return true;
	}

	// si el indice es valido cogemos la tarea
	UBDI_Task* i = tasks[current_task].GetDefaultObject();

	i->setAgents(who, target);
	i->ExecTask();

	if (i->wasCancelled()) {

		GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Emerald, FString::Printf(TEXT("task cancelada")));
		
		i->reset();
		return true;
	}
		

	// si la tarea esta en proceso devolvemos false
	if (i->wasSuccesfull()) {
		processingTask = false;

		// si la tarea no era la ultima resetteamos y devolvemos false
		if (current_task < tasks.Num()) {
			nextTask();

			return false;
		}
		// si es mayor o igual es que nos hemos quedado sin tareas y gemos acabado
		else {
			ended = true;
			GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Emerald, FString::Printf(TEXT("nos hemos quedado sin tasks")));
			i->reset();
			return true;

		}
	}

	return false;

}

void UBDI_Plan::nextTask()
{
	current_task++;
	next = true;

	if (current_task >= tasks.Num())
		ended = true;
}

void UBDI_Plan::cancelPlan()
{
	current_task = -1;
}

bool UBDI_Plan::planEnded()
{
	return tasks.IsValidIndex(current_task);
}

void UBDI_Plan::setCurrentTask(int i)
{
	current_task = i;
}
