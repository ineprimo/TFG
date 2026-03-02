// Fill out your copyright notice in the Description page of Project Settings.


#include "BDI_Agent.h"
#include "Intentions/BDI_Intention.h"

// Sets default values for this component's properties
UBDI_Agent::UBDI_Agent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

	// ...
}


// Called when the game starts
void UBDI_Agent::BeginPlay()
{
	Super::BeginPlay();

	// ...
	
}


// Called every frame
void UBDI_Agent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	//GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Yellow, agentName);
	// ...

	runAgentLoop();
}

bool UBDI_Agent::runAgentLoop()
{
	// process/update Beliefs
	//

	// process events (si hacemos una cola de eventos (rentaria tbh)

	// process intentions if there are any
	if (!Intentions.IsEmpty()) {

		UBDI_Intention* i = Intentions.begin()->GetDefaultObject();
		bool success = i->runPlan();

		if (success) {
			Intentions.RemoveAt(0);
		}
	}
	//GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, FString::Printf(TEXT("Agent %s is percieving the world"), *agentName));

	return false;
}

