# FSMcpp
A finite state machine implementation mainly for game development in form of library, written in C++

## Ideation
### Mechanism
The state machine's intended procedure are as follows (pipe sign "|" indicates that it loops for another
iteration):
- update procedure: init -> update -> returns "continue" |-> update
- push procedure: init -> update -> fire signal -> trigger pause -> push state -> init |-> update
- pop procedure: init -> update -> fire signal -> exit -> pop state -> resume below |-> update
- replace procedure: init -> update -> fire signal -> exit -> pop state -> push state -> init |-> update

As you can see in the replace procedure, it is just two procedures running in order, that is pop topmost state
and then push another state.

### Data structure
The data structure used to contain all the running states was deque, despite the class member of StateMachine
was named "stateStack." Why? Because the data insertion and deletion process takes time complexity
of O(1) and the program only use front item access and manipulation function. The state stored into deque
was arranged into **stack**, the newest state was placed above and controls state machine behaviour; is it
going to push, pop, or just continue updating the stack. Regarding the update procedure, all state that was
pushed into stack are updated from top to bottom, and to control the behaviour of the update, we use the
pause procedure that was run once when anew state was pushed and no longer be the topmost state in stack, and
resume when the state become the topmost state again.
