// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

#include "BDI_TaskType.h"

/**
 * 
 */
class TFG2_API BDI_Task
{
public:
	BDI_Task();
	~BDI_Task();

	UPROPERTY(EditAnywhere, Category = "BDI")
	TaskType type;


protected:
	 
	virtual void OpenNative_Implementation();
};
