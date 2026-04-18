// Fill out your copyright notice in the Description page of Project Settings.

#include "BDI_Agent.h"
#include <vector>
#include "BDIDatabase.h"
#include "Perception/AIPerceptionComponent.h"
#include "../Actor_Manager.h"
#include "Templates/Casts.h"
#include "Intentions/BDI_Intention.h"
#include "BDI_Definitions.h"

// Sets default values for this component's properties
UBDI_Agent::UBDI_Agent(): agentID(), manager(nullptr)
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

	if (UAIPerceptionComponent* PerceptionComp = GetOwner()->FindComponentByClass<UAIPerceptionComponent>())
	{
		PerceptionComp->OnTargetPerceptionUpdated.AddDynamic(this, &UBDI_Agent::OnTargetPerceptionUpdated);
	}
}


// Called every frame
void UBDI_Agent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	runAgentLoop();
}

AgentID UBDI_Agent::getAgentID()
{
	return agentID;
}

void UBDI_Agent::setBDI(BDIDatabase* d)
{
	// settea sus beliefs iniciales
	agent_beliefs = d->setBeliefs(agentID);
	for (int i = 0; i < agent_beliefs.size(); i++) {
		std::string a = agent_beliefs[i]->name;
		FString b(a.c_str());
		//GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Yellow, b);
	}

	// settea sus desires inicilaes
	agent_desires = d->setDesires(agentID);
	for (int i = 0; i < agent_desires.size(); i++) {
		std::string a = agent_desires[i]->name;
		FString b(a.c_str());
		//GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Yellow, b);
	}

	// settea sus intentions iniciales
	agent_intentions = d->setIntentions(agentID);
	FString omg(std::to_string(agent_intentions.size()).c_str());
	GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Yellow, omg);
	for (int i = 0; i < agent_intentions.size(); i++) {
		std::string a = agent_intentions[i]->name;
		FString b(a.c_str());
		GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Yellow, b);
		// mete la intencion definida en el obj de ue5 (para ejecutar los planes minimo)
		addIntention(agent_intentions[i].get());
	}

}



bool UBDI_Agent::runAgentLoop()
{
	// TODO
	// process/update Beliefs -> se actualizan sus creencias y deseos segun las intenciones ejecutadas?
	// updateBeliefs();

	// TODO
	// check intentions/desires -> se replantea las cosas
	// desires -> de momento los metemos a capon entiendo lolazo
	// [...]

	/// ESTO PETA (creo que es por el sharedptr)
	// intentions -> llama al database y este le da intenciones segun sus deseos. Si esta repetido no lo mete
	std::vector<std::unique_ptr<Intention>> intents = manager->checkIntentions(agent_beliefs, agent_desires);
	//checkIntentions(intents);

	/// ESTO PETA (creo que es por el sharedptr)
	//FString belief = FString(agent_beliefs[0].get()->getName().c_str());
	//GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, FString::Printf(TEXT("%d beliefs for %s, first is %s"), agent_beliefs.size(), *agentName, *belief));

	// process intentions if there are any
	if (Intentions.Num() > 0 && !Intentions.IsEmpty()) {


		//GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, FString::Printf(TEXT("%d Intentions waiting for %s"), Intentions.Num(), *agentName));
		//GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, FString::Printf(TEXT("%s first intention"), Intentions.begin()->GetDefaultObject()->intentionID));

		ABDI_Intention* i = Intentions[0];

		GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, FString::Printf(TEXT("Intention be like %s"), *i->intentionID));
		bool success = false;
		success = i->runPlan(manager->getActorByID(i->getWho()), manager->getActorByID(i->getTarget()), manager);

		if (success) {
			Intentions.RemoveAt(0);
		}
	}

	return false;
}

void UBDI_Agent::setBDIManager(UActor_Manager* m)
{
	manager = m;
}

bool UBDI_Agent::addIntention(Intention* i)
{
	if (i != nullptr) {
		// spawnea el actor con la intencion
		ABDI_Intention* sol = manager->getIntention(i);
		Intentions.Push(sol);
		GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, FString::Printf(TEXT("%d Intentions waiting for %s to add them"), Intentions.Num(), *agentName));

		return true;
	}
	// si no lo encuentra no lo añade
	return false;

}

void UBDI_Agent::OnTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus)
{
	if (!Actor) return;

	GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, FString::Printf(TEXT("Agent %s is percieving the world"), *agentName));

	if (const UBDI_Agent* otherAgent = Actor->FindComponentByClass<UBDI_Agent>())
	{
		AgentID SensedID = otherAgent->agentID;

		// Generamos la creencia en ejecucion
		std::string BeliefName = "i_see_" + std::to_string(static_cast<int>(SensedID));

		// Se ve al otro agente
		if (Stimulus.WasSuccessfullySensed())
		{
			addBelief<BSees>(BeliefName, AgentID::Me, SensedID);
		}
		// Se pierde de vista
		else
		{
			removeBelief(BeliefName);
		}
	}
}

void UBDI_Agent::removeBelief(std::string beliefName)
{
	if (hasBelief(beliefName))
	{
		std::erase_if(agent_beliefs,
					 [&beliefName](const std::unique_ptr<Belief>& b) {
						 return b->name == beliefName;
					 });
	}
}

bool UBDI_Agent::hasBelief(const std::string& beliefName) const
{
	for (const auto& b : agent_beliefs) {
		if (b->name == beliefName) {
			return true;
		}
	}
	return false;
}

void UBDI_Agent::checkIntentions(std::vector<std::unique_ptr<Intention>> new_intentions)
{
	for (int i = 0; i < new_intentions.size(); i++) {
		int j = 0;

		// mientras sea distinto y haya
		while (j<agent_intentions.size() 
			&& !agent_intentions[j].get()->equal(agent_intentions[j].get())) {
			j++;
		}

		// si j ha llegado al final es porque no esta repe, se añade
		if (j >= agent_intentions.size()) {

			// mete las acciones si es que existe un plan definido
			if(addIntention(new_intentions[i].get()))
				agent_intentions.push_back(new_intentions[i]->clone());

		}
	}
}

void UBDI_Agent::processEvents()
{
	// recoge el siguiente evento del manager
	FBDI_UpdateEvent event = manager->getNextEvent();

	// si no es valido sale
	if (event.beliefTypesToUpdate.IsEmpty()) 
		return;
	
	// si esta viendo al target o al who entonces sigue 
	if (!(isSeeingAgent(event.who) || isSeeingAgent(event.target)))
		return;
	
	// como les estamos viendo buscamos si tenemos el belief
	for (int i = 0; i < event.beliefTypesToUpdate.Num(); i++) {
		BeliefType t = event.beliefTypesToUpdate[0];

		// recoge todos los beliefs del tipo t del evento
		std::vector<Belief*> b = getBeliefsByType(t);

		for (int j = 0; j < b.size(); j++) {

			// si coinciden los agentes involucrados se crea un nuevo belief igual
			


			// se le mete el belief
			agent_beliefs.push_back(nullptr);
		}
	}
	
}

bool UBDI_Agent::isSeeingAgent(AgentID id)
{
	// si es el propio agente devuelve true
	if (id == agentID)
		return true;

	// id de ver 
	std::string BeliefName = "i_see_" + std::to_string(static_cast<int>(id));

	return hasBelief(BeliefName);
}

std::vector<Belief*> UBDI_Agent::getBeliefsByType(BeliefType t)
{
	std::vector<Belief*> sol = std::vector<Belief*>();

	// recorre todos los beliefs del agente para encontrar los del mismo tipo
	for (int i = 0; i < agent_beliefs.size(); i++) {
		Belief* b = agent_beliefs[i].get();
		if (b->type == t)
			sol.push_back(b);
	}

	return sol;
}


