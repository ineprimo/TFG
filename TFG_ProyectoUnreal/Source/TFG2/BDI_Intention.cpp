// Fill out your copyright notice in the Description page of Project Settings.


#include "BDI_Intention.h"
#include "BDI_Plan.h"

UBDI_Intention::UBDI_Intention()
{
	
}

UBDI_Intention::~UBDI_Intention()
{
}

void UBDI_Intention::addPlan(UBDI_Plan* p)
{
}

void UBDI_Intention::deletePlan()
{
}

bool UBDI_Intention::runPlan()
{
	if (plan != nullptr) {
		// llama al execute del plan
		UBDI_Plan* i = plan.GetDefaultObject();

		// if the plan ended
		if (i->run()) {

			i->setCurrentTask(0);
			return true;
		}
	}
	return false;
}
