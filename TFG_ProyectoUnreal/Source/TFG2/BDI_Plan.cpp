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

//void UBDI_Plan::PostInitProperties()
//{
//	current_task = 0;

	//GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Yellow, FString::Printf(TEXT("UObject begin play")));
//}


bool UBDI_Plan::run() {

	if (tasks.IsValidIndex(current_task)) {

		UBDI_Task* i = tasks[current_task].GetDefaultObject();
		i->ExecTask();

		nextTask();

		return i->wasSuccesfull();
	}
	return false;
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
