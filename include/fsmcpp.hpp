#ifndef FSMCPP_H
#define FSMCPP_H

#include <deque>

namespace fsmcpp {
	enum Signals {
		RESUME = 0,
		PUSH,
		POP,
		REPLACE
	};

	struct Transition {
		Signals signal;
		int stateIndex;
	};

	class State {
		private:
			using EnterFunction		= void(*)(void);
			using UpdateFunction	= Transition(*)(int);
			using PauseFunction		= void(*)(void);
			using ResumeFunction	= void(*)(void);
			using ExitFunction		= void(*)(void);

		public:
			EnterFunction enter;
			UpdateFunction update;
			PauseFunction pause;
			ResumeFunction resume;
			ExitFunction exit;
	};

	class StateMachine {
		private:
			State *states;
			std::deque<State *> stack;

		public:
			StateMachine(State *states);
			int startFrom(int stateIndex);
			int update(int dt);
	};
}

#endif
