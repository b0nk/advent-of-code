#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LENGTH 3


typedef struct Node Node;
struct Node {
	int value, amount;
	Node *next;
};

void initialize_top(Node* top[], Node* n){
	for(int i = 0; i < LENGTH; i++){
		n->amount = n->value;
		top[i] = n;
	}
}

void initialize_bottom(Node* bottom[], Node* n){
	for(int i = 0; i < LENGTH; i++){
		n->amount = n->value;
		bottom[i] = n;
	}
}

void process_bottom(Node* n, Node* bottom[]){
	for(int i = 0; i < LENGTH; i++){
		if(n->amount < bottom[i]->amount){
			for(int j = LENGTH; j > i; j--){
				bottom[j] = bottom[j-1];
			}
			bottom[i] = n;
			break;
		}
	}
}

void process_top(Node* n, Node* top[]){
	for(int i = 0; i < LENGTH; i++){
		if(n->amount > top[i]->amount){
			for(int j = LENGTH; j > i; j--){
				top[j] = top[j-1];
			}
			top[i] = n;
			break;
		}
	}
}

int node_exists(Node* n, int value){
	Node* head = n;
	Node* curr = head;
	while(curr){
		if(curr->value == value){
			curr->amount += 1;
			return 1;
		}
		curr = curr->next;
	}
	return 0;
}

Node* create_node(int value) {
	Node *n = (Node *)malloc(sizeof(Node));
	n->value = value;
	n->amount = 1;
	n->next = NULL;
	return n;
}

int main(void) {

	char line[BUFSIZ];
	int part1 = 1;
	int part2 = 1;
	Node* head = NULL;
	Node* curr = NULL;
	Node* top[LENGTH];
	Node* bottom[LENGTH];

	int value = 0;

	while (fgets(line, BUFSIZ, stdin) != NULL) {
		line[strcspn(line, "\n")] = 0;
		sscanf(line, "%d", &value);
		if(!node_exists(head, value)){
			if (curr) {
				curr->next = create_node(value);
				curr = curr->next;
			} else {
				curr = create_node(value);
				head = curr;
			}
		}
	}

	curr = head;
	initialize_top(top, create_node(0));
	initialize_bottom(bottom, create_node((unsigned int) -1 >> 1));

	while(curr){
		process_top(curr, top);
		process_bottom(curr, bottom);
		curr = curr->next;
	}

	for(int i = 0; i < LENGTH; i++){
		part1 *= top[i]->value;
		part2 *= bottom[i]->value;
	}

	printf("part1: %d\n", part1);
	printf("part2: %d\n", part2);
	return 0;
}
