# TeamProject


Project is a dungeon crawler where the player explored connected rooms to collect items encounter monsters, and attempt to get to the exit with your treasure. Game uses a hashtable, stack, priority queue, graphs, BFS, and sorting.

Ethan
	Main game loop and commands
	Player and monster combay
	Win/Loss
	Makefile and README

Jacob
	Dungeon map and adjacency list
	BFS monster pathfinding
	Room description and connections
	Look and go commands

Paige
	Hash table inventory
	Stack based undo
	Take, drop, inventory and use commands


#Sorting Implementation
the game uses a custom insertion sort to show inventory items in descending order by value and to sort the final score table from highest to lowest.

Insertion sort time : 0(n^2) worse one
merge sort time : 0(n log n)


Sorting Comparison
We added insertion sort and merge sort to compare the performance using 1500 generated items
the results from one test show
    Insertion Sort: 28.9611 ms
    Merge Sort : 1.19642 ms
    Both algorithms had matching results but merge sort was about 24 times faster this run

The final score is calculated using the total value of inventory items, 10 points for each monster defeat, and your remaining health.
