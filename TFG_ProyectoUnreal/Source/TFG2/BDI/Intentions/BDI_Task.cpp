// Fill out your copyright notice in the Description page of Project Settings.


#include "BDI/BDI_Agent.h"
#include "BDI_Task.h"
#include "UObject/UnrealTypePrivate.h"
#include "UObject/UnrealType.h"
#include "UObject/PropertyPathFunctions.h"

UBDI_Task::UBDI_Task()
{
	succesful = false;
}

UBDI_Task::~UBDI_Task()
{
}

bool UBDI_Task::wasSuccesfull()
{
	return succesful;
}

bool UBDI_Task::hasEnded()
{
	return ended;
}

bool UBDI_Task::wasCancelled()
{
	return cancelled;
}
void UBDI_Task::reset()
{
	succesful = false;
	cancelled = false;
	ended = false;
	started = false;

	resetTimer();

	FProperty* Prop = GetClass()->FindPropertyByName("timer");
	if (Prop != nullptr) {
		float* ValuePtr = Prop->ContainerPtrToValuePtr<float>(this);
		if (ValuePtr != nullptr)
			*ValuePtr = 0.f;
	}

	//UFloatProperty* FloatProp = FindField(GetClass(), "timer");
	//if (FloatProp != NULL)
	//{
	//	float* FloatPtr = FloatProp->GetPropertyValue_InContainer(this);
	//	if (FloatPtr != NULL)
	//	{
	//		float MyFloat = *FloatPtr;
	//	}
	//}
}

void UBDI_Task::setAgents(AActor* w, AActor* t)
{
	who = w;
	target = t;
	if (w != nullptr)
		event.who = who->GetComponentByClass<UBDI_Agent>()->getAgentID();
	else
		event.who = AgentID::No_one;

	if (t != nullptr)
		event.target = target->GetComponentByClass<UBDI_Agent>()->getAgentID();
	else
		event.target = AgentID::No_one;
}

void UBDI_Task::resetSuccessful()
{
	succesful = false;
}

FBDI_UpdateEvent UBDI_Task::ThrowUpdateEvent()
{
	return event;
}


