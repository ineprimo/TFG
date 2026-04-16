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
	Belief(std::string n) : name(n){
		type = BeliefType::None;
	}
	virtual ~Belief() = default;

	BeliefType type;
	std::string name;
	
	bool equal(const Belief* b) const {
		return b->type == type 
			&& b->name == name;
	}

	std::string getName() const { return name; }
	virtual std::unique_ptr<Belief> clone() const = 0;
};

// ---------------------------------------------------- CUSTOM BELIEFS --------------------------------------------------
// SEES
struct BSees : Belief {
	AgentID observer;
	AgentID observed;

	BSees(std::string n, AgentID o, AgentID s) : Belief(n), observer(o), observed(s) {
		type = BeliefType::See;
	}

	std::unique_ptr<Belief> clone() const override {
		return std::make_unique<BSees>(*this);
	}
};
// HAS
struct BHas : Belief {
	AgentID who;
	std::string object;

	BHas(std::string n, AgentID w, std::string o) : Belief(n), who(w), object(o){
		type = BeliefType::Has;
	}

	std::unique_ptr<Belief> clone() const override {
		return std::make_unique<BHas>(*this);
	}
};
// LOVE
struct BLoves : Belief {
	AgentID lover;
	AgentID loved;

	BLoves(std::string n, AgentID l, AgentID s) : Belief(n), lover(l), loved(s) {
		type = BeliefType::Love;
	}

	std::unique_ptr<Belief> clone() const override {
		return std::make_unique<BLoves>(*this);
	}
};
// HATE
struct BHates : Belief {
	AgentID hater;
	AgentID hated;

	BHates(std::string n, AgentID l, AgentID s) : Belief(n), hater(l), hated(s) {
		type = BeliefType::Hate;
	}

	std::unique_ptr<Belief> clone() const override {
		return std::make_unique<BHates>(*this);
	}
};
// IS DEAD
struct BIsDead : Belief {
	AgentID dead;
	AgentID killer;

	BIsDead(std::string n, AgentID d, AgentID k) : Belief(n), dead(d), killer(k) {
		type = BeliefType::Hate;
	}

	std::unique_ptr<Belief> clone() const override {
		return std::make_unique<BIsDead>(*this);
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

	Intention(std::string n, AgentID w, AgentID t) : name(n), who(w), target(t) {
		type = IntentionType::None;
	}
	virtual ~Intention() = default;

	IntentionType type;
	std::string name;
	AgentID who;
	AgentID target;

	bool equal(const Intention* i) const {
		return i->type == type
			&& i->name == name
			&& i->who == who
			&& i->target == target;
	}

	virtual std::unique_ptr<Intention> clone() const = 0;
};

// ---------------------------------------------------- CUSTOM DESIRES --------------------------------------------------
struct INone : Intention {
	INone(std::string n, AgentID w, AgentID t) : Intention(n, w, t) {
		type = IntentionType::None;
	}

	std::unique_ptr<Intention> clone() const override {
		return std::make_unique<INone>(*this);
	}
};

// KILL
struct IKill : Intention {


	IKill(std::string n, AgentID w, AgentID t) : Intention(n, w, t) {
		type = IntentionType::Kill;
	}

	std::unique_ptr<Intention> clone() const override {
		return std::make_unique<IKill>(*this);
	}
};

struct IKiss : Intention {

	IKiss(std::string n, AgentID w, AgentID t) : Intention(n, w, t) {
		type = IntentionType::Kiss;
	}

	std::unique_ptr<Intention> clone() const override {
		return std::make_unique<IKiss>(*this);
	}
};



#pragma endregion


// definimos conexiones/reglas
struct rule {
	// creencias
	std::vector<std::unique_ptr<Belief>> beliefs;
	// deseos
	std::vector<std::unique_ptr<Desire>> desires;
	// intencion
	std::unique_ptr<Intention> intention;

	rule(const std::vector<Belief*>& b, const std::vector<Desire*>& d, const Intention* i)
	{
		for (auto* belief : b) {
			if (belief != nullptr)
				beliefs.push_back(belief->clone());
		}

		for (auto* desire : d) {
			if (desire != nullptr)
				desires.push_back(desire->clone());
		}

		if (i != nullptr) {
			intention = i->clone();
		}
	}

	rule(const rule& other)
	{
		for (const auto& belief : other.beliefs) {
			if (belief != nullptr)
				beliefs.push_back(belief->clone());
		}

		for (const auto& desire : other.desires) {
			if (desire != nullptr)
				desires.push_back(desire->clone());
		}

		if (other.intention != nullptr) {
			intention = other.intention->clone();
		}
	}

	rule(rule&&) noexcept = default;
	rule& operator=(rule&&) noexcept = default;

	bool has(const std::vector<std::unique_ptr<Belief>>& b, const std::vector<std::unique_ptr<Desire>>& d) const {
		if (checkBeliefs(b) && checkDesires(d)){ 
			return true;
		}
		return false;
	}

	std::unique_ptr<Intention> getIntention() const {
		return intention->clone();
	}

	bool checkBeliefs(const std::vector<std::unique_ptr<Belief>>& b) const {
		bool equal = true;
		int indx = 0;
		while(indx < beliefs.size() && equal){
			int i = 0;
			while (i < b.size() && !beliefs[indx]->equal(b[i].get())) {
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
	std::unique_ptr<BHas> b_ruPaul_has_gun =
		std::make_unique<BHas>("RuPaul has a gun", AgentID::RuPaul, "Gun");

	std::unique_ptr<BHas> b_jyp_has_kissed_ruPaul =
		std::make_unique<BHas>("JYP kissed RuPaul", AgentID::RuPaul, "Gun");

	// BELIEF LOVES
	std::unique_ptr<BLoves> b_jyp_loves_ruPaul =
		std::make_unique<BLoves>("JYP loves RuPaul", AgentID::JYP, AgentID::RuPaul);

	// BELIEF HATES
	std::unique_ptr<BHates> b_ruPaul_hates_jyp =
		std::make_unique<BHates>("RuPaul hates JYP", AgentID::RuPaul, AgentID::JYP);

	// BELIEF IS DEAD
	std::unique_ptr<BHates> b_jyp_isDead =
		std::make_unique<BHates>("RuPaul killed JYP", AgentID::JYP, AgentID::RuPaul);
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
	std::unique_ptr<IKiss> i_jyp_kiss_ruPaul =
		std::make_unique<IKiss>("JYP kisses RuPaul", AgentID::JYP, AgentID::RuPaul);

	std::unique_ptr<IKill> i_ruPaul_kill_jyp =
		std::make_unique<IKill>("RuPaul kills JYP", AgentID::RuPaul, AgentID::JYP);

};



//// ---------------------------------- RULES -----------------------------------
//// definiendo reglas
//rule r1 = rule{
//	{b_jyp_loves_ruPaul},			// si jyp ama a rupaul
//	{d_jyp_kiss_ruPaul},			// si jyp quiere besar a rupaul
//	i_jyp_kiss_ruPaul				// 
//};
//
//rule r2 = rule{
//	{b_ruPaul_has_gun, b_jyp_has_kissed_ruPaul, b_ruPaul_hates_jyp},	// ruPaul tiene una pistola, fue besado por jyp y le odia
//	{d_ruPaul_kill_jyp},												// rupaul quiere matar a jyp
//	i_ruPaul_kill_jyp
//};


class TFG2_API BDIDatabase
{
public:
	BDIDatabase();
	~BDIDatabase();

	std::vector<rule> world;
	beliefs_defs b_d;
	desire_defs d_d;
	intentions_defs i_d;

	std::unordered_map<std::string, std::unique_ptr<Belief>> beliefs;

	void defineRules();
	void createPlans();

	/// <summary>
	/// Crea un belief dado un nombre y los parametros de la constructora, lo guarda en la base de datos y lo devuelve
	/// </summary>
	/// <typeparam name="T">Tipo del belief a crear</typeparam>
	/// <typeparam name="...Args">Argumentos de la constructora sin el nombre</typeparam>
	/// <param name="key">Nombre del belief</param>
	/// <param name="args">Argumentos de la constructora sin el nombre</param>
	/// <returns>Belief creado</returns>
	template <typename T, typename... Args>
	std::unique_ptr<Belief> createBelief(const std::string& key, Args&&... args)
	{
		// Si no existe creamos uno nuevo que usaran mas agentes
		beliefs[key] = std::make_unique<T>(key, std::forward<Args>(args)...);

		return beliefs[key]->clone();
	}
	/// <summary>
	/// Coge un belief dado su nombre
	/// </summary>
	/// <param name="key">Nombre del belief</param>
	/// <returns>Belief encontrado</returns>
	std::unique_ptr<Belief> getBelief(const std::string& key);

	//
	std::vector<std::unique_ptr<Belief>> setRuPaulBeliefs();
	std::vector<std::unique_ptr<Belief>> setJYPBeliefs();
	std::vector<std::unique_ptr<Belief>> setBeliefs(AgentID a);

	std::vector<std::unique_ptr<Desire>> setRuPaulDesires();
	std::vector<std::unique_ptr<Desire>> setJYPDesires();
	std::vector<std::unique_ptr<Desire>> setDesires(AgentID a);

	std::vector<std::unique_ptr<Intention>> setRuPaulIntentions();
	std::vector<std::unique_ptr<Intention>> setJYPIntentions();
	std::vector<std::unique_ptr<Intention>> setIntentions(AgentID a);

	// segun las creencias relevante y el deseo, se devuelve la norma que lo define (contiene la intencion) si es que existe
	rule getRule(const std::vector<std::unique_ptr<Belief>>& b, const std::vector<std::unique_ptr<Desire>>& d);

	std::unique_ptr<Intention> getIntention(const std::vector<std::unique_ptr<Belief>>& b, const std::unique_ptr<Desire>& d);
};
