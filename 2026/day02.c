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
	int position = 0;
	int length = 0;

	while (fgets(line, BUFSIZ, stdin) != NULL) {
		line[strcspn(line, "\n")] = 0;
		length = strlen(line);
	}

	for(int i = 0; i < length; i++){
		char instruction = line[i];
		part1 += get_distance(instruction, &position);
	}

	printf("part1: %d\n", part1);
	printf("part2: %d\n", part2);
	return 0;
}
