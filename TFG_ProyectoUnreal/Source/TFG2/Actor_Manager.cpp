// Fill out your copyright notice in the Description page of Project Settings.


#include "Actor_Manager.h"
#include "BDI/BDI_Agent.h"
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

	GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Yellow, FString::FromInt(agents.Num()));

	setAgents();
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

std::vector<std::unique_ptr<Intention>> UActor_Manager::checkIntentions(const std::vector<std::unique_ptr<Belief>>& b, const std::vector<std::unique_ptr<Desire>>& d)
{
	std::vector<std::unique_ptr<Intention>>sol = std::vector<std::unique_ptr<Intention>>();

	// recorre sus deseos y busca las intenciones que cuadren segun las reglas
	for (int i = 0; i < d.size(); i++) {
		// llama al database con los beliefs y el deseo especifico y devuelve una intencion o posible intencion
		std::unique_ptr<Intention> intent = database->getIntention(b, d[i]->clone());
		sol.push_back(intent);
	}

	return sol;
}

ABDI_Intention* UActor_Manager::getIntention(Intention* i)
{
	//UObject* obj = DuplicateObject(intentions[(int)i.type], GetOuter());
	
	FVector Location(0.0f, 0.0f, 0.0f);
	FRotator Rotation(0.0f, 0.0f, 0.0f);
	ABDI_Intention* intention = GetWorld()->SpawnActor<ABDI_Intention>(
		intentions[(int)i->type],
		{0,0,0},
		{0,0,0}
		);
	//UBDI_Intention* intention = GetWorld()->SpawnObject<UBDI_Intention>(intentions[(int)i.type]);

	//UObject* a = StaticDuplicateObject(intentions[(int)i.type], GetOuter());
	//TSubclassOf<UBDI_Intention>* sol = Cast<TSubclassOf<UBDI_Intention>>(a);

	//return result;
	return intention;
}

AActor* UActor_Manager::getIntentionActor(Intention* i)
{
	FVector Location(0.0f, 0.0f, 0.0f);
	FRotator Rotation(0.0f, 0.0f, 0.0f);
	AActor* intention = GetWorld()->SpawnActor<AActor>(
		intentions[(int)i->type],
		{ 0,0,0 },
		{ 0,0,0 }
	);
	//UBDI_Intention* intention = GetWorld()->SpawnObject<UBDI_Intention>(intentions[(int)i.type]);

	//UObject* a = StaticDuplicateObject(intentions[(int)i.type], GetOuter());
	//TSubclassOf<UBDI_Intention>* sol = Cast<TSubclassOf<UBDI_Intention>>(a);

	//return result;
	return intention;
}



