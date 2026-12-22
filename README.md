# FSMcpp
A finite state machine implementation mainly for game development purpose in form of class library,
written in C++

## Table of Contents
- [Table of Contents](#table-of-contents)
- [Background](#background)
- [Preview Code](#preview-code)
- [Design](#design)
- [Features](#features)
- [Installation](#installation)
    - [Copy the Source Codes](#copy-the-source-codes)
    - [Compiled](#compiled)
        - [Static Library](#static-library)
        - [Shared Library](#shared-library)
- [Usage](#usage)
- [Contributions](#contributions)

## Background
I have been experimented making games in many different language, starting form the old programming language C
with raylib and transitioning to Typescript with pixi.js, where most of those game was written in Typescript.

So, from those experience, i have noticed a so-called "Design Pattern" that always appear in those games, that
is state machine. State machine controls the state of our game and even each of the game entities, like for
example transitioning from main menu state to gameplay state, or changing the player state from standing still
to moving, that is such a common problem in programming game logic.

But the problem with that is writing state machine is tedious and time consuming, at least for me. Fortunately,
there's a law in writing a good code and that is Reusability and Single Responsibility Code. In my oppinion,
this implies that finite state machine must be reusable across many project and it should only have one purpose,
to control the game logic.

## Preview Code
In the main file:
```cpp
#include "fsmcpp.hpp"

// Place the definition file somewhere
class CustomState : public fsmcpp::State {};
class CustomSecond : public fsmcpp::State {};

int main(void) {
    auto stateone = std::make_unique<CustomState>();
    auto statetwo = std::make_unique<CustomSecond>();

    fsmcpp::StateMachine machine = fsmcpp::StateMachine();
    machine.addState(*stateone);
    machine.addState(*statetwo);
    machine.startFromIndex(0);      // stateone
    while (true) {
        if (!machine.update(0)) break;
    }

    return 0;
}
```
File somewhere defining derived State class:
```cpp
// There are other procedure to everride as well like pause and resume.
class CustomState : public fsmcpp::State {
    public:
        CustomState() : fsmcpp::State("primary") {};

        void enter() override {
            std::cout << "Hello, this is the [primary] state entry point\n";
            return;
        }

        fsmcpp::Transition update(int dt) override {
            std::cout << "Here, we are in update of [primary]\n";
            return fsmcpp::Transition { fsmcpp::Signals::REPLACE, -1, "secondary" };
        }
};

class CustomSecond : public fsmcpp::State {
    public:
        CustomSecond() : fsmcpp::State("secondary") {};

        void enter() override {
            std::cout << "Hello, this is the [secondary] state entry point\n";
            return;
        }

        fsmcpp::Transition update(int dt) override {
            std::cout << "Here, we are in update of [secondary]\n";
            return fsmcpp::Transition { fsmcpp::Signals::POP };
        }

        void exit() override {
            std::cout << "Exiting [secondary] state...\n";
            return;
        }
};
```

## Design
The implemented state machine follows the principle of state stacking, where in this case the topmost state
pushed to state stack is controlling the program flow, it can push another state which make it switch position
to take the controller responsibility, pop itself out of the stack.

All state has has 5 function, that is enter function (run whenever it is added into stack), update function
(it runs in loop as long it is inside the stack), pause function (triggered when it no longer the topmost state),
resume function (the vice versa of pause function), and exit function (triggered when popped from the stack),
where each of those function must be overridden so that it is extendable by the user implementation.

The stack of the state machine will update all of the state machine pushed into, from top to bottom of the
stack by running each of the state's update function. The state machine update function also has return value,
1 if the stack is not empty and 0 if otherwise, useful if the update function was provided into `while` loop.

The state and state machine was also meant to be nestable with another state machine, for example a state has
state machine object and some state objects as class parameter in it and it will run the state machine as long
as the parent state was inside outer state machine, where we can use them to implement almost all of the game
features.

## Features
- Implemented `StateMachine` class ready for use, just derive `State` class and run the machine.
- Each `State` class has `enter`, `update`, `pause`, `resume`, and `exit` virtual method.
- Controll state flow using return value of the `update` method, that is `Transition` struct.
- Machine doesn't throw error when one or more of the mentioned State method above didn't defined yet.
- Single file source code and header file for the sake of simplicity.
- Compile-it-yourself library so that it can be compiled into static or shared library depending on usage.
- Some C++ standard libraries already included in header file: `<deque>`, `<string>`, and `<memory>`.

## Installation
There are two methods to install and get this library to your machine, each with their own caveats. Make sure
in each installation method to always include the single header file `fsmcpp.hpp` in your project's `include`
directory.
### Copy the Source Codes
This is the eaiest installation method, just copy the source code in `src` and its header file in `include`
which each file was named respectively `fsmcpp.cpp` and `fsmcpp.hpp`. Then compile the code along with your
project's codes.
### Compiled
First, clone this repo and get into that directory:
```sh
git clone https://github.com/VrecTangleRNG/FSMcpp.git fsmcpp &&
cd fsmcpp/
```
Optionally read and edit code in `./src/fsmcpp.cpp`.
After that, follow one of these steps to compile the source code into static or shared library.
#### Static Library
Compile the source code:
```sh
g++ -c ./src/fsmcpp.cpp -I include/
```
This generates `fsmcpp.o` file, and that's it for the library has been compiled and ready to be linked.
Optionally, if you want to archive it into a proper static library:
```sh
ar rcs libfsmcpp.a fsmcpp.o
```
The output of the command above is `libfsmcpp.a`.
#### Shared Library
Compile the source code and link into shared library:
```sh
g++ -c -fPIC ./src/fsmcpp.cpp -I ./include/ &&
g++ -shared ./fsmcpp.o -o libfsmcpp.so
```
This will output `fsmcpp.o` and `libfsmcpp.so`.

## Usage
I will write the documentation soon enough, trust. For now, just analyze the [Preview Code](#preview-code) and
try to get some understanding on how the state machine works.

## Contributions
- This project was made and maintained by myself, [VrecTangleRNG](https://github.com/VrecTangleRNG).
- Everyone are open to push any issues about bugs and request features.
