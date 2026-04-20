// Fill out your copyright notice in the Description page of Project Settings.


#include "Actor_Manager.h"
#include "BDI/BDI_Agent.h"
#include "Engine/Engine.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/GameStateBase.h"
#include "BDI/BDIDatabase.h"
#include "Components/SceneComponent.h"
#include "UObject/UObjectGlobals.h"
#include "BDI/Intentions/BDI_Intention.h"

// Sets default values for this component's properties
UActor_Manager::UActor_Manager()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;

}


// Called when the game starts
void UActor_Manager::BeginPlay()
{
	Super::BeginPlay();

	database = std::make_unique<BDIDatabase>();

	setAgents();
	resetIntentions();

}



// Called every frame
void UActor_Manager::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}

void UActor_Manager::setAgents()
{
	//GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Yellow, FString::FromInt(agents.Num()));


	for (int i = 0; i < agents.Num(); i++) {

		auto a = agents[i]->FindComponentByClass<UBDI_Agent>(); // ->setBDI(database);
		
		// le pasa este componente
		a->setBDIManager(this);
		a->setBDI(database.get());
	}

}

void UActor_Manager::resetIntentions()
{
	for (int i = 0; i < intentions.Num(); i++)
	{
		intentions[i].GetDefaultObject()->reset();
	}
}

std::vector<std::unique_ptr<Intention>> UActor_Manager::checkIntentions(const std::vector<Belief>& b, const std::vector<Desire>& d)
{
	std::vector<std::unique_ptr<Intention>> sol = std::vector<std::unique_ptr<Intention>>();

	// esto hace que pete lol
	// recorre sus deseos y busca las intenciones que cuadren segun las reglas
	//for (int i = 0; i < d.size(); i++) {
	//	// llama al database con los beliefs y el deseo especifico y devuelve una intencion o posible intencion
	//	sol.push_back(database->getIntention(b, d[i]->clone()));
	//}

	return sol;
}

void UActor_Manager::addEvent(FBDI_UpdateEvent event)
{
	pendingEvents.push(event);
}

std::queue<FBDI_UpdateEvent> UActor_Manager::getPendingEvents()
{
	return pendingEvents;
}

FBDI_UpdateEvent UActor_Manager::getNextEvent()
{
	if (pendingEvents.empty())
		return FBDI_UpdateEvent();

	agentsForCurrentPendingEvent++;
	FBDI_UpdateEvent event = pendingEvents.front();
	
	// si se le ha dado a todos agentes se reinicia el contador y se quita el evento 
	if (agentsForCurrentPendingEvent > agents.Num()) {
		agentsForCurrentPendingEvent = 0;
		pendingEvents.pop();
	}
	return event;
}

ABDI_Intention* UActor_Manager::getIntention(Intention i)
{
	// instancia la nueva intencion
	FVector Location(0.0f, 0.0f, 0.0f);
	FRotator Rotation(0.0f, 0.0f, 0.0f);
	ABDI_Intention* intention = GetWorld()->SpawnActor<ABDI_Intention>(
		intentions[(int)i.type],
		{0,0,0},
		{0,0,0}
		);
	// settea los agentes involucrados
	intention->setAgents(i.who, i.target);

	//return result;
	return intention;
}

AActor* UActor_Manager::getIntentionActor(Intention i)
{
	FVector Location(0.0f, 0.0f, 0.0f);
	FRotator Rotation(0.0f, 0.0f, 0.0f);
	AActor* intention = GetWorld()->SpawnActor<AActor>(
		intentions[(int)i.type],
		{ 0,0,0 },
		{ 0,0,0 }
	);
	//UBDI_Intention* intention = GetWorld()->SpawnObject<UBDI_Intention>(intentions[(int)i.type]);

	//UObject* a = StaticDuplicateObject(intentions[(int)i.type], GetOuter());
	//TSubclassOf<UBDI_Intention>* sol = Cast<TSubclassOf<UBDI_Intention>>(a);

	//return result;
	return intention;
}

AActor* UActor_Manager::getActorByID(AgentID id)
{
	if (id == AgentID::No_one || id == AgentID::Unknown || id == AgentID::Me)
		return nullptr;
	return agents[(int)id - 3];
}



