#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAP_SIZE 141
#define N_POINTS 4


typedef struct Point Point;
struct Point{
	int x, y;
};

typedef struct Square Square;
struct Square{
	Point points[N_POINTS];
};

typedef struct SquareList SquareList;
struct SquareList{
	Square square;
	SquareList* next;
};

Point create_point(int x, int y){
	Point p;
	p.x = x;
	p.y = y;
	return p;
}

Square* create_square(Point points[N_POINTS]){
	Square* s = (Square*)malloc(sizeof(Square));
	s->points[0] = points[0];
	s->points[1] = points[1];
	s->points[2] = points[2];
	s->points[3] = points[3];
	return s;
}

int point_exists(int x, int y, Square s){
	return	(s.points[0].x == x && s.points[0].y == y) ||
					(s.points[1].x == x && s.points[1].y == y) ||
					(s.points[2].x == x && s.points[2].y == y) ||
					(s.points[3].x == x && s.points[3].y == y);
}

int square_exists(SquareList* head, Square s){
	SquareList* curr = head;
	int all_match;
	while(curr){
		all_match = 1;
		for(int i = 0; i < N_POINTS; ++i){
			if(!point_exists(s.points[i].x, s.points[i].y, curr->square)){
				all_match = 0;
				break;
			}
		}
		if(all_match){
			return 1;
		}
		curr = curr->next;
	}
	return 0;
}

Square* find_square(char map[MAP_SIZE][MAP_SIZE], int x, int y, int distance){
	int nx = x + distance;
	int ny = y + distance;
	if(nx < MAP_SIZE && ny < MAP_SIZE && map[nx][y] == '#' && map[nx][ny] == '#'){
		Point p[N_POINTS] = {create_point(x, y), create_point(nx, y), create_point(x, ny), create_point(nx, ny)};
		Square* new_square = create_square(p);
		return new_square;
	}
	return NULL;
}

SquareList* find_and_create_square(char map[MAP_SIZE][MAP_SIZE], int x, int y, SquareList* head){
	for(int i = y + 1; i < MAP_SIZE; ++i){

		if(map[x][i] != '#'){
			continue;
		}

		Square* s = find_square(map, x, y, i - y);

		if(!s || square_exists(head, *s)){
			continue;
		}

		SquareList* new_square = malloc(sizeof(SquareList));
		new_square->square = *s;
		new_square->next = NULL;

		if(!head){
			head = new_square;
		} else {
			SquareList* tail = head;
			while(tail->next){
				tail = tail->next;
			}
			tail->next = new_square;
		}
	}
	return head;
}

int main(void) {

	char line[BUFSIZ];
	int part1 = 0;
	int part2 = 0;
	char map[MAP_SIZE][MAP_SIZE];
	int n_lines = 0;

	while (fgets(line, BUFSIZ, stdin) != NULL) {
		line[strcspn(line, "\n")] = 0;

		for(int i = 0; i < MAP_SIZE; i++){
			map[n_lines][i] = line[i];
		}
		++n_lines;
	}

	SquareList* head = NULL;

	for(int i = 0; i < MAP_SIZE; ++i){
		for(int j = 0; j < MAP_SIZE; ++j){
			if(map[i][j] == '#'){
				head = find_and_create_square(map, i, j, head);
			} else {
				continue;
			}
		}
	}

	SquareList* curr = head;
	while(curr){
		++part1;
		curr = curr->next;
	}

	printf("part1: %d\n", part1);
	printf("part2: %d\n", part2);
	return 0;
}
