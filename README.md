# FSMcpp
A finite state machine implementation mainly for game development in form of library, written in C++

## Ideation
The state machine's intended procedure are as follows (pipe sign "|" indicates that it loops for another
iteration):
- update procedure: init -> update -> returns "continue" |-> update
- push procedure: init -> update -> fire signal -> trigger pause -> push state -> init |-> update
- pop procedure: init -> update -> fire signal -> exit -> pop state -> resume below |-> update
- replace procedure: init -> update -> fire signal -> exit -> pop state -> push state -> init |-> update

As you can see in the replace procedure, it is just two procedures running in order, that is pop topmost state
and then push another state.
