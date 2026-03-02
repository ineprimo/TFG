// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include <stack>

/**
 * 
 */
class TFG2_API Plan
{
public:
	Plan();
	~Plan();


	//std::stack<callba> plans;
	
	/// <summary>
	/// Executes the plan 
	/// </summary>
	/// <returns></returns>
	bool run_plan();
};
