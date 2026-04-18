// Fill out your copyright notice in the Description page of Project Settings.


#include "BDI/BDIDatabase.h"

BDIDatabase::BDIDatabase()
{
	// define el mundo
	defineRules();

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
		{b_d.b_jyp_loves_ruPaul.get()},
		// desires
		{d_d.d_jyp_kiss_ruPaul.get()},
		// intentions
		i_d.i_jyp_kiss_ruPaul.get()
	};
	world.push_back(std::move(r_kiss));

	rule r_kill = rule{
		// belief
		{b_d.b_jyp_has_kissed_ruPaul.get(), b_d.b_ruPaul_has_gun.get(), b_d.b_ruPaul_hates_jyp.get()},
		// desire
		{d_d.d_ruPaul_kill_jyp.get()},
		// intention
		i_d.i_ruPaul_kill_jyp.get()
	};
	world.push_back(std::move(r_kill));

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

std::unique_ptr<Belief> BDIDatabase::getBelief(const std::string& key)
{
	auto it = beliefs.find(key);
	if (it != beliefs.end())
	{
		// El belief ya existe
		return it->second->clone();
	}

	return nullptr;
}

std::vector<std::unique_ptr<Belief>> BDIDatabase::setRuPaulBeliefs()
{
	std::vector<std::unique_ptr<Belief>> a;

	a.push_back(b_d.b_jyp_has_kissed_ruPaul->clone());
	a.push_back(b_d.b_ruPaul_hates_jyp->clone());

	return a;
}

std::vector<std::unique_ptr<Belief>> BDIDatabase::setJYPBeliefs()
{
	std::vector<std::unique_ptr<Belief>> a;

	a.push_back(b_d.b_jyp_loves_ruPaul->clone());

	return a;
}

std::vector<std::unique_ptr<Belief>> BDIDatabase::setBeliefs(AgentID a)
{
	switch (a)
	{
	case AgentID::No_one:
		return std::vector<std::unique_ptr<Belief>>();
		break;
	case AgentID::Unknown:
		return std::vector<std::unique_ptr<Belief>>();
		break;
	case AgentID::RuPaul:
		return setRuPaulBeliefs();
		break;
	case AgentID::JYP:
		return setJYPBeliefs();
		break;
	default:
		return std::vector<std::unique_ptr<Belief>>();
		break;
	}
	
}

std::vector<std::unique_ptr<Desire>> BDIDatabase::setRuPaulDesires()
{
	std::vector<std::unique_ptr<Desire>> a;

	a.push_back(d_d.d_ruPaul_kill_jyp->clone());

	return a;
}

std::vector<std::unique_ptr<Desire>> BDIDatabase::setJYPDesires()
{
	std::vector<std::unique_ptr<Desire>> a;

	a.push_back(d_d.d_jyp_kiss_ruPaul->clone());

	return a;
}

std::vector<std::unique_ptr<Desire>> BDIDatabase::setDesires(AgentID a)
{
	switch (a)
	{
	case AgentID::No_one:
		return std::vector<std::unique_ptr<Desire>>();
		break;
	case AgentID::Unknown:
		return std::vector<std::unique_ptr<Desire>>();
		break;
	case AgentID::RuPaul:
		return setRuPaulDesires();
		break;
	case AgentID::JYP:
		return setJYPDesires();
		break;
	default:
		return std::vector<std::unique_ptr<Desire>>();
		break;
	}

}

std::vector<std::unique_ptr<Intention>> BDIDatabase::setRuPaulIntentions()
{
	std::vector<std::unique_ptr<Intention>> a;

	//a.push_back(i_d.i_ruPaul_kill_jyp->clone());

	return a;
}

std::vector<std::unique_ptr<Intention>> BDIDatabase::setJYPIntentions()
{
	std::vector<std::unique_ptr<Intention>> a;

	a.push_back(i_d.i_jyp_kiss_ruPaul->clone());

	return a;
}

std::vector<std::unique_ptr<Intention>> BDIDatabase::setIntentions(AgentID a)
{
	switch (a)
	{
	case AgentID::No_one:
		return std::vector<std::unique_ptr<Intention>>();
		break;
	case AgentID::Unknown:
		return std::vector<std::unique_ptr<Intention>>();
		break;
	case AgentID::RuPaul:
		return setRuPaulIntentions();
		break;
	case AgentID::JYP:
		return setJYPIntentions();
		break;
	default:
		return std::vector<std::unique_ptr<Intention>>();
		break;
	}

}

rule BDIDatabase::getRule(const std::vector<std::unique_ptr<Belief>>& b, const std::vector<std::unique_ptr<Desire>>& d)
{
	// busca la norma
	bool found = false;
	int i = 0;
	while (i < world.size() && !found) {
		if (world[i].has(b, d)) found = true;
		else i++;
	}

	if (i < world.size()) return world[i];

	// si no existe devuelve una regla vacia, invalida
	auto invalid_intent = std::make_unique<INone>("invalid", AgentID::No_one, AgentID::No_one);
	return rule({}, {}, invalid_intent.get());
}

std::unique_ptr<Intention> BDIDatabase::getIntention(const std::vector<std::unique_ptr<Belief>>& b, const std::unique_ptr<Desire>& d)
{
	std::vector<std::unique_ptr<Desire>> dv;
	dv.push_back(d->clone());

	rule r = getRule(b, dv);
	return r.getIntention();
}

std::unique_ptr<Belief> BDIDatabase::createNewBelief(BeliefType t, std::string id, AgentID who, AgentID target)
{
	//std::unique_ptr<Belief> newBelif =
	//	std::make_unique<Belief>(id, who,target);

	return std::unique_ptr<Belief>();
}
