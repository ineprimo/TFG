// Fill out your copyright notice in the Description page of Project Settings.


#include "BDI_Task.h"

BDI_Task::BDI_Task()
{
}

BDI_Task::~BDI_Task()
{
}

void BDI_Task::OpenNative_Implementation()
{
	GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Emerald, TEXT("no task defined yet"));
}
