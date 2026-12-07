# Space Invader | CS210 Build Checkpoint

Space Invader is a single-player C++17 arcade shooter based on the Space Invaders project proposal. Move your ship along the bottom row and fire at waves of descending alien invaders. Each destroyed invader earns 10 points. Each invader that reaches the defense line costs one health point, even if it misses the ship. You start with three health points.

## Build and play

Extract the ZIP and open a terminal in the SpaceInvader folder. The terminal version needs only a C++17 compiler. On macOS or Linux, run:

```sh
c++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o space-invader
./space-invader
```

Enter one command per turn. Use **a** or **d** to move one column, **f** to shoot, **af** or **df** to move and shoot, an empty line to wait, or **q** to quit. The board uses A for the ship, D for a invader and | for a shot. The game advances only on a valid move or wait.

### Optional raylib window

With raylib and its pkg-config entry installed, compile the window entry point separately:

```sh
c++ -std=c++17 window.cpp -o space-invader-window $(pkg-config --cflags --libs raylib)
./space-invader-window
```

Use A/D or the arrow keys to move, Space to fire, and Escape to close. The window advances automatically. Both interfaces use the same game rules in game.h. Compile one entry point at a time because main.cpp, tests.cpp and window.cpp each have their own main function.

## Completed work

- Player movement, boundary checks, shooting, timed spawns, descending enemies, collisions, score, health, wave progression and game over.
- Each wave queues up to eight enemies. One enters every three ticks. Enemies descend every four ticks. The next wave begins when the queue and active enemy count both reach zero.
- Three custom data structures in structures.h are used directly during play.

| Structure | Game operation | Implementation and cost |
| --- | --- | --- |
| Circular singly linked list | Fire calls insertEnd. Each tick visits shots and removes spent nodes. | Head and tail with tail->next = head, adapted from the CS210 circular list. Insertion takes O(1). A full pass visits O(b) nodes for b shots. |
| FIFO queue | Wave setup enqueues spawn records. The game takes the oldest record on each spawn interval. | Fixed circular array with index(position), adapted from the array deque. push_back and pop_front take O(1). |
| Hash table | Spawning inserts an enemy by ID. Movement looks up its record. Hits and breaches remove it. | Five buckets with separate chaining. Lookup, insert and remove take O(1) on average at bounded load and O(n) in the worst case. |

The board stores the ID at each occupied cell. When a shot reaches that cell, the game uses the ID to remove the correct enemy from the table. Queued enemies use different columns within each wave, and a new wave waits for the previous one to finish.

## Tests and sample run

```sh
c++ -std=c++17 -Wall -Wextra -pedantic tests.cpp -o space-invader-tests
./space-invader-tests
```

Expected output:

```text
PASS shot list
PASS spawn queue
PASS enemy table
PASS gameplay
```

The tests cover empty structures, circular links and shot removal, queue wraparound and capacity, colliding hash keys, duplicate keys, movement boundaries, spawning, scoring, wave advancement, and game over.

For a quick live demo, start a fresh terminal game. Type **f**, then **df** four times (press Enter after each command). Press Enter ten more times to wait. The shots fired from columns 4, 6 and 8 hit the three invaders in wave 1. The display reads **Wave 2   Score 30   Health 3**. Enter **q** to exit.

## Remaining work

Polish the window and add a restart control. Player names and saved high scores are still future work. The proposal's binary search tree leaderboard and graph-based enemy routes are optional extensions beyond the three required structures.

## Known issues and limitations

Enemies currently move straight down. Their attack is crossing the defense line. The game has no enemy-fired projectiles. Restarting requires launching the program again. The terminal build and automated tests were run on Linux. The optional graphical front end requires raylib and has not been compiled or play-tested in the checkpoint environment.

## AI assistance

ChatGPT assisted with generating the C++ implementation, documentation and test cases and with running the checkpoint tests.
