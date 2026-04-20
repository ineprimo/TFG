// Fill out your copyright notice in the Description page of Project Settings.


#include "BDI_Plan.h"
#include <list>
#include "BDI_Task.h"


UBDI_Plan::UBDI_Plan()
{
}

UBDI_Plan::~UBDI_Plan()
{
}

bool UBDI_Plan::run(AActor* who, AActor* target, UActor_Manager* m) {

	GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Emerald, FString::Printf(TEXT("current task %d"), current_task));

	if (tasks.IsValidIndex(current_task)) {
		// coge el objeto
		UBDI_Task* i = tasks[current_task].GetDefaultObject();

		// settea quien y el target
		i->setAgents(who, target);

		GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Emerald, FString::Printf(TEXT("XOXOOOOOOOOOOOO, %d"), tasks.Num()));

		// ejecuta la accion
		i->ExecTask();

		// si no se ha completado la tarea bien, ha habido un problema, se acaba el plan
		if (i->wasCancelled()) {
			return true;
		}


		//GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Emerald, FString::Printf(TEXT("XOXOOOOOOOOOOOO")));
		if (i->wasSuccesfull()) {
			// pasa al siguiente task
			nextTask();

			//GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Emerald, FString::Printf(TEXT("XOXOOOOOOOOOOOO")));

			// llama al evento si es que tiene
			FBDI_UpdateEvent event = i->ThrowUpdateEvent();
			m->addEvent(event);
		}

		return false;
	}
	return true;
}

void UBDI_Plan::nextTask()
{
	current_task++;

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
