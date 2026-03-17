// Fill out your copyright notice in the Description page of Project Settings.


#include "BDI_Agent.h"
#include "BDIDatabase.h"
#include "Perception/AIPerceptionComponent.h"
#include "../Actor_Manager.h"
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

	if (UAIPerceptionComponent* PerceptionComp = GetOwner()->FindComponentByClass<UAIPerceptionComponent>())
	{
		PerceptionComp->OnTargetPerceptionUpdated.AddDynamic(this, &UBDI_Agent::OnTargetPerceptionUpdated);
	}
}


// Called every frame
void UBDI_Agent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	//GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Yellow, agentName);
	// ...


	//GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Yellow, FString::FromInt(agent_beliefs.size()));

	//for (int i = 0; i < agent_intentions.size(); i++) {
	//	std::string a = agent_intentions[i]->name;
	//	FString b(a.c_str());
	//	GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Yellow, b);
	//}

	runAgentLoop();
}

void UBDI_Agent::setBDI(BDIDatabase* d)
{

	// settea sus beliefs iniciales
	agent_beliefs = d->setBeliefs(angentID);
	for (int i = 0; i < agent_beliefs.size(); i++) {
		std::string a = agent_beliefs[i]->name;
		FString b(a.c_str());
		GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Yellow, b);
	}

	// settea sus desires inicilaes
	agent_desires = d->setDesires(angentID);
	for (int i = 0; i < agent_desires.size(); i++) {
		std::string a = agent_desires[i]->name;
		FString b(a.c_str());
		GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Yellow, b);
	}

	// settea sus intentions iniciales
	//agent_intentions = d->setIntentions(angentID);
	agent_intentions = std::vector<std::shared_ptr<Intention>>(); 
	for (int i = 0; i < agent_intentions.size(); i++) {
		std::string a = agent_intentions[i]->name;
		FString b(a.c_str());
		GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Yellow, b);
	}

}

void UBDI_Agent::huh()
{

}

bool UBDI_Agent::runAgentLoop()
{
	// process/update Beliefs -> se actualizan sus creencias y deseos segun las intenciones ejecutadas?
	//updateBeliefs();

	// check intentions/desires -> se replantea las cosas
	// desires -> de momento los metemos a capon entiendo lolazo
	// [...]

	// intentions -> llama al database y este le da intenciones segun sus deseos. Si esta repetido no lo mete
	std::vector<std::shared_ptr<Intention>> intents = manager->checkIntentions(agent_beliefs, agent_desires);
	checkIntentions(intents);

	// process intentions if there are any
	if (!Intentions.IsEmpty()) {

		UBDI_Intention* i = Intentions.begin()->GetDefaultObject();
		bool success = i->runPlan();

		if (success) {
			Intentions.RemoveAt(0);
		}
	}

	// debug
	//GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, FString::Printf(TEXT("Agent %s is percieving the world"), *agentName));

	return false;
}

void UBDI_Agent::setBDIManager(UActor_Manager* m)
{
	manager = m;
}

void UBDI_Agent::OnTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus)
{
	if (!Actor) return;

	GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Red, FString::Printf(TEXT("Agent %s is percieving the world"), *agentName));

	if (const UBDI_Agent* otherAgent = Actor->FindComponentByClass<UBDI_Agent>())
	{
		AgentID SensedID = otherAgent->angentID;

		// Generamos la creencia en ejecucion
		std::string BeliefName = "Sees_Agent_" + std::to_string(static_cast<int>(SensedID));

		// Se ve al otro agente
		if (Stimulus.WasSuccessfullySensed())
		{
			if (!hasBelief(BeliefName)) {
				addBelief(std::make_shared<BSees>(BeliefName, angentID, SensedID));
			}
		}
		// Se pierde de vista
		else
		{
			if (hasBelief(BeliefName)) {
				removeBelief(BeliefName);
			}
		}
	}
}

void UBDI_Agent::addBelief(const std::shared_ptr<Belief>& newBelief)
{
	if (!hasBelief(newBelief->name)) {
		agent_beliefs.push_back(newBelief);
		// GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Cyan, FString::Printf(TEXT("Nueva creencia adquirida: %s"), *FString(NewBelief->name.c_str())));
	}
}

void UBDI_Agent::removeBelief(std::string beliefName)
{
	std::erase_if(agent_beliefs,
	              [&beliefName](const std::shared_ptr<Belief>& b) {
		              return b->name == beliefName;
	              });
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

void UBDI_Agent::checkIntentions(std::vector<std::shared_ptr<Intention>> new_intentions)
{
	for (int i = 0; i < new_intentions.size(); i++) {
		int j = 0;

		// mientras sea distinto y haya
		while (j<agent_intentions.size() 
			&& !agent_intentions[j].get()->equal(*agent_intentions[j].get())) {
			j++;
		}

		// si j ha llegado al final es porque no esta repe, se añade
		if (j >= agent_intentions.size())
			agent_intentions.push_back(new_intentions[i]);
	}
	//GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Yellow, FString::FromInt(agent_intentions.size()));


}

