// Fill out your copyright notice in the Description page of Project Settings.

#include "BDI_Agent.h"
#include <vector>

#include "BDIDatabase.h"
#include "Intentions/BDI_Intention.h"
#include "BDI_Definitions.h"
#include "../Actor_Manager.h"

#include "Perception/AIPerceptionComponent.h"

#include "Templates/Casts.h"
#include "UObject/Class.h"

#include "Serialization/JsonSerializer.h"
#include "Dom/JsonObject.h"
#include "Dom/JsonValue.h"
#include "Serialization/JsonWriter.h"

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

void UBDI_Agent::sendTicket(RequestType t)
{
	const FTicket ticket = FTicket(this, t);
	manager->addAgentToPendingRequests(ticket);
}

void UBDI_Agent::sendDialogueTicket(const FString& text)
{
	FTicket dialogueTicket(this, RequestType::Dialogue, text);
	manager->addAgentToPendingRequests(dialogueTicket);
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
		std::string a = agent_beliefs[i].name;
		FString b(a.c_str());
		//GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Yellow, b);
	}

	// settea sus desires inicilaes
	agent_desires = d->setDesires(agentID);
	for (int i = 0; i < agent_desires.size(); i++) {
		std::string a = agent_desires[i].name;
		FString b(a.c_str());
		//GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Yellow, b);
	}

	// settea sus intentions iniciales
	agent_intentions = d->setIntentions(agentID);
	//FString omg(std::to_string(agent_intentions.size()).c_str());
	//GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Yellow, FString::Printf(TEXT("setting initial intentions for %s")), *agentName);
	//GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Yellow, omg);
	for (int i = 0; i < agent_intentions.size(); i++) {
		//std::string a = agent_intentions[i].name;
		//FString b(a.c_str());
		//GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Yellow, b);
		// mete la intencion definida en el obj de ue5 (para ejecutar los planes minimo)
		addIntention(agent_intentions[i]);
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

	processEvents();

	/// ESTO PETA (creo que es por el sharedptr)
	// intentions -> llama al database y este le da intenciones segun sus deseos. Si esta repetido no lo mete
	std::vector<Intention> intents = manager->checkIntentions(agent_beliefs, agent_desires);
	checkIntentions(intents);

	// DEBUG DE BELIEFS
	FString belief = FString(" ");
	// DEBUG DE BELIEFS
	for (int i = 0; i < agent_beliefs.size(); i++) {

		 belief= belief + FString(agent_beliefs[i].name.c_str()) + ", ";
	}
	GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, FString::Printf(TEXT("%s believes that %s"), *agentName, *belief));

	// DEBUG DESIRES
	FString desire = FString(" ");
	// DEBUG DE BELIEFS
	for (int i = 0; i < agent_desires.size(); i++) {

		desire = desire + FString(agent_desires[i].name.c_str()) + ", ";
	}
	GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, FString::Printf(TEXT("%s wants %s"), *agentName, *desire));


	// process intentions if there are any
	if (!Intentions.IsEmpty()) {

		//GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Emerald, FString::Printf(TEXT("huh")));

		//GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, FString::Printf(TEXT("%d Intentions waiting for %s"), Intentions.Num(), *agentName));
		//GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, FString::Printf(TEXT("%s first intention"), Intentions.begin()->GetDefaultObject()->intentionID));

		ABDI_Intention* i = Intentions[0];

		//GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, FString::Printf(TEXT("Intention be like %s"), *i->intentionID));
		bool success = false;

		if(i != nullptr)
			success = i->runPlan(manager->getActorByID(i->getWho()), manager->getActorByID(i->getTarget()), manager);

		if (success) {

			// lanza el evento
			manager->addEvent(Intentions[0]);

			Intentions[0]->deletePlan();
			Intentions.RemoveAt(0);
		}
	}

	return false;
}

void UBDI_Agent::setBDIManager(UActor_Manager* m)
{
	manager = m;
}

bool UBDI_Agent::addIntention(Intention i)
{
	if (i.type != IntentionType::None) {
		// spawnea el actor con la intencion
		ABDI_Intention* sol = manager->getIntention(i);
		sol->reset();
		Intentions.Push(sol);
		return true;
	}

	// si no lo encuentra no lo a�ade
	return false;

}

void UBDI_Agent::OnTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus)
{
	if (!Actor) return;

	GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, FString::Printf(TEXT("Agent %s is percieving the world"), *agentName));

	if (const UBDI_Agent* otherAgent = Actor->FindComponentByClass<UBDI_Agent>())
	{
		AgentID SensedID = otherAgent->agentID;

		// Se ve al otro agente
		if (Stimulus.WasSuccessfullySensed())
		{
			addBelief(BeliefType::See, agentID, SensedID);
		}
		// Se pierde de vista
		else
		{
			//removeBelief(BeliefName);
		}
	}
}

void UBDI_Agent::removeBelief(std::string beliefName)
{
	if (hasBelief(beliefName))
	{
		std::erase_if(agent_beliefs,
					 [&beliefName](const Belief& b) {
						 return b.name == beliefName;
					 });

		sendTicket(RequestType::Desire);
	}
}

bool UBDI_Agent::hasBelief(const std::string& beliefName) const
{
	for (const auto& b : agent_beliefs) {
		if (b.name == beliefName) {
			return true;
		}
	}
	return false;
}

void UBDI_Agent::addDesire(DesireType ty, AgentID w, AgentID t)
{

	Desire desire = manager->getDatabase()->getDesire(build_desire_name(	ty, w, t));
	if (desire.type == DesireType::None)
	{
		desire = manager->getDatabase()->createDesire(ty, w, t);
	}

	if (!hasDesire(desire.name)) 
	{
		agent_desires.push_back(desire);
		//sendTicket(RequestType::Intention);
	}
}

void UBDI_Agent::removeDesire(const std::string& DesireName)
{
	if (hasDesire(DesireName))
	{
		std::erase_if(agent_desires,
			[&DesireName](const Desire& d) {
				return d.name == DesireName;
			});

		sendTicket(RequestType::Intention);
	}
}

bool UBDI_Agent::hasDesire(const std::string& DesireName) const
{
	for (const auto& d : agent_desires) {
		if (d.name == DesireName) {
			return true;
		}
	}
	return false;
}

void UBDI_Agent::checkIntentions(std::vector<Intention> new_intentions)
{
	for (int i = 0; i < new_intentions.size(); i++) {
		int j = 0;

		// mientras sea distinto y haya
		while (j<agent_intentions.size() 
			&& agent_intentions[j] != agent_intentions[j]) {
			j++;
		}

		// si j ha llegado al final es porque no esta repe, se a�ade
		if (j >= agent_intentions.size()) {

			// mete las acciones si es que existe un plan definido
			if(addIntention(new_intentions[i]))
				agent_intentions.push_back(new_intentions[i]);

		}
	}
}

void UBDI_Agent::processEvents()
{
	// recoge el siguiente evento del manager
	FBDI_UpdateEvent event = manager->getNextEvent();

	if (event.beliefTypesToUpdate.IsEmpty() && event.desireTypesToUpdate.IsEmpty())
		return;

	// si esta viendo al target o al who entonces sigue 
	/*if (!(isSeeingAgent(event.who) || isSeeingAgent(event.target)))
		return;*/
	
	for (int i = 0; i < event.beliefTypesToUpdate.Num(); i++) {

		// como les estamos viendo buscamos si tenemos el belief
		BeliefType t = event.beliefTypesToUpdate[i];

		std::string tar = "";
		// si no es valido
		if (event.who == AgentID::No_one) {
			continue;
		}
		// separacion de obj y target
		else if (event.target == AgentID::No_one) {
			//GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Purple, FString::Printf(TEXT("procesando eventos ou yea")));

			tar = std::string(TCHAR_TO_UTF8(*event.object));
			addBelief(t, event.who, tar);
		}
		else {
			addBelief(t, event.who, event.target);
		}
	}

	for (int i = 0; i < event.desireTypesToUpdate.Num(); i++) {

		// como les estamos viendo buscamos si tenemos el belief
		DesireType t = event.desireTypesToUpdate[i];

		std::string tar = "";
		// si no es valido
		if (event.who == AgentID::No_one) {
			continue;
		}
		// separacion de obj y target
		else if (event.target == AgentID::No_one) {
			//GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Purple, FString::Printf(TEXT("procesando eventos ou yea")));

			tar = std::string(TCHAR_TO_UTF8(*event.object));
			//addDesire(t, event.who, tar);
		}
		else {
			addDesire(t, event.who, event.target);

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

std::vector<Belief> UBDI_Agent::getBeliefsByType(BeliefType t)
{
	std::vector<Belief> sol = std::vector<Belief>();

	// recorre todos los beliefs del agente para encontrar los del mismo tipo
	for (int i = 0; i < agent_beliefs.size(); i++) {
		Belief b = agent_beliefs[i];
		if (b.type == t)
			sol.push_back(b);
	}

	return sol;
}

FString UBDI_Agent::beliefsToText() const
{
	FString ContextText = "";
	for (const auto& belief : agent_beliefs)
	{
		ContextText += FString(belief.name.c_str()) + ". ";
	}
	return ContextText;
}

FString UBDI_Agent::desiresToText() const
{
	FString ContextText = "";
	for (const auto& desire : agent_desires)
	{
		ContextText += FString(desire.name.c_str()) + ". ";
	}
	return ContextText;
}

FString UBDI_Agent::intentionsToText() const
{
	FString ContextText = "";
	for (const auto& intention : agent_intentions)
	{
		ContextText += FString(intention.name.c_str()) + ". ";
	}
	return ContextText;
}

