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

	if (tasks.IsValidIndex(current_task)) {
		// coge el objeto
		UBDI_Task* i = tasks[current_task].GetDefaultObject();

		// settea quien y el target
		i->setAgents(who, target);

		// ejecuta la accion
		i->ExecTask();

		// si no se ha completado la tarea bien, ha habido un problema, se acaba el plan
		if (i->wasCancelled()) {
			GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Emerald, FString::Printf(TEXT("XOXOOOOOOOOOOOO")));
			return true;
		}

		// pasa al siguiente task
		nextTask();

		// llama al evento si es que tiene
		FBDI_UpdateEvent event = i->ThrowUpdateEvent();
		m->addEvent(event);

		//GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Emerald, FString::Printf(TEXT("XOXOOOOOOOOOOOO")));


		if (i->wasSuccesfull()) {
			return true;
		}

		return false;
	}
	return true;
}

void UBDI_Plan::nextTask()
{
	current_task++;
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
