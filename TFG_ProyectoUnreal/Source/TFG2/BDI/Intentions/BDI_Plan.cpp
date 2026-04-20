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
		ended = true;

		GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Emerald, FString::Printf(TEXT("task cancelada")));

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

			return true;

		}
	}

	return false;


	//if(next)
	//	GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Emerald, FString::Printf(TEXT("NEXT IS TRUE")));
	//else
	//	GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Emerald, FString::Printf(TEXT("bruh")));


	//if (tasks.IsValidIndex(current_task)) {
	//	// coge el objeto
	//	UBDI_Task* i = tasks[current_task].GetDefaultObject();

	//	// si esta en proceso salta
	//	if (i->started && !i->ended)
	//		return false;

	//	// settea quien y el target
	//	i->setAgents(who, target);
	//	i->resetSuccessful();
	//	next = false;
	//	//GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Emerald, FString::Printf(TEXT("XOXOOOOOOOOOOOO, %d"), tasks.Num()));

	//	// ejecuta la accion
	//	i->ExecTask();

	//	// si no se ha completado la tarea bien, ha habido un problema, se acaba el plan
	//	if (i->wasCancelled()) {
	//		return true;
	//	}
	//	if(!i->succesful)
	//		GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Emerald, FString::Printf(TEXT("XOXOOOOOOOOOOOO")));

	//	//GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Emerald, FString::Printf(TEXT("XOXOOOOOOOOOOOO")));
	//	if (i->wasSuccesfull()) {
	//		// pasa al siguiente task
	//		nextTask();

	//		GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Emerald, FString::Printf(TEXT("Ha entrado en successful")));

	//		// llama al evento si es que tiene
	//		FBDI_UpdateEvent event = i->ThrowUpdateEvent();
	//		m->addEvent(event);

	//		if (current_task >= tasks.Num())
	//			return true;
	//	}
	//}
	//return false;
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
