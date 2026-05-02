// Fill out your copyright notice in the Description page of Project Settings.


#include "BDI/BDI_Agent.h"
#include "BDI_Task.h"
#include "UObject/UnrealTypePrivate.h"
#include "UObject/UnrealType.h"
#include "UObject/PropertyPathFunctions.h"

ABDI_Task::ABDI_Task()
{
	succesful = false;
}

ABDI_Task::~ABDI_Task()
{
}

bool ABDI_Task::wasSuccesfull()
{
	return succesful;
}

bool ABDI_Task::hasEnded()
{
	return ended;
}

bool ABDI_Task::wasCancelled()
{
	return cancelled;
}
void ABDI_Task::reset()
{
	succesful = false;
	cancelled = false;
	ended = false;
	started = false;

	resetTimer();
}

void ABDI_Task::setAgents(AActor* w, AActor* t)
{
	// event
	if (w != nullptr) {
		who = w;
		event.who = who->GetComponentByClass<UBDI_Agent>()->getAgentID();
	}
	else {
		who = nullptr;
		event.who = AgentID::No_one;

	}

	if (t != nullptr) {
		target = t;
		event.target = target->GetComponentByClass<UBDI_Agent>()->getAgentID();

	}
	else {
		event.target = AgentID::No_one;
		target = nullptr;

	}
}

void ABDI_Task::resetSuccessful()
{
	succesful = false;
}

FBDI_UpdateEvent ABDI_Task::ThrowUpdateEvent()
{
	return event;
}


