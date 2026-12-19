#ifndef FSMCPP_H
#define FSMCPP_H

#include <deque>
#include <string>

namespace fsmcpp {
	class StateMachine;

	enum Signals {
		RESUME	= 0,
		PUSH	= 1,
		POP		= 2,
		REPLACE	= PUSH + POP
	};

	struct Transition {
		Signals signal;
		int stateIndex;
		std::string label;
	};

	class State {
		private:
			using EnterFunction		= void(*)(void);
			using UpdateFunction	= Transition(*)(int);
			using PauseFunction		= void(*)(void);
			using ResumeFunction	= void(*)(void);
			using ExitFunction		= void(*)(void);

		public:
			State(std::string label);
			StateMachine *machine;
			std::string label;
			EnterFunction enter = nullptr;
			UpdateFunction update = nullptr;
			PauseFunction pause = nullptr;
			ResumeFunction resume = nullptr;
			ExitFunction exit = nullptr;
	};

	class StateMachine {
		private:
			std::deque<const State*> states;
			std::deque<const State*> stateStack;
			int push(int stateIndex, std::string label);
			int pop(void);

		public:
			bool stopWhenEmpty = true;
			void addStateDeque(const std::deque<fsmcpp::State> &stateStack);
			void addState(const fsmcpp::State& state);
			int startFromIndex(int stateIndex);
			int startFromLabel(std::string label);
			int update(int dt);
			void printLabels(void);
	};
}

#endif
