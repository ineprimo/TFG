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
	std::shared_ptr<belief::BHas> b_ruPaul_has_gun =
		std::make_shared<belief::BHas>("RuPaul has a gun", agent::Agent::RuPaul, "Gun");

	std::shared_ptr<belief::BHas> b_jyp_has_kissed_ruPaul =
		std::make_shared<belief::BHas>("JYP kissed RuPaul", agent::Agent::RuPaul, "Gun");

	// BELIEF LOVES
	std::shared_ptr<belief::BLoves> b_jyp_loves_ruPaul =
		std::make_shared<belief::BLoves>("JYP loves RuPaul", agent::Agent::JYP, agent::Agent::RuPaul);

	// BELIEF HATES
	std::shared_ptr<belief::BHates> b_ruPaul_hates_jyp =
		std::make_shared<belief::BHates>("RuPaul hates JYP", agent::Agent::RuPaul, agent::Agent::JYP);

	// BELIEF IS DEAD
	std::shared_ptr<belief::BHates> b_jyp_isDead =
		std::make_shared<belief::BHates>("RuPaul killed JYP", agent::Agent::JYP, agent::Agent::RuPaul);

	// --------------------------------- DESIRES ---------------------------------
	std::shared_ptr<desire::DKiss> d_jyp_kiss_ruPaul =
		std::make_shared<desire::DKiss>("JYP wants to kiss RuPaul", agent::Agent::JYP, agent::Agent::RuPaul);

	std::shared_ptr<desire::DKill> d_ruPaul_kill_jyp =
		std::make_shared<desire::DKill>("RuPaul wants to kill JYP", agent::Agent::RuPaul, agent::Agent::JYP);

	// --------------------------------- INTENTIONS --------------------------------
	std::shared_ptr<intention::IKiss> i_jyp_kiss_ruPaul =
		std::make_shared<intention::IKiss>("JYP kisses RuPaul", agent::Agent::JYP, agent::Agent::RuPaul);

	std::shared_ptr<intention::IKill> i_ruPaul_kill_jyp =
		std::make_shared<intention::IKill>("RuPaul kills JYP", agent::Agent::RuPaul, agent::Agent::JYP);

	// ---------------------------------- RULES -----------------------------------
	// definiendo reglas
	rule r1 = rule{
		{b_jyp_loves_ruPaul},			// si jyp ama a rupaul
		{d_jyp_kiss_ruPaul},			// si jyp quiere besar a rupaul
		i_jyp_kiss_ruPaul				// 
	};

	rule r2 = rule{
		{b_ruPaul_has_gun, b_jyp_has_kissed_ruPaul, b_ruPaul_hates_jyp},	// ruPaul tiene una pistola, fue besado por jyp y le odia
		{d_ruPaul_kill_jyp},												// rupaul quiere matar a jyp
		i_ruPaul_kill_jyp
	};

	world.push_back(r1);
	world.push_back(r2);
}

void BDIDatabase::createPlans()
{
	//TODO: crear planes a partir de las reglas del mundo
}

rule BDIDatabase::getRule(std::vector<belief::Belief> b, std::vector<desire::Desire> d)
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
	return rule({}, {}, std::make_shared<intention::Intention>("invalid"));
}
