#include <stdio.h>
#include <string.h>

#define PATTERN "roygbv"
#define PATTERN_SIZE 6


int get_distance(char instruction, int* position){
	int distance = 0;

	for(int i = *position; i < PATTERN_SIZE; (i++, *position += 1)){
		if(instruction == PATTERN[i] && distance != 0){
			break;
		}
		if(i + 1 == PATTERN_SIZE){
			i = -1;
			*position = i;
		}
		distance += 1;
	}
	return distance;
}

int main(void) {

	char line[BUFSIZ];
	int part1 = 0;
	int part2 = 0;

	while (fgets(line, BUFSIZ, stdin) != NULL) {
		line[strcspn(line, "\n")] = 0;
	}

	char instruction;
	int position = 0;

	for(int i = 0; line[i]; i++){
		instruction = line[i];
		part1 += get_distance(instruction, &position);
	}

	position = 0;
	int remaining = strlen(line);
	int count[PATTERN_SIZE] = {0};

	//count occurrences
	for (int i = 0; line[i]; i++) {
		char *p = strchr(PATTERN, line[i]);
		if (p != NULL) {
			count[p - PATTERN] += 1;
		}
	}

	int bestColor = -1;
	int bestDistance = -1;

	while (remaining > 0) {
		bestColor = -1;
		bestDistance = -1;

		for (int c = 0; c < PATTERN_SIZE; c++) {
			if (count[c] == 0) continue;

			// cycles through
			int distance = (c - position + PATTERN_SIZE) % PATTERN_SIZE;
			if (distance == 0){
				distance = PATTERN_SIZE;
			}

			if (distance > bestDistance) {
				bestDistance = distance;
				bestColor = c;
			}
		}

		part2 += bestDistance;
		position = bestColor;
		count[bestColor]--;
		remaining--;
	}

	printf("part1: %d\n", part1);
	printf("part2: %d\n", part2);
	return 0;
}
