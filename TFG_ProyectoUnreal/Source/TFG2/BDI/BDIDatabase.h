// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include <memory>
#include <vector>
#include <string>
#include <unordered_map>

#include "CoreMinimal.h"
#include "BDI_Definitions.h"


// definicion de las clases base de cada parte del BDI, aqui hay que meter al enum si se quiere crear uno nuevo
// definidos en namespaces distintos para que deje poner valores de enums iguales y no se molesten
#pragma region Beliefs
// ----------------------------------------------------- BELIEFS ----------------------------------------------

struct Belief {
	Belief() {
		name = "invalid";
		type = BeliefType::None;
		object = "None";
		who = AgentID::No_one;
		target = AgentID::No_one;
	}
	Belief(std::string n, BeliefType ty, AgentID w, AgentID t, std::string o) : type(ty), name(n), who(w), target(t), object(o) { }
	Belief(std::string n, BeliefType ty, AgentID w, AgentID t) : type(ty), name(n), who(w), target(t){
		object = "None";
	}
	Belief(std::string n, BeliefType ty, AgentID w, std::string o) : type(ty), name(n), who(w), object(o) {
		target = AgentID::No_one;
	}
	Belief(BeliefType ty, AgentID w, std::string o) : type(ty), who(w), object(o) {
		std::string sw = enum_to_agent(w);
		std::string sb = enum_to_belief(ty);
		name = sw + "_" + sb + "_" + o;
		target = AgentID::No_one;
	}
	Belief(BeliefType ty, AgentID w, AgentID t) : type(ty), who(w), target(t) {
		std::string sw = enum_to_agent(w);
		std::string sb = enum_to_belief(ty);
		std::string st = enum_to_agent(t);
		name = sw + "_" + sb + "_" + st;
		object = "None";
	}


	virtual ~Belief() = default;

	BeliefType type;
	std::string name;
	AgentID who;
	AgentID target;

	std::string object;
	
	bool equal(const Belief& b) const {
		if(object == "None")
			return b.type == type 
			&& b.name == name 
			&& b.target == target 
			&& b.who == who;
		else
			return b.type == type
			&& b.name == name
			&& b.target == target
			&& b.object == object;
	}

	std::string getName() const { return name; }

	std::unique_ptr<Belief> clone() const {
		return std::make_unique<Belief>(*this);
	}
};

#pragma endregion

#pragma region Desires
// ----------------------------------------------------- DESIRES ----------------------------------------------
///

struct Desire {
	Desire(std::string n) : name(n) {
		type = DesireType::None;
	}
	virtual ~Desire() = default;

	DesireType type;
	std::string name;

	bool equal(const Desire* d) const {
		return d->type == type
			&& d->name == name;
	}

	virtual std::unique_ptr<Desire> clone() const = 0;
};


// ---------------------------------------------------- CUSTOM DESIRES --------------------------------------------------
struct DNone : Desire {
	AgentID who;
	AgentID target;

	DNone(std::string n, AgentID w, AgentID t) : Desire(n), who(w), target(t) {
		type = DesireType::None;
	}

	std::unique_ptr<Desire> clone() const override {
		return std::make_unique<DNone>(*this);
	}
};

// KILL
struct DKill : Desire {
	AgentID who;
	AgentID target;

	DKill(std::string n, AgentID w, AgentID t) : Desire(n), who(w), target(t) {
		type = DesireType::Kill;
	}

	std::unique_ptr<Desire> clone() const override {
		return std::make_unique<DKill>(*this);
	}
};

// KISS
struct DKiss : Desire {
	AgentID who;
	AgentID target;

	DKiss(std::string n, AgentID w, AgentID t) : Desire(n), who(w), target(t) {
		type = DesireType::Kiss;
	}

	std::unique_ptr<Desire> clone() const override {
		return std::make_unique<DKiss>(*this);
	}
};


#pragma endregion

#pragma region Intentions
// ----------------------------------------------------- INTENTIONS ----------------------------------------------

struct Intention {
	Intention() {
		type = IntentionType::None;
		name = "None";
		who = AgentID::No_one;
		target = AgentID::No_one;
	}
	Intention(std::string n, IntentionType ty, AgentID w, AgentID t) : name(n), type(ty), who(w), target(t) {
	}
	virtual ~Intention() = default;

	std::string name;
	IntentionType type;
	AgentID who;
	AgentID target;

	bool equal(const Intention& i) const {
		return i.type == type
			&& i.name == name
			&& i.who == who
			&& i.target == target;
	}


};
#pragma endregion

// definimos conexiones/reglas
struct rule {
	// creencias
	std::vector<Belief> beliefs;
	// deseos
	std::vector<std::unique_ptr<Desire>> desires;
	// intencion
	Intention intention;

	rule(const std::vector<Belief>& b, const std::vector<Desire*>& d, const Intention i)
	{
		for (auto belief : b) {
			if (&belief != nullptr)
				beliefs.push_back(belief);
		}

		for (auto* desire : d) {
			if (desire != nullptr)
				desires.push_back(desire->clone());
		}

		intention = i;
	}

	rule(const rule& other)
	{
		for (const auto belief : other.beliefs) {
				beliefs.push_back(belief);
		}

		for (const auto& desire : other.desires) {
			if (desire != nullptr)
				desires.push_back(desire->clone());
		}

		intention = other.intention;
	}

	rule(rule&&) noexcept = default;
	rule& operator=(rule&&) noexcept = default;

	bool has(const std::vector<Belief>& b, const std::vector<std::unique_ptr<Desire>>& d) const {
		if (checkBeliefs(b) && checkDesires(d)){ 
			return true;
		}
		return false;
	}

	Intention getIntention() const {
		return intention;
	}

	bool checkBeliefs(const std::vector<Belief>& b) const {
		bool equal = true;
		int indx = 0;
		while(indx < beliefs.size() && equal){
			int i = 0;
			while (i < b.size() && !beliefs[indx].equal(b[i])) {
				i++;
			}
			if (i > b.size()) equal = false;
		}
		return equal;
	}

	bool checkDesires(const std::vector<std::unique_ptr<Desire>>& d) const {
		bool equal = true;
		int indx = 0;
		while (indx < desires.size() && equal) {
			int i = 0;
			while (i < d.size() && !desires[indx]->equal(d[i].get())) {
				i++;
			}
			if (i > d.size()) equal = false;
		}
		return equal;
	}
};

struct beliefs_defs {
	// --------------------------------- BELIEFS ---------------------------------
	// BELIEF HAS
	Belief b_ruPaul_has_gun = Belief(BeliefType::Has, AgentID::RuPaul, "Gun");

	Belief b_jyp_has_kissed_ruPaul = Belief(BeliefType::Has, AgentID::RuPaul, "Gun");

	// BELIEF LOVES
	Belief b_jyp_loves_ruPaul = Belief(BeliefType::Love, AgentID::JYP, AgentID::RuPaul);

	// BELIEF HATES
	Belief b_ruPaul_hates_jyp = Belief(BeliefType::Hate, AgentID::RuPaul, AgentID::JYP);

	// BELIEF IS DEAD
	Belief b_jyp_isDead = Belief(BeliefType::Dead, AgentID::JYP, AgentID::RuPaul);
};

struct desire_defs {
	// --------------------------------- DESIRES ---------------------------------
	std::unique_ptr<DKiss> d_jyp_kiss_ruPaul =
		std::make_unique<DKiss>("JYP wants to kiss RuPaul", AgentID::JYP, AgentID::RuPaul);

	std::unique_ptr<DKill> d_ruPaul_kill_jyp =
		std::make_unique<DKill>("RuPaul wants to kill JYP", AgentID::RuPaul, AgentID::JYP);

};

struct intentions_defs {
	//// --------------------------------- INTENTIONS --------------------------------
	Intention i_jyp_kiss_ruPaul = Intention("JYP kisses RuPaul", IntentionType::Kiss, AgentID::JYP, AgentID::RuPaul);

	Intention i_ruPaul_kill_jyp = Intention("RuPaul kills JYP", IntentionType::Kill, AgentID::RuPaul, AgentID::JYP);

};



class TFG2_API BDIDatabase
{
public:
	BDIDatabase();
	~BDIDatabase();

	std::vector<rule> world;
	beliefs_defs b_d;
	desire_defs d_d;
	intentions_defs i_d;

	std::unordered_map<std::string, Belief> beliefs;

	void defineRules();
	void createPlans();

	/// <summary>
	/// Crea un belief dado un nombre y los parametros de la constructora, lo guarda en la base de datos y lo devuelve
	/// </summary>
	/// <typeparam name="T">Tipo del belief a crear</typeparam>
	/// <param name="key">Nombre del belief</param>
	/// <returns>Belief creado</returns>
	Belief createBelief(const std::string& key, BeliefType ty, AgentID w, AgentID t = AgentID::No_one, std::string o = "None")
	{
		Belief newBelief = Belief(key, ty, w, t, o);
		beliefs[key] = newBelief;
		return newBelief;
	}
	/// <summary>
	/// Coge un belief dado su nombre, si no existe el beliefe devuelve un belief invalido
	/// </summary>
	/// <param name="key">Nombre del belief</param>
	/// <returns>Belief encontrado</returns>
	Belief getBelief(const std::string& key);

	//
	std::vector<Belief> setRuPaulBeliefs();
	std::vector<Belief> setJYPBeliefs();
	std::vector<Belief> setBeliefs(AgentID a);

	std::vector<std::unique_ptr<Desire>> setRuPaulDesires();
	std::vector<std::unique_ptr<Desire>> setJYPDesires();
	std::vector<std::unique_ptr<Desire>> setDesires(AgentID a);

	std::vector<Intention> setRuPaulIntentions();
	std::vector<Intention> setJYPIntentions();
	std::vector<Intention> setIntentions(AgentID a);

	// segun las creencias relevante y el deseo, se devuelve la norma que lo define (contiene la intencion) si es que existe
	rule getRule(const std::vector<Belief>& b, const std::vector<std::unique_ptr<Desire>>& d);

	Intention getIntention(const std::vector<Belief>& b, const std::unique_ptr<Desire>& d);
};
