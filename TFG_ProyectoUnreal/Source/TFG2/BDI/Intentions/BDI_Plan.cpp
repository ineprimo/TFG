// Fill out your copyright notice in the Description page of Project Settings.


#include "BDI_Plan.h"
#include <list>
#include <vector>
#include "BDI_Task.h"


ABDI_Plan::ABDI_Plan()
{
	reset();
}

ABDI_Plan::~ABDI_Plan()
{
}

bool ABDI_Plan::run(AActor* who, AActor* target, UActor_Manager* m) {


	GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Emerald, FString::Printf(TEXT("real_task size is %d"), real_tasks.size()));

	// si el indice NO es valido
	if (current_task > real_tasks.size() || current_task < 0 || real_tasks.size() == 0) {
		ended = true;

		GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Emerald, FString::Printf(TEXT("current_task es invalido %d"), current_task));
		return true;
	}

	// si es nullptr
	if (real_tasks[current_task] == nullptr) {
		ended = true;
		GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Emerald, FString::Printf(TEXT("current_task es nullptr %d"), current_task));
		return true;
	}

	// si el indice es valido cogemos la tarea
	ABDI_Task* i = real_tasks[current_task];



	if (i == nullptr)
		return true;

	GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Emerald, FString::Printf(TEXT("current_task es %d"), current_task));


	i->setAgents(who, target);

	//GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Emerald, FString::Printf(TEXT("executing task")));
	i->ExecTask();

	//if (i->wasCancelled()) {

	//	GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Emerald, FString::Printf(TEXT("task cancelada")));
	//	return true;
	//}

	// si la tarea esta en proceso devolvemos false
	if (i->wasSuccesfull()) {

		// si la tarea no era la ultima resetteamos y devolvemos false
		if (current_task < tasks.Num()) {
			processingTask = false;
			GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Emerald, FString::Printf(TEXT("tarea actual be like %d"), current_task));
			nextTask();

			if (ended)
				return true;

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
	std::vector<ABDI_Task*> v = std::vector<ABDI_Task*>();

	for (int i = 0; i < tasks.Num(); i++) {

		// spawnea el plan
		FVector Location(0.0f, 0.0f, 0.0f);
		FRotator Rotation(0.0f, 0.0f, 0.0f);
		FActorSpawnParameters params = FActorSpawnParameters();

		params.Template = Cast<AActor>(tasks[i]);
		params.Owner = p;

		ABDI_Task* task = GetWorld()->SpawnActor<ABDI_Task>(
			tasks[i],
			{ 0,0,0 },
			{ 0,0,0 }
		);

		task->reset();
		v.push_back(task);

		// lo añade a la de verdad
		real_tasks.push_back(task);
	}



}

void ABDI_Plan::endPlan()
{
	while (real_tasks.size() > 0) {
		GetWorld()->DestroyActor(real_tasks[real_tasks.size() - 1]);
		real_tasks.pop_back();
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
		ABDI_Task* t = tasks[i].GetDefaultObject();
		t->reset();
	}

}
