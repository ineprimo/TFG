// Fill out your copyright notice in the Description page of Project Settings.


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
}

void UBDI_Task::ThrowUpdateEvent()
{
}


