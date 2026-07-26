// Fill out your copyright notice in the Description page of Project Settings.


#include "BDI/BDIDatabase.h"

BDIDatabase::BDIDatabase()
{


}

BDIDatabase::~BDIDatabase()
{
}

void BDIDatabase::defineRules() {
	// definiendo beliefs
	// caso de prueba que busco:
	// RuPaul odia a JYP, JYP ama a RuPaul
	// RuPaul tiene una pistola
	// JYP intenta besar a RuPaul
	// RuPaul le mata


	//rule r_none = rule{
	//	// beliefs
	//	{},
	//	// desires
	//	{},
	//	// intentions
	//	{}
	//};
	//world.push_back(std::move(r_none));

	// kiss especifico no general
	rule r_kiss = rule{
		// beliefs
		{b_d.b_jyp_loves_ruPaul},
		// desires
		{d_d.d_jyp_kiss_ruPaul},
		// intentions
		i_d.i_jyp_kiss_ruPaul
	};
	world.push_back(r_kiss);

	rule r_kill = rule{
		// belief
		{b_d.b_jyp_has_kissed_ruPaul, b_d.b_ruPaul_has_gun, b_d.b_ruPaul_hates_jyp},
		// desire
		{d_d.d_ruPaul_kill_jyp},
		// intention
		i_d.i_ruPaul_kill_jyp
	};
	world.push_back(r_kill);

#pragma region deprecated?


	// --------------------------------- BELIEFS --------------------------------
	// ---------------- BELIEF HAS
	//belief::BHas b_ruPaul_has_gun = {"RuPaul has a gun", agent::Agent::RuPaul, "Gun"};
	//belief::BHas b_jyp_has_kissed_ruPaul = {"JYP kissed RuPaul", agent::Agent::RuPaul, "Gun"};
	//
	//// ---------------- BELIEF LOVES
	//belief::BLoves b_jyp_loves_ruPaul = {"JYP loves RuPaul", agent::Agent::JYP, agent::Agent::RuPaul};

	//// ---------------- BELIEF HATES
	//belief::BHates b_ruPaul_hates_jyp = {"RuPaul hates JYP", agent::Agent::RuPaul, agent::Agent::JYP};

	//// ---------------- BELIEF IS DEAD
	//belief::BHates b_jyp_isDead = {"RuPaul killed JYP", agent::Agent::JYP, agent::Agent::RuPaul};


	//// --------------------------------- DESIRES ---------------------------------
	//desire::DKiss d_jyp_kiss_ruPaul = {"JYP wants to kiss RuPaul", agent::Agent::JYP, agent::Agent::RuPaul };

	//desire::DKill d_ruPaul_kill_jyp = {"RuPaul wants to kill JYP", agent::Agent::RuPaul, agent::Agent::JYP };

	//// --------------------------------- INTENTIONS --------------------------------
	//intention::IKiss i_jyp_kiss_ruPaul = { "JYP kisses RuPaul", agent::Agent::JYP, agent::Agent::RuPaul };

	//intention::IKill i_ruPaul_kill_jyp = { "RuPaul kills JYP", agent::Agent::RuPaul, agent::Agent::JYP };

	// --------------------------------- BELIEFS ---------------------------------
	// BELIEF HAS
	//std::shared_ptr<BHas> b_ruPaul_has_gun =
	//	std::make_shared<BHas>("RuPaul has a gun", AgentID::RuPaul, "Gun");

	//std::shared_ptr<BHas> b_jyp_has_kissed_ruPaul =
	//	std::make_shared<BHas>("JYP kissed RuPaul", AgentID::RuPaul, "Gun");

	// BELIEF LOVES
	//std::shared_ptr<BLoves> b_jyp_loves_ruPaul =
	//	std::make_shared<BLoves>("JYP loves RuPaul", AgentID::JYP, AgentID::RuPaul);

	// BELIEF HATES
	//std::shared_ptr<BHates> b_ruPaul_hates_jyp =
	//	std::make_shared<BHates>("RuPaul hates JYP", AgentID::RuPaul, AgentID::JYP);

	// BELIEF IS DEAD
	//std::shared_ptr<BHates> b_jyp_isDead =
	//	std::make_shared<BHates>("RuPaul killed JYP", AgentID::JYP, AgentID::RuPaul);

	// --------------------------------- DESIRES ---------------------------------
	//std::shared_ptr<DKiss> d_jyp_kiss_ruPaul =
	//	std::make_shared<DKiss>("JYP wants to kiss RuPaul", AgentID::JYP, AgentID::RuPaul);

	//std::shared_ptr<DKill> d_ruPaul_kill_jyp =
	//	std::make_shared<DKill>("RuPaul wants to kill JYP", AgentID::RuPaul, AgentID::JYP);

	// --------------------------------- INTENTIONS --------------------------------
	//std::shared_ptr<IKiss> i_jyp_kiss_ruPaul =
	//	std::make_shared<IKiss>("JYP kisses RuPaul", AgentID::JYP, AgentID::RuPaul);

	//std::shared_ptr<IKill> i_ruPaul_kill_jyp =
	//	std::make_shared<IKill>("RuPaul kills JYP", AgentID::RuPaul, AgentID::JYP);

	// ---------------------------------- RULES -----------------------------------
	// definiendo reglas
	//rule r1 = rule{
	//	{b_jyp_loves_ruPaul},			// si jyp ama a rupaul
	//	{d_jyp_kiss_ruPaul},			// si jyp quiere besar a rupaul
	//	i_jyp_kiss_ruPaul				// 
	//};

	//rule r2 = rule{
	//	{b_ruPaul_has_gun, b_jyp_has_kissed_ruPaul, b_ruPaul_hates_jyp},	// ruPaul tiene una pistola, fue besado por jyp y le odia
	//	{d_ruPaul_kill_jyp},												// rupaul quiere matar a jyp
	//	i_ruPaul_kill_jyp
	//};

	

	//world.push_back(r1);
	//world.push_back(r2);

#pragma endregion
}

void BDIDatabase::createPlans()
{
	//TODO: crear planes a partir de las reglas del mundo
}

Belief BDIDatabase::getBelief(const std::string& key)
{
	auto it = beliefs.find(key);
	if (it != beliefs.end())
	{
		// El belief ya existe
		return it->second;
	}

	return Belief();
}

Desire BDIDatabase::createDesire(const DesireType ty, const AgentID w, const AgentID t)
{
	Desire newDesire = Desire(ty, w, t);
	desires[newDesire.name] = newDesire;
	return desires[newDesire.name];
}

Desire BDIDatabase::getDesire(const std::string& key)
{
	auto it = desires.find(key);
	if (it != desires.end())
	{
		// El desire ya existe
		return it->second;
	}

	return Desire();
}

void BDIDatabase::setDatabase()
{
	// define el mundo
	defineRules();
}

std::vector<Belief> BDIDatabase::setRuPaulBeliefs() const
{
	std::vector<Belief> a;

	//a.push_back(b_d.b_jyp_has_kissed_ruPaul);
	a.push_back(b_d.b_ruPaul_hates_jyp);

	return a;
}

std::vector<Belief> BDIDatabase::setJYPBeliefs() const
{
	std::vector<Belief> a;

	a.push_back(b_d.b_jyp_loves_ruPaul);

	return a;
}

std::vector<Belief> BDIDatabase::setJiafeiBeliefs() const
{
	std::vector<Belief> a;

	a.push_back(b_d.b_jiafei_has_gun);

	return std::vector<Belief>();
}

std::vector<Belief> BDIDatabase::setBelenEstebanBeliefs() const
{
	std::vector<Belief> a;
	a.push_back(b_d.b_jiafei_has_gun);


	return a;
}

std::vector<Belief> BDIDatabase::setBeliefs(AgentID a) const
{
	switch (a)
	{
	case AgentID::No_one:
		return std::vector<Belief>();
		break;
	case AgentID::Unknown:
		return std::vector<Belief>();
		break;
	case AgentID::RuPaul:
		return setRuPaulBeliefs();
		break;
	case AgentID::JYP:
		return setJYPBeliefs();
		break;
	case AgentID::Jiafei:
		return setJiafeiBeliefs();
		break;
	case AgentID::BelenEsteban:
		return setBelenEstebanBeliefs();
		break;
	default:
		return std::vector<Belief>();
		break;
	}
	
}

std::vector<Desire> BDIDatabase::setRuPaulDesires() const
{
	std::vector<Desire> a;

	a.push_back(d_d.d_ruPaul_kill_jyp);

	return a;
}

std::vector<Desire> BDIDatabase::setJYPDesires() const
{
	std::vector<Desire> a;

	a.push_back(d_d.d_jyp_kiss_ruPaul);

	return a;
}

std::vector<Desire> BDIDatabase::setJiafeiDesires() const
{
	std::vector<Desire> a = std::vector<Desire>();


	return a;
}

std::vector<Desire> BDIDatabase::setBelenEstebanDesires() const
{
	std::vector<Desire> a = std::vector<Desire>();

	return a;
}

std::vector<Desire> BDIDatabase::setDesires(AgentID a) const
{
	switch (a)
	{
	case AgentID::No_one:
		return std::vector<Desire>();
		break;
	case AgentID::Unknown:
		return std::vector<Desire>();
		break;
	case AgentID::RuPaul:
		return setRuPaulDesires();
		break;
	case AgentID::JYP:
		return setJYPDesires();
		break;
	case AgentID::Jiafei:
		return setJiafeiDesires();
		break;
	case AgentID::BelenEsteban:
		return setBelenEstebanDesires();
		break;
	default:
		return std::vector<Desire>();
		break;
	}

}

std::vector<Intention> BDIDatabase::setRuPaulIntentions()
{
	std::vector<Intention> a = std::vector<Intention>();

	a.push_back(i_d.i_ruPaul_kill_jyp);

	return a;
}

std::vector<Intention> BDIDatabase::setJYPIntentions()
{
	std::vector<Intention> a = std::vector<Intention>();

	//a.push_back(i_d.i_jyp_kiss_ruPaul);
	a.push_back(i_d.i_jyp_dances);

	return a;
}

std::vector<Intention> BDIDatabase::setJiafeiIntentions()
{
	std::vector<Intention> a = std::vector<Intention>();

	return a;
}

std::vector<Intention> BDIDatabase::setBelenEstebanIntentions()
{
	std::vector<Intention> a = std::vector<Intention>();

	return a;
}

std::vector<Intention> BDIDatabase::setIntentions(AgentID a)
{
	switch (a)
	{
	case AgentID::No_one:
		return std::vector<Intention>();
		break;
	case AgentID::Unknown:
		return std::vector<Intention>();
		break;
	case AgentID::RuPaul:
		return setRuPaulIntentions();
		break;
	case AgentID::JYP:
		return setJYPIntentions();
		break;
	case AgentID::Jiafei:
		return setJiafeiIntentions();
		break;
	case AgentID::BelenEsteban:
		return setBelenEstebanIntentions();
		break;
	default:
		return std::vector<Intention>();
		break;
	}

}

rule BDIDatabase::getRule(const std::vector<Belief>& b, const std::vector<Desire>& d)
{

	if (world.size() <= 0) {
		auto invalid_intent = Intention(IntentionType::None, AgentID::No_one, AgentID::No_one);
		return rule({}, {}, invalid_intent);
	}

	// busca la norma
	bool found = false;
	int i = 0;
	//world[i].has(b, d);

	while (i < world.size() && !found) {
		if (world[i].has(b, d)) {

			//world[i].getRule();
			found = true;
		}
		i++;
	}

	// si no esta vacio y es menor que el maximo es porque esa es la solucion
	if (found) return world[i - 1];

	// si no existe devuelve una regla vacia, invalidad
	auto invalid_intent = Intention(IntentionType::None, AgentID::No_one, AgentID::No_one);
	return rule({}, {}, invalid_intent);
}

int BDIDatabase::getRule2(const std::vector<Belief>& b, const std::vector<Desire>& d)
{
	if (world.size() <= 0) {
		auto invalid_intent = Intention(IntentionType::None, AgentID::No_one, AgentID::No_one);
		return -1;
	}

	// busca la norma
	bool found = false;
	int i = 0;
	world[i].has(b, d);

	while (i < world.size() && !found) {
		if (world[i].has(b, d)) {
			return i;
			found = true;
		}
		else i++;
	}



	// si no esta vacio y es menor que el maximo es porque esa es la solucion
	//if (i < world.size()) return world[i];

	// si no existe devuelve una regla vacia, invalidad
	auto invalid_intent = Intention(IntentionType::None, AgentID::No_one, AgentID::No_one);
	return -1;
}

Intention BDIDatabase::getIntention(const std::string& key)
{
	auto it = intentions.find(key);
	if (it != intentions.end())
	{
		// La intención ya existe
		return it->second;
	}

	return Intention();
}

Intention BDIDatabase::createIntention(const IntentionType ty, const AgentID w, const AgentID t)
{
	Intention newIntention = Intention(ty, w, t);
	intentions[newIntention.name] = newIntention;
	return intentions[newIntention.name];
}


