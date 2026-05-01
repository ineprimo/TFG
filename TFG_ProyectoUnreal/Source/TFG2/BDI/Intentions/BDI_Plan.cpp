// Fill out your copyright notice in the Description page of Project Settings.


#include "BDI_Plan.h"
#include <list>
#include "BDI_Task.h"


ABDI_Plan::ABDI_Plan()
{
	reset();
}

ABDI_Plan::~ABDI_Plan()
{
}

bool ABDI_Plan::run(AActor* who, AActor* target, UActor_Manager* m) {

	// si el indice NO es valido
	if (!tasks.IsValidIndex(current_task)) {
		ended = true;

		GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Emerald, FString::Printf(TEXT("current_task es invalido %d"), current_task));
		return true;
	}

	// si el indice es valido cogemos la tarea
	UBDI_Task* i = tasks[current_task].GetDefaultObject();

	i->setAgents(who, target);

	//GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Emerald, FString::Printf(TEXT("executing task")));
	i->ExecTask();

	if (i->wasCancelled()) {

		GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Emerald, FString::Printf(TEXT("task cancelada")));
		return true;
	}

	// si la tarea esta en proceso devolvemos false
	if (i->wasSuccesfull()) {

		// si la tarea no era la ultima resetteamos y devolvemos false
		if (current_task < tasks.Num()) {
			processingTask = false;
			GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Emerald, FString::Printf(TEXT("tarea actual be like %d"), current_task));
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

}

void ABDI_Plan::generateTasks(ABDI_Plan* p)
{
	for (int i = 0; i < tasks.Num(); i++) {

		// spawnea el plan
		FVector Location(0.0f, 0.0f, 0.0f);
		FRotator Rotation(0.0f, 0.0f, 0.0f);
		FActorSpawnParameters params = FActorSpawnParameters();

		params.Template = Cast<AActor>(tasks[i]);
		params.Owner = p;//Cast<AActor*>(i);

		/*ABDI_Plan* plan_ = GetWorld()->SpawnActor<ABDI_Plan>(
			plan.Get(),
			{ 0,0,0 },
			{ 0,0,0 }
		);*/
	}

}

void ABDI_Plan::nextTask()
{
	current_task++;
	next = true;

	if (current_task >= tasks.Num())
		ended = true;
}

void ABDI_Plan::cancelPlan()
{
	current_task = -1;
}

bool ABDI_Plan::planEnded()
{
	return tasks.IsValidIndex(current_task);
}

void ABDI_Plan::setCurrentTask(int i)
{
	current_task = i;
}

void ABDI_Plan::reset()
{

	current_task = 0;
	ended = false;

	// resettea todas las tareas
	for (int i = 0; i < tasks.Num(); i++) {
		UBDI_Task* t = tasks[i].GetDefaultObject();
		t->reset();
	}

}
