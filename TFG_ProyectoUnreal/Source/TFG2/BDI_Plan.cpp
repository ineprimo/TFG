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

bool UBDI_Plan::run() {

	if (tasks.IsValidIndex(current_task)) {

		UBDI_Task* i = tasks[current_task].GetDefaultObject();
		i->ExecTask();

		return true;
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
