// Fill out your copyright notice in the Description page of Project Settings.


#include "BDI_Task.h"

UBDI_Task::UBDI_Task()
{
}

UBDI_Task::~UBDI_Task()
{
}

void UBDI_Task::OpenNative_Implementation()
{
	GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Emerald, TEXT("no task defined yet"));
}
