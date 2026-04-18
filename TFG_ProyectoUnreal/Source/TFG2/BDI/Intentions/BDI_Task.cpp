// Fill out your copyright notice in the Description page of Project Settings.


#include "BDI/BDI_Agent.h"
#include "BDI_Task.h"

UBDI_Task::UBDI_Task()
{
}

UBDI_Task::~UBDI_Task()
{
}

bool UBDI_Task::wasSuccesfull()
{
	return succesful;
}

void UBDI_Task::setAgents(AActor* w, AActor* t)
{
	who = w;
	target = t;
	event.who = who->GetComponentByClass<UBDI_Agent>()->getAgentID();
	event.target = target->GetComponentByClass<UBDI_Agent>()->getAgentID();
}

FBDI_UpdateEvent UBDI_Task::ThrowUpdateEvent()
{
	

	return event;
}


