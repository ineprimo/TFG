// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include <memory>

#include "CoreMinimal.h"

#include <vector>
#include <string>


namespace agent {
	enum Agent {
		No_one,
		Unknown,
		RuPaul,
		JYP
	};

}

// definicion de las clases base de cada parte del BDI, aqui hay que meter al enum si se quiere crear uno nuevo
// definidos en namespaces distintos para que deje poner valores de enums iguales y no se molesten
#pragma region Beliefs
// ----------------------------------------------------- BELIEFS ----------------------------------------------
namespace belief {
	enum BeliefType {
		None,
		Has,
		Hate,
		Love
	};

	struct Belief {
		Belief(std::string n) : name(n){
			type = BeliefType::None;
		}

		BeliefType type;
		std::string name;

		bool equal(Belief b) const {
			return b.type == type 
				&& b.name == name;
		}
	};

	// ---------------------------------------------------- CUSTOM BELIEFS --------------------------------------------------

	// HAS
	struct BHas : Belief {
		agent::Agent who;
		std::string object;

		BHas(std::string n, agent::Agent w, std::string o) : Belief(n), who(w), object(o){
			type = BeliefType::Has;
		}

	};
	// LOVE
	struct BLoves : Belief {
		agent::Agent lover;
		agent::Agent loved;

		BLoves(std::string n, agent::Agent l, agent::Agent s) : Belief(n), lover(l), loved(s) {
			type = BeliefType::Love;
		}
	};
	// HATE
	struct BHates : Belief {
		agent::Agent hater;
		agent::Agent hated;

		BHates(std::string n, agent::Agent l, agent::Agent s) : Belief(n), hater(l), hated(s) {
			type = BeliefType::Hate;
		}

	};
	// IS DEAD
	struct BIsDead : Belief {
		agent::Agent dead;
		agent::Agent killer;

		BIsDead(std::string n, agent::Agent d, agent::Agent k) : Belief(n), dead(d), killer(k) {
			type = BeliefType::Hate;
		}

	};
}
#pragma endregion

#pragma region Desires
// ----------------------------------------------------- DESIRES ----------------------------------------------
///
namespace desire {
	enum DesireType {
		None,
		Kill,
		Kiss
	};

	struct Desire {
		Desire(std::string n) : name(n) {
			type = DesireType::None;
		}

		DesireType type;
		std::string name;

		bool equal(Desire d) const {
			return d.type == type
				&& d.name == name;
		}
	};


	// ---------------------------------------------------- CUSTOM DESIRES --------------------------------------------------
	// KILL
	struct DKill : Desire {
		agent::Agent who;
		agent::Agent target;

		DKill(std::string n, agent::Agent w, agent::Agent t) : Desire(n), who(w), target(t) {
			type = DesireType::Kill;
		}

	};

	// KISS
	struct DKiss : Desire {
		agent::Agent who;
		agent::Agent target;

		DKiss(std::string n, agent::Agent w, agent::Agent t) : Desire(n), who(w), target(t) {
			type = DesireType::Kiss;
		}

	};

}
#pragma endregion

#pragma region Intentions
// ----------------------------------------------------- INTENTIONS ----------------------------------------------
namespace intention {
	enum IntentionType {
		None,
		Kiss,
		Kill
	};

	struct Intention {
		Intention(std::string n) : name(n) {
			type = IntentionType::None;
		}

		IntentionType type;
		std::string name;

		bool equal(Intention i) const {
			return i.type == type
				&& i.name == name;
		}
	};

	// ---------------------------------------------------- CUSTOM DESIRES --------------------------------------------------
	// KILL
	struct IKill : Intention {
		agent::Agent who;
		agent::Agent target;

		IKill(std::string n, agent::Agent w, agent::Agent t) : Intention(n), who(w), target(t) {
			type = IntentionType::Kill;
		}

	};

	struct IKiss : Intention {
		agent::Agent who;
		agent::Agent target;

		IKiss(std::string n, agent::Agent w, agent::Agent t) : Intention(n), who(w), target(t) {
			type = IntentionType::Kiss;
		}

	};


}
#pragma endregion


// definimos conexiones/reglas
struct rule {
	// creencias
	std::vector<std::shared_ptr<belief::Belief>> beliefs;
	// deseos
	std::vector<std::shared_ptr<desire::Desire>> desires;
	// intencion
	std::shared_ptr<intention::Intention> intention;

	rule(std::vector<std::shared_ptr<belief::Belief>> b, std::vector<std::shared_ptr<desire::Desire>> d, std::shared_ptr<intention::Intention> i)
		: beliefs(b), desires(d), intention(i) {

	}

	bool has(std::vector<belief::Belief> b, std::vector<desire::Desire> d) const {
		if (checkBeliefs(b) && checkDesires(d)){ 
			return true;
		}
		return false;
	}

	std::shared_ptr<intention::Intention> getIntention() const {
		return intention;
	}

	bool checkBeliefs(std::vector<belief::Belief> b) const {
		bool equal = true;
		int indx = 0;
		while(indx < beliefs.size() && equal){
			int i = 0;
			while (i < b.size() && !beliefs[indx]->equal(b[i])) {
				i++;
			}
			if (i > b.size()) equal = false;
		}
		return equal;
	}

	bool checkDesires(std::vector<desire::Desire> d) const {
		bool equal = true;
		int indx = 0;
		while (indx < desires.size() && equal) {
			int i = 0;
			while (i < d.size() && !desires[indx]->equal(d[i])) {
				i++;
			}
			if (i > d.size()) equal = false;
		}
		return equal;
	}
};

class TFG2_API BDIDatabase
{
public:
	BDIDatabase();
	~BDIDatabase();

	std::vector<rule> world;

	void defineRules();
	void createPlans();

	// segun las creencias relevante y el deseo, se devuelve la norma que lo define (contiene la intencion) si es que existe
	rule getRule(std::vector<belief::Belief> b, std::vector<desire::Desire> d);
};
