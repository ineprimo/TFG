// Fill out your copyright notice in the Description page of Project Settings.


#include "BDI_Intention.h"
#include "BDI_Plan.h"

ABDI_Intention::ABDI_Intention()
{

}

ABDI_Intention::~ABDI_Intention()
{
}

void ABDI_Intention::addPlan(ABDI_Plan* p)
{
}

void ABDI_Intention::generatePlan(ABDI_Intention* i)
{
	// spawnea el plan
	FVector Location(0.0f, 0.0f, 0.0f);
	FRotator Rotation(0.0f, 0.0f, 0.0f);
	FActorSpawnParameters params = FActorSpawnParameters();

	params.Template = Cast<AActor>(plan);
	params.Owner = i;//Cast<AActor*>(i);

	ABDI_Plan* plan_ = GetWorld()->SpawnActor<ABDI_Plan>(
		plan.Get(),
		{ 0,0,0 },
		{ 0,0,0 }
	);

	// genera los tasks del plan
	plan_->generateTasks(plan_);

}

void ABDI_Intention::deletePlan()
{
}

bool ABDI_Intention::runPlan(AActor* w, AActor* t, UActor_Manager* m)
{
	if (w == nullptr)
		return false;

	if (plan != nullptr) {
		// llama al execute del plan
		ABDI_Plan* i = plan.GetDefaultObject();

		// if the plan ended
		bool success = false;
		success = i->run(w, t, m);
		/*if(success)
			GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Emerald, FString::Printf(TEXT("plan was true")));
		else
			GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Emerald, FString::Printf(TEXT("plan was false")));*/


		if (success) {

			i->setCurrentTask(0);

			if (i->ended) {
				return true;
			}
		}
	}
	return false;
}

void ABDI_Intention::setAgents(AgentID w, AgentID t)
{
	whoID = w;
	targetID = t;
}

void ABDI_Intention::reset()
{
	//Cast<UBDI_Plan>(plan)->reset();
	if (IsValid(plan)) {
		ABDI_Plan* i = plan.GetDefaultObject();

		i->reset();
	}
}


AgentID ABDI_Intention::getWho()
{
	return whoID;
}

AgentID ABDI_Intention::getTarget()
{
	return targetID;
}
