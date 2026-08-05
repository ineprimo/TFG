// Fill out your copyright notice in the Description page of Project Settings.

#include "BDI_Agent.h"
#include <vector>

#include "BDIDatabase.h"
#include "Intentions/BDI_Intention.h"
#include "BDI_Definitions.h"
#include "../Actor_Manager.h"

#include "Perception/AIPerceptionComponent.h"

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
		//GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Yellow, FString::Printf(TEXT("%s is percepting"), *agentName));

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

bool UBDI_Agent::getTicketFromBuffer(FTicket& ticket)
{
	if (bufferedTickets.IsEmpty())
	{
		return false;
	}

	bool bFound = false;
	FTicket BestTicket;

	// Se busca el ticket con mayor prioridad (el que tenga el tipo de request mas alto)
	for (const auto& Pair : bufferedTickets)
	{
		// Si el que estamos mirando es MAYOR (tiene mas prioridad) que nuestro BestTicket actual
		if (!bFound || BestTicket < Pair.Value)
		{
			BestTicket = Pair.Value;
			bFound = true;
		}
	}

	if (bFound)
	{
		// Lo copiamos al parámetro de salida
		ticket = BestTicket;
		// Lo eliminamos del mapa usando su tipo como llave
		bufferedTickets.Remove(BestTicket.type);
		return true;
	}

	return false;
}

FText UBDI_Agent::getAgentDialogue()
{
	return agentDialogue;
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
		addUnrealIntention(agent_intentions[i]);
	}

}



bool UBDI_Agent::runAgentLoop()
{
	if (manager == nullptr)
	{
		return false;
	}

	processEvents();

	//// DEBUG DE BELIEFS
	//FString belief = FString(" ");
	//// DEBUG DE BELIEFS
	//for (int i = 0; i < agent_beliefs.size(); i++) {

	//	 belief= belief + FString(agent_beliefs[i].name.c_str()) + ", ";
	//}
	//GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, FString::Printf(TEXT("%s believes that %s"), *agentName, *belief));

	//// DEBUG DESIRES
	//FString desire = FString(" ");
	//// DEBUG DE BELIEFS
	//for (int i = 0; i < agent_desires.size(); i++) {

	//	desire = desire + FString(agent_desires[i].name.c_str()) + ", ";
	//}
	//GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, FString::Printf(TEXT("%s wants %s"), *agentName, *desire));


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

bool UBDI_Agent::addUnrealIntention(Intention i)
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

	//GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, FString::Printf(TEXT("Agent %s is percieving the world"), *agentName));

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

	Desire desire = manager->getDatabase()->getDesire(build_desire_name(ty, w, t));
	if (desire.type == DesireType::None)
	{
		desire = manager->getDatabase()->createDesire(ty, w, t);
	}


	if (!hasDesire(desire.name)) 
	{
		GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, FString::Printf(TEXT("Asking for an intention")));

		agent_desires.push_back(desire);

		cleanDesires();

		sendTicket(RequestType::Intention);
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

void UBDI_Agent::cleanDesires()
{
	int s = agent_desires.size();
	if (s <= 2)
		return;

	std::vector<Desire> aux = std::vector<Desire>();
	
	aux.push_back(agent_desires[s - 1]);
	aux.push_back(agent_desires[s - 2]);

	agent_desires.clear();

	agent_desires.push_back(aux[0]);
	agent_desires.push_back(aux[1]);

}

void UBDI_Agent::addIntention(IntentionType ty, AgentID w, AgentID t)
{
	Intention intention = manager->getDatabase()->getIntention(build_intention_name(ty, w, t));
	if (intention.type == IntentionType::None)
	{
		intention = manager->getDatabase()->createIntention(ty, w, t);
	}

	if (!hasIntention(intention.name))
	{
		if (addUnrealIntention(intention))
			agent_intentions.push_back(intention);
	}
}

void UBDI_Agent::processEvents()
{
	// recoge el siguiente evento del manager
	FBDI_UpdateEvent event = manager->getNextEvent();

	if (event.beliefTypesToUpdate.IsEmpty() && event.desireTypesToUpdate.IsEmpty())
		return;

	// si esta viendo al target o al who entonces sigue 
	if (!(isSeeingAgent(event.who) || isSeeingAgent(event.target)))
		return;
	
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

bool UBDI_Agent::hasIntention(const std::string& IntentionName) const
{
	for (const auto& i : agent_intentions) {
		if (i.name == IntentionName) {
			return true;
		}
	}
	return false;
}

FString UBDI_Agent::beliefsToText() const
{
	// Si no hay beliefs, para evitar alucinaciones
	if (agent_beliefs.empty())
	{
		return TEXT("No active beliefs.\n");
	}

	FString ContextText = "";
	for (const auto& belief : agent_beliefs)
	{
		FString BeliefName = FString(UTF8_TO_TCHAR(belief.name.c_str()));

		// Distinguir entre creencia normal o negada
		if (belief.negate)
		{
			ContextText += TEXT("- NOT ") + BeliefName + TEXT("\n");
		}
		else
		{
			ContextText += TEXT("- ") + BeliefName + TEXT("\n");
		}
	}
	return ContextText;
}

FString UBDI_Agent::desiresToText() const
{
	// Si no hay deseos, para evitar alucinaciones
	if (agent_desires.empty())
	{
		return TEXT("No active desires.\n");
	}

	FString ContextText = "";
	for (const auto& desire : agent_desires)
	{
		ContextText += TEXT("- ") + FString(UTF8_TO_TCHAR(desire.name.c_str())) + TEXT("\n");
	}
	return ContextText;
}

FString UBDI_Agent::intentionsToText() const
{
	// Si no hay intenciones, para evitar alucinaciones
	if (agent_intentions.empty())
	{
		return TEXT("No active intentions.\n");
	}

	FString ContextText = "";
	for (const auto& intention : agent_intentions)
	{
		ContextText += TEXT("- ") + FString(UTF8_TO_TCHAR(intention.name.c_str())) + TEXT("\n");
	}
	return ContextText;
}

