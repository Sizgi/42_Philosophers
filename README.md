Markdown
# 42 Philosophers - The Dining Philosophers Problem

Hey there! Welcome to my **Philosophers** project! 🍝🎉

The Dining Philosophers problem, originally formulated by Edsger Dijkstra, is a classic computer science simulation used to illustrate challenges in concurrent programming, thread synchronization, deadlocks, and data races.

This repository contains my modular, multi-threaded solution written in C for the **42 Network** curriculum. It compiles with strict flags and manages resources efficiently under demanding synchronization constraints.

---

## 🛑 Disclaimer for 42 Students

This project is a vital milestone in learning concurrency. Please do not copy, fork, or reuse this code blindly for your own submission. The goal of 42 is to learn through struggles and breakthroughs. If you are stuck, read through the logic below, profile your threads, or discuss it with peers—but write your own code. Embrace the struggle and trust the process!

---

## 🚀 Installation & Setup

### Dependencies
* A Unix-like operating system (Linux or macOS)
* GNU `make`
* `cc` or `clang` compiler
* POSIX Threads library (`pthread`)

### One-Line Compilation
Clone the repository and build the executable seamlessly:

```bash
git clone <your-repo-link> && cd philosophers && make
```
🏃‍♂️ Running the Program
The simulation accepts 4 mandatory parameters and 1 optional parameter. The order of arguments is strict:

```bash
./philo [total_philosophers] [time_to_die] [time_to_eat] [time_to_sleep] [max_meals]
```
total_philosophers: The number of philosophers and forks at the table (acceptable range: 1-200).

time_to_die (ms): Maximum time a philosopher can survive without eating since their last meal.

time_to_eat (ms): The time it takes a philosopher to eat while holding two forks.

time_to_sleep (ms): The duration spent sleeping after finishing a meal.

max_meals (Optional): If specified, the simulation finishes safely after everyone completes at least this many meals.

Practical Examples

1. Standard Simulation (Should run infinitely)
```bash
./philo 4 410 200 200
```
2. Simulation with Meal Limits (Terminates cleanly after 5 meals)
```bash
./philo 5 800 200 200 5
```
3. Single Philosopher Case (Will inevitably starve due to lacking a second fork)
```bash
./philo 1 800 200 200
```

💡 Project Architecture & Implementation Details
My solution splits responsibilities across a clean, modular file hierarchy to comply with 42 code standards and ensure absolute maintainability:

1_main.c & 3_philo_funcs.c: Handles parameter count verification, numerical argument checking (char_check), structure initialization (init_data), and thread lifecycle operations.

2_mutex_funcs.c: Dedicated subsystem for mutex creation. Features a centralized, parameter-coded cleanup mechanism (mutex_killer) designed to catch allocation failures midway and tear down previously created mutexes progressively without leaking memory.

4_cycle_funcs.c & 5_take_release_fork.c: Implements the finite-state machine core (Thinking ➔ Eating ➔ Sleeping) along with fork status locking and unlocking mechanics.

6_god_funcs.c: Contains the supervisor logic (gods_supervision). This thread runs a continuous tracking loop, checking timestamps against time_to_die or evaluating whether all philosophers reached max_meals to stop execution gracefully.

9_time_utils.c: High-precision time wrappers implementing Unix gettimeofday() for timestamp monitoring.

⚡ Concurrency Engineering & Solutions
1. Deadlock Avoidance
⚠️ The Challenge: A deadlock occurs if every philosopher picks up their left fork simultaneously and waits indefinitely for their right fork, causing a total halt.

💡 My Solution: I implemented an asymmetric fork acquisition sequence directly inside take_forks.

Even-indexed philosophers lock their right fork first, then their left fork.

Odd-indexed philosophers lock their left fork first, then their right fork.

This breaks the circular wait condition entirely, ensuring the system remains mathematically immune to deadlocks.

2. Data Race Prevention
⚠️ The Challenge: Multiple concurrent threads trying to read and update metrics (such as the meals counter, state markers, or last_meal_time) without synchronization can lead to corrupted memory tracking.

💡 My Solution: I established a strict scoped mutex mapping. Every philosopher structure possesses a dedicated p_mute lock to isolate individual variable modifications, while a centralized gods_mutex wraps global state flags like a_philo_died and all_fed to avoid race conditions during read/write operations.

3. Synchronized Log Outputs
⚠️ The Challenge: If multiple threads attempt to write text logs to standard output (STDOUT) at the exact same fraction of a millisecond, logs will mix, overwrite, or corrupt into unreadable lines.

💡 My Solution: All terminal outputs are guarded by a shared synchronization lock named print_sync. This ensures console write execution is serialized linearly, keeping the logs perfectly legible and chronologically distinct.

4. Advanced Starvation Management (can_eat_this_round)
⚠️ The Challenge: In simulations with odd philosopher counts, thread scheduling behavior can let a faster philosopher finish eating and immediately re-lock a fork before their neighboring peer gets a single thread cycle to respond, leading to premature starvation.

💡 My Solution: To enforce fairness, I introduced a precise round-robin scheduler via can_eat_this_round. Synchronized around a tracking variable (round), odd-numbered simulations force philosophers to compute whether they are permitted to compete for resources in the current phase. If a philosopher is scheduled to wait, they step back, giving their starving neighbors immediate, guaranteed access to the forks.

🛠️ Compilation Commands

Wipe intermediate compiled object files:
```bash
make clean
```
Perform a complete deep-clean (removes object directory, dependency trackers, and binary):
```bash
make fclean
```
Recompile the entire project from scratch:
```bash
make re
```