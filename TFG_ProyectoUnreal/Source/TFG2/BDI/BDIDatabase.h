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
		negate = false;
	}
	Belief(BeliefType ty, AgentID w, std::string o) : type(ty), who(w), object(o) {
		name = build_belief_name(ty, w, o);
		target = AgentID::No_one;
		negate = false;
	}
	Belief(BeliefType ty, AgentID w, AgentID t) : type(ty), who(w), target(t) {
		name = build_belief_name(ty, w, t);
		object = "None";
		negate = false;
	}

	BeliefType type;
	std::string name;
	AgentID who;
	AgentID target;
	bool negate;

	std::string object;
	
	bool operator==(const Belief& b) const {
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

	void negate(bool a) {
		negate = a;
	}

};

#pragma endregion

#pragma region Desires
// ----------------------------------------------------- DESIRES ----------------------------------------------
///

struct Desire {
	Desire() :
		type(DesireType::None),
		name("None"),
		who(AgentID::No_one),
		target(AgentID::No_one)
	{}
	Desire(const DesireType d, const AgentID w, const AgentID t) :
		type(d),
		who(w), 
		target(t) 
	{
		name = build_desire_name(d, w, t);
	}

	DesireType type;
	std::string name;
	AgentID who;
	AgentID target;

	bool operator==(const Desire& d) const {
		return d.type == type
			&& d.name == name
			&& d.who == who
			&& d.target == target;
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
	Intention(IntentionType ty, AgentID w, AgentID t) : type(ty), who(w), target(t) {
		name = build_intention_name(ty, w, t);
	}
	virtual ~Intention() = default;

	std::string name;
	IntentionType type;
	AgentID who;
	AgentID target;

	bool operator==(const Intention& i) const {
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
	std::vector<Desire> desires;
	// intencion
	Intention intention;

	rule(const std::vector<Belief>& b, const std::vector<Desire>& d, const Intention i)
	{
		for (const auto belief : b) {
			beliefs.push_back(belief);
		}

		for (const auto desire : d) {
			desires.push_back(desire);
		}

		intention = i;
	}


	rule(const rule& r) : beliefs(r.beliefs), desires(r.desires), intention(r.intention)
	{
	
	}

	rule getRule() {
		return { beliefs, desires, intention };
	}


	bool has(const std::vector<Belief>& b, const std::vector<Desire>& d) const {
		if (checkBeliefs(b) && checkDesires(d)){ // 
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
			while (i < b.size() && beliefs[indx] != b[i]) {
				i++;
			}
			if (i > b.size()) equal = false;

			indx++;
		}
		return equal;
	}

	bool checkDesires(const std::vector<Desire>& d) const {
		bool equal = true;
		int indx = 0;
		while (indx < desires.size() && equal) {
			int i = 0;
			while (i < d.size() && desires[indx] != d[i]) {
				i++;
			}
			if (i > d.size()) equal = false;
			indx++;
		}
		return equal;
	}
};

struct beliefs_defs {
	// --------------------------------- BELIEFS ---------------------------------
	// BELIEF HAS
	Belief b_ruPaul_has_gun = Belief(BeliefType::Has, AgentID::RuPaul, "Gun");
	Belief b_jiafei_has_gun = Belief(BeliefType::Has, AgentID::Jiafei, "Gun");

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
	Desire d_jyp_kiss_ruPaul = Desire(DesireType::Kiss, AgentID::JYP, AgentID::RuPaul);

	Desire d_ruPaul_kill_jyp = Desire(DesireType::Kill, AgentID::RuPaul, AgentID::JYP);

};

struct intentions_defs {
	//// --------------------------------- INTENTIONS --------------------------------
	Intention i_jyp_kiss_ruPaul = Intention(IntentionType::Kiss, AgentID::JYP, AgentID::RuPaul);

	Intention i_jyp_dances = Intention(IntentionType::Dance, AgentID::JYP, AgentID::RuPaul);

	Intention i_ruPaul_kill_jyp = Intention(IntentionType::Kill, AgentID::RuPaul, AgentID::JYP);

	Intention i_rupaul_debug = Intention(IntentionType::Debug, AgentID::RuPaul, AgentID::JYP);

};



class TFG2_API BDIDatabase
{
public:
	BDIDatabase();
	~BDIDatabase();

private:
	std::vector<rule> world = std::vector<rule>();
	beliefs_defs b_d;
	desire_defs d_d;
	intentions_defs i_d;

	std::unordered_map<std::string, Belief> beliefs;
	std::unordered_map<std::string, Desire> desires;
	std::unordered_map<std::string, Intention> intentions;

	void defineRules();
	void createPlans();

public:
	/// <summary>
	/// Crea un belief dado un nombre y los parametros de la constructora, lo guarda en la base de datos y lo devuelve
	/// </summary>
	/// <typeparam name="...Args">Argumentos de la constructora del belief</typeparam>
	/// <returns>Belief creado</returns>
	template<typename... Args>
	Belief createBelief(Args&&... args)
	{
		Belief newBelief = Belief(std::forward<Args>(args)...);
		beliefs[newBelief.name] = newBelief;
		return beliefs[newBelief.name];
	}
	/// <summary>
	/// Coge un belief dado su nombre, si no existe el beliefe devuelve un belief invalido
	/// </summary>
	/// <param name="key">Nombre del belief</param>
	/// <returns>Belief encontrado</returns>
	Belief getBelief(const std::string& key);

	/// <summary>
	/// Crea un desire dados sus parametros, lo guarda en la base de datos y lo devuelve
	/// </summary>
	/// <param name="ty">Tipo del desire</param>
	/// <param name="w">Primer agente involucrado</param>
	/// <param name="t">Segundo agente involucrado</param>
	/// <returns>Desire creado</returns>
	Desire createDesire(const DesireType ty, const AgentID w, const AgentID t);

	/// <summary>
	/// Coge un desire dado su nombre, si no existe el desire devuelve un desire vacio
	/// </summary>
	/// <param name="key">Nombre del desire</param>
	/// <returns>Desire encontrado</returns>
	Desire getDesire(const std::string& key);

	Intention getIntention(const std::string& key);

	Intention createIntention(IntentionType ty, AgentID w, AgentID t);

	void setDatabase();

	std::vector<Belief> setBeliefs(AgentID a) const;
	std::vector<Desire> setDesires(AgentID a) const;
	std::vector<Intention> setIntentions(AgentID a);

	std::vector<rule> getWorld() { return world; }
	
private:
	//
	std::vector<Belief> setRuPaulBeliefs() const;
	std::vector<Belief> setJYPBeliefs() const;
	std::vector<Belief> setJiafeiBeliefs() const;
	std::vector<Belief> setBelenEstebanBeliefs() const;

	std::vector<Desire> setRuPaulDesires() const;
	std::vector<Desire> setJYPDesires() const;
	std::vector<Desire> setJiafeiDesires() const;
	std::vector<Desire> setBelenEstebanDesires() const;

	std::vector<Intention> setRuPaulIntentions();
	std::vector<Intention> setJYPIntentions();
	std::vector<Intention> setJiafeiIntentions();
	std::vector<Intention> setBelenEstebanIntentions();

	// segun las creencias relevante y el deseo, se devuelve la norma que lo define (contiene la intencion) si es que existe
	rule getRule(const std::vector<Belief>& b, const std::vector<Desire>& d);
	int getRule2(const std::vector<Belief>& b, const std::vector<Desire>& d);


};
