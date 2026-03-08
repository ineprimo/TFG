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


	// --------------------------------- BELIEFS --------------------------------
	// ---------------- BELIEF HAS
	belief::BHas b_ruPaul_Has = {"RuPaul has a gun", agent::Agent::RuPaul, "Gun"};
	
	// ---------------- BELIEF LOVES
	belief::BLoves b_jyp_Loves = {"JYP loves RuPaul", agent::Agent::JYP, agent::Agent::RuPaul};

	// ---------------- BELIEF HATES
	belief::BHates b_ruPaul_Hates = {"RuPaul hates JYP", agent::Agent::RuPaul, agent::Agent::JYP};

	// ---------------- BELIEF IS DEAD
	belief::BHates b_jyp_isDead = {"RuPaul killed JYP", agent::Agent::JYP, agent::Agent::RuPaul};


	// --------------------------------- DESIRES ---------------------------------
	desire::DKiss d_jyp_kiss_ruPaul = {"JYP wants to kiss RuPaul", agent::Agent::JYP, agent::Agent::RuPaul };

	// --------------------------------- INTENTIONS --------------------------------



	// ---------------------------------- RULES -----------------------------------
	// definiendo reglas
	rule r1 = rule{

	};


}
