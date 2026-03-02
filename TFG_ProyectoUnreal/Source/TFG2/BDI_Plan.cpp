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
		//std::list<BDI_Task>::iterator it = tasks.begin();
		// get the current iterator
		//advance(it, current_task);

		//it->OpenNative_Implementation();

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
