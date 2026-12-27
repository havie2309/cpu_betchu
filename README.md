# CPU Betchu

A multithreaded Texas Hold'em poker simulator developed in C as a
final project for CSC 213: Operating Systems at Grinnell College.

## Features

- Six-player gameplay with one human and five autonomous bots.
- 200 Monte Carlo simulations per betting round across 4 POSIX worker threads.
- Difficulty-weighted lottery scheduling for simulation workload distribution.
- Mutex-based synchronization for shared simulation results.
- Hand evaluation using all 21 possible five-card combinations.
- Dynamic memory management, input validation, and persistent game logging.

## Technologies

C, Linux, POSIX Threads (pthreads), ncurses

## Build and Run

Requirements: Clang, Make, and ncurses development libraries.

```bash
git clone https://github.com/havie2309/cpu_betchu.git
cd cpu_betchu
make
./betchu
```

## Project Structure

| File | Description |
|---|---|
| `main.c` | Main game loop |
| `engine.c` | Game state and betting logic |
| `scheduler.c` | Multithreading and lottery scheduling |
| `cal.c` | Poker hand evaluation |
| `bots.c` | Probability-based bot decisions |
| `player.c` | Player management and input handling |
| `persist.c` | Game state logging |
| `ui.c` | Terminal interface |
| `utils.c` | Card and deck utilities |
