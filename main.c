#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Parameters
#define MAX_DICTIONARY_SIZE 10000
#define MAX_LADDER_LENGTH 100
#define WORD_LENGTH 5
#define MAX_NEIGHBORS 125


//------------------------------------------------
// Load all 5 letter words from the specified file into an Nx6 character array.
// DO NOT ALTER THIS FUNCTION
//------------------------------------------------
void createWordList(const char filename[], char dictionary[][WORD_LENGTH + 1], int* N) {

	// Open the file for reading
	FILE* file = fopen(filename, "r");
	if (file == NULL) {
		printf("Error opening file %s\n", filename);
		exit(1);
	}

	char line[10]; // Buffer to hold each line from the file

	while (fgets(line, 10, file) != NULL) {
		// Remove newline character if present
		line[WORD_LENGTH] = '\0';
		strcpy(dictionary[*N], line);
		(*N)++;

		// Prevent buffer overflow
		if (*N >= MAX_DICTIONARY_SIZE) {
			printf("Warning: Dictionary size limit reached\n");
			break;
		}
	}// end while

	fclose(file);

} // end createWordList

//------------------------------------------------
// Check if a word is in the dictionary
// Return 1 if the word is found; otherwise return 0.
//------------------------------------------------
// Your code here
int isInDictionary(const char word[], char dictionary[][WORD_LENGTH + 1], int N) {
	for (int i = 0; i < N; i++) {
		if (strcmp(word, dictionary[i]) == 0) {
			return 1;
		}
	}
	return 0;
}

//------------------------------------------------
// Check if two words differ by exactly one letter
// Return 1 if they differ by exactly one letter; otherwise return 0.
//------------------------------------------------
// Your code here
int wordDistance(const char word1[], const char word2[]) {
	int differences = 0;
	for (int i = 0; i < WORD_LENGTH;i++) {
		if (word1[i] != word2[i]) {
			differences += 1;
		}
	}
	return differences;
}

int computeNeighbors(const char dictionary[][6], int N, char* allNeighbors[][MAX_NEIGHBORS], int numNeighbors[]) {
	int totalNeighbors = 0;
	for (int i = 0; i < N; i++) {

		numNeighbors[i] = 0;

		for (int j = 0; j < N; j++) {

			if (wordDistance(dictionary[i], dictionary[j]) == 1) {  // checks if two words differ from the other

				if (numNeighbors[i] < MAX_NEIGHBORS) {

					allNeighbors[i][numNeighbors[i]] = (char*)dictionary[j];

					numNeighbors[i]++;
					totalNeighbors++;
				}
			}
		}
	}
	return totalNeighbors;

}

void printNeighbors(const word[], const char dictionary[][6], int N,
	const char* allNeighbors[][MAX_NEIGHBORS], const int numNeighbors[])
{

	for (int i = 0; i < N; i++) {

		// finding matching word in dictionary
		if (strcmp(word, dictionary[i]) == 0)
		{
			printf("Neighbors of %s:\n", word);

			// print all neighbors of this word
			for (int j = 0; j < numNeighbors[i]; j++)
			{
				printf("%s\n", allNeighbors[i][j]);
			}
			return;
		}
	}
	printf("Word not found in dictionary.\n");
}

//findSolution Function
int findSolution(int currentIndex, int targetIndex, 
	char dictionary[][WORD_LENGTH +1],
	char* allNeighbors[][MAX_NEIGHBORS],int neighborCounts[],
	int visited[], int path[], int* pathLen) {

	visited[currentIndex] = 1; //shows current word as visited

	//Append current index to path
	path[*pathLen] = currentIndex;
	(*pathLen)++;

	//Checks if target is reached
	if(currentIndex == targetIndex) {
		return 1;
	}

	if(*pathLen > MAX_LADDER_LENGTH){
		(*pathLen)--;
			return 0;
	}

	//Explore Neighbors

	for(int i = 0; i < neighborCounts[currentIndex]; i++) {
	
		char* neighbor = allNeighbors[currentIndex][i];

		int nextIndex = (int) ((char(*) [WORD_LENGTH + 1])neighbor - dictionary);

		if(nextIndex >= 0 && visited[nextIndex] == 0){
		
			if(findSolution(nextIndex, targetIndex,
				dictionary, allNeighbors, neighborCounts, 
				visited, path, pathLen)){
				
				return 1;
			}
		
		}	
	}

	//BackTrack
	(*pathLen)--;
	return 0;

}

//------------------------------------------------
// MAIN FUNCTION BEGINS HERE
//------------------------------------------------
int main()
{
	// Variables to hold dictionary
	int N = 0; //length of dictionary

	char(*dictionary)[6] = malloc(MAX_DICTIONARY_SIZE * sizeof(*dictionary));

	if (dictionary == NULL)
	{

		printf("Dictionary allocation fialed. \n");
		return 1;
	}

	createWordList("words.txt", dictionary, &N);
	// NOTE: You may need to change the path to the words.txt file depending 
	// on where you place it in your project directory structure.
	// Ask a TA or instructor for help if your file doesn't load properly.

	//Making sure words are loaded
	if (N <= 0) {

		printf("Dictionary is empty.\n");
		free(dictionary);
		return 1;
	}

	//Resize dictionary to actual number of words

	char(*tempDictionary)[6] = realloc(dictionary, N * sizeof(*dictionary));

	if (tempDictionary == NULL) {

		printf("Dicitionary reallocation failed.\n");
		free(dictionary);
		return 1;
	}
	dictionary = tempDictionary;

	// allocate the 2D neighbor matrix
	char* (*allNeighbors)[MAX_NEIGHBORS] = malloc(N * sizeof(*allNeighbors));

	if (allNeighbors == NULL) {

		printf("Neighbor matrix allocation failed.\n");
		free(dictionary);
		return 1;
	}

	//Allocate 1D neighbor count array
	int* numNeighbors = malloc(N * sizeof(*numNeighbors));

	if (numNeighbors == NULL) {

		printf("Neighbor count allocation failed.\n");
		free(allNeighbors);
		free(dictionary);
		return 1;
	}

	//Populate both arrays
	int totalNeighbors = computeNeighbors(dictionary, N, allNeighbors, numNeighbors);


	// VARIABLES
	char startingWord[WORD_LENGTH + 1];
	char endingWord[WORD_LENGTH + 1];
	char nextWord[WORD_LENGTH + 1];
	char currentWord[WORD_LENGTH + 1];
	int choice;
	char word[WORD_LENGTH + 1];

	//Display menu
	printf("Select one of the following options:\n");
	printf("1. Play the word ladder game\n");
	printf("2. Explore the neighbors of words\n");
	printf("Your choice: ");
	scanf("%d", &choice);

	if (choice == 1) {


		//Let user know the game is starting
		printf("Start Gameplay:\n");

		//Ask user for a starting word
		printf("Choose a word you would like to begin with: ");
		scanf("%5s", startingWord);

		//Ask user for an ending word
		printf("Choose an ending word: ");
		scanf("%5s", endingWord);

		//Starting word becomes current word
		strcpy(currentWord, startingWord);

		//allocate memory for starting word
		char (*ladder)[6] = malloc(sizeof(*ladder));

		if (ladder == NULL) {

			printf("Ladder allocation failed.\n");

			free(numNeighbors);
			free(allNeighbors);
			free(dictionary);

			return 1;
		}
		//Store Starting word as the first word in ladder
		int ladderLength = 1;
		strcpy(ladder[0], startingWord);

		//Max number of suggestions allowed
		const int MAX_SUGGESTIONS = 3;

		// Counting how many suggestions each player used
		int suggestionsUsed = 0;

		//Track which neighbors have already been suggested
		unsigned char (*suggested)[MAX_NEIGHBORS] = calloc(N, sizeof(*suggested));

		//check whether memory allocation succeeded

		if (suggested == NULL) {
			printf("Suggestion memory allocation failed.\n");

			free(ladder);
			free(numNeighbors);
			free(allNeighbors);
			free(dictionary);

			return 1;
		}
		//intial val of the random generator 

		srand((unsigned int)time(NULL));

		//Keep gameplay running so the user can continue entering words
		while (1) {

			//Display the current word and the goal word
			printf("Current word: %s  ", currentWord);
			printf("Goal word: %s     ", endingWord);

			//Ask the user for the next word in the ladder
			printf("\nEnter the next word(or ? for suggestion, CPU to solve): ");
			if (scanf("%5s", nextWord) != 1) {

				printf("Input ended.\n");
				break;
			}

			//CPU Check
			if (strcmp(nextWord, "CPU") == 0){
				
				printf("CPU solver activitated!\n");
				int currentIndex = -1;
				int targetIndex = -1;

				//find current and target words in dictionary
				for(int i = 0; i < N; i++){
				
				if(strcmp(currentWord, dictionary[i]) == 0) {
					currentIndex = i;
				}
				
				if(strcmp(endingWord, dictionary[i]) == 0) {
					targetIndex = i;
				}

			}

			//Check if either wird was not found
			if(currentIndex == -1 || targetIndex == -1){
				printf("No solution\n");
				break;
			}

			int* visited = calloc(N, sizeof(*visited));

			if(visited == NULL){
				printf("Visited allocation failed.\n");
				break;
			}
			
			int path[MAX_LADDER_LENGTH + 1] = { 0 };
			int pathLen = 0;

			for (int i = 0; i < ladderLength; i++){
			
				for(int j = 0; j < N; j++) {
				
					if(strcmp(ladder[i], dictionary[j]) == 0){
						visited[j] = 1;
						break;
					}
				}
			}
			
			int found = findSoultion(currentIndex, targetIndex, dictionary,
				allNeighbors, numNeighbors, visited, path & pathLen);

			if(found == 1){
			
				printf("Solution found !\n");
				printf("Final ladder:\n");

				for(int i = 0; i < ladderLength - 1; i++){
					printf("%s\n", ladder[i])
				}

				for(int i = 0; i < pathLen; i++) {
					printf("%s\n", dicitionary[path[i]]);
				}
				
				printf("Total ladder length: %d\n", ladderLength - 1 + pathLen);

			}else{
				printf("No solution\n");
			}

			free(visited);


			break;

			}

			// check if the player requested a suggestion
			if (strcmp(nextWord, "?") == 0) {

				if (suggestionsUsed >= MAX_SUGGESTIONS) {
					printf("You have used all your suggestions. \n");
					continue;
				}

				//Find the current word in dictionary
				int currentIndex = -1;

				for (int i = 0; i < N; i++) {
					if (strcmp(currentWord, dictionary[i]) == 0) {
						currentIndex = i;
						break;
					}
				}

				//Check if current word was found
				if (currentIndex == -1) {
					printf("Current word not found in dictionary. \n");
					continue;
				}

				//Select randomly from eligible neighbors
				int selectedIndex = -1;
				int availableCount = 0;

				for (int j = 0; j < numNeighbors[currentIndex]; j++) {

					//Skip neighbors already suggested for this word
					if (suggested[currentIndex][j] != 0) {
						continue;
					}

					//Check if neighbor is in ladder

					int alreadyUsed = 0;

					for (int k = 0; k < ladderLength; k++) {
						if (strcmp(allNeighbors[currentIndex][j], ladder[k]) == 0) {
							alreadyUsed = 1;
							break;
						}
					}
					//Don't suggest words already in ladder
					if (alreadyUsed) {
						continue;
					}
					//Randomly select among eligible neighbors
					availableCount++;
						if (rand() % availableCount == 0) {
							selectedIndex = j;
						}
				}
				//Check wheter an unsused neighbor was found
				if (selectedIndex == -1)
				{
					printf("No new suggestions available.\n");
						continue;
				}
				// copy the slected neighborinto nextWord
				strcpy(nextWord, allNeighbors[currentIndex][selectedIndex]);

				//	This neighbor has already been suggested
				suggested[currentIndex][selectedIndex] = 1;

				//Increase the number of suggestions used
				suggestionsUsed++;

				//Display suggested word
				printf("Suggested word: %s\n", nextWord);

				//show how many suggestions remain
				printf("Suggestions remaining: %d\n", MAX_SUGGESTIONS - suggestionsUsed);
			}

			//Check whether the word is in dictionary
			if (isInDictionary(nextWord, dictionary, N) == 1) {

				//Check whether the next word exists in dictionary by exactly one letter
				if (wordDistance(currentWord, nextWord) == 1) {

					//Word passed both checks
					printf("Valid move!\n");

					//Check whether nextword has already appeared in the ladder
					for (int i = 0; i < ladderLength; i++) {

						if (strcmp(ladder[i], nextWord) == 0) {
							printf("Word already appeared on ladder. Game over!\n");
							return 0;
						}
					}

					//Store nextWord in Ladder
					char (*temp)[6] = realloc(ladder, (ladderLength + 1) * sizeof(*ladder));

					if (temp == NULL) {

						printf("Ladder reallocation failed.\n");

						free(ladder);
						free(numNeighbors);
						free(allNeighbors);
						free(dictionary);

						return 1;
					}
					//Updating the ladder pointer
					ladder = temp;

					// store new word
					strcpy(ladder[ladderLength], nextWord);

					//Updating the number of words in ladder
					ladderLength++;


					//Make nextWord the new current word
					strcpy(currentWord, nextWord);

					//Check if nextword is the endingWord
					if (strcmp(nextWord, endingWord) == 0) {

						//Congratulates the user for reaching end goal
						printf("Congragulations! You've reached your end goal:%s\n", endingWord);

						//Prints the full ladder
						printf("Final Ladder:\n");

						for (int i = 0; i < ladderLength; i++) {
							printf("%s\n", ladder[i]);
							
						}
						printf("Total suggestions used: %d\n", suggestionsUsed);
						break;

					}
				}
				else {

					//Word is in dictionary but is not exactly one letter different from current word
					printf("Not a valid move. Try again\n");
				}

			}

			else {
				//The word was not found in dictionary
				printf("Word not found in Dictionary.Try again.\n");
			}

		}
		free(suggested);
		free(ladder);
	}
	



	else if (choice == 2) {
	while (1) {
		printf("Enter a word: ");
		scanf("%5s", word);

		if (strcmp(word, "quit") == 0) {
			break;
		}
		printNeighbors(word, dictionary, N, allNeighbors, numNeighbors);
	}
	}
	else {
		printf("Invalid choice.\n");

		}

		free(numNeighbors);
		free(allNeighbors);
		free(dictionary);

		return 0;
		}







	
	
