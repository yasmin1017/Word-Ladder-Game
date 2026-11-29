Word Ladder Game
About the Project
I developed a word ladder game in C where the player must get from a starting word to an ending word by changing one letter at a time. Each new word must exist in the dictionary, and previously used words cannot be repeated. I also implemented a CPU solver that uses recursion and depth-first search (DFS) to find a solution when the player needs help.

Features
Interactive gameplay through the terminal
CPU-generated word ladder solutions
Word suggestions for players who get stuck
Input validation and duplicate word prevention
Dynamic memory allocation
Recursive searching and backtracking
Skills Used
C programming
Arrays and pointers
String manipulation
Dynamic memory allocation using malloc, calloc, realloc, and free
Recursion
Depth-first search (DFS)
Time Complexity
The CPU solver has a best-case time complexity of O(1) and a worst-case time complexity of O(V + E), where V is the number of words and E is the number of connections between neighboring words.

What I Learned
Throughout this project, I gained a better understanding of pointers, memory management, and recursion in C. One of the more challenging parts was implementing the CPU solver and debugging the recursive function. This project also helped me understand how searching algorithms can be applied to real programming problems.

Development Tools
C
Microsoft Visual Studio
GitHub

How to Run
Download the source code and dictionary file.
Open the C file in Visual Studio.
Make sure the words file is in the program’s working directory.
Build and run the program.
Enter a valid five-letter starting word and ending word.
Change one letter at a time to reach the ending word.
If you get stuck, enter ? to view possible neighboring words or enter CPU to have the program attempt to solve the remaining ladder.
