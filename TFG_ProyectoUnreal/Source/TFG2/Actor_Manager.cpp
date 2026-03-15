// Fill out your copyright notice in the Description page of Project Settings.


#include "Actor_Manager.h"
#include "BDI/BDI_Agent.h"
//#include "BDI/BDIDatabase.h"

// Sets default values for this component's properties
UActor_Manager::UActor_Manager()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;


	database = BDIDatabase();


	setAgents();
	// ...

}


// Called when the game starts
void UActor_Manager::BeginPlay()
{
	Super::BeginPlay();

	// ...


}



// Called every frame
void UActor_Manager::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UActor_Manager::setAgents()
{
	GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Yellow, "heeeeeeeeeeeeeeeeeeeeseung");


		GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Yellow, "enhypen is 7");


	for (int i = 0; i < agents.Num(); i++) {

		auto a = agents[i].GetDefaultObject()->FindComponentByClass<UBDI_Agent>(); // ->setBDI(database);
		
		a->setBDI(database);
		// esta linea hace que pete el fokin motor bruh
		//agents[i].GetDefaultObject()->FindComponentByClass<UBDI_Agent>()->setBDI(database);
	}

}

