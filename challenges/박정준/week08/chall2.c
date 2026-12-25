#include <stdio.h>
#include <stdlib.h>

typedef struct Node{
	int data;
	struct Node *next;
} Node;

Node *top = NULL;

void push(int data){
	Node *node = (Node*)malloc(sizeof(Node));
	node->data = data;
	node->next = top;
	top = node;
}

int pop(){
	if(top == NULL){
		printf("스택이 비어있습니다.\n");
		return 0;
	}
	Node *temp = top;
	int val = temp->data;
	top = top->next;
	free(temp);
	return val;
}

int peek(){
	if(top == NULL){
		printf("스택이 비어있습니다.\n");
		return 0;
	}
	return top->data;
}

void print_stack(){
	Node *curr = top;
	printf("top -> ");
	while(curr != NULL){
		printf("%d -> ", curr->data);
		curr = curr->next;
	}
	printf("NULL\n");
}

int main(void){
	push(1);
	push(2);
	push(3);
	print_stack();

	pop();
	pop();
	printf("peek: %d\n", peek());
	print_stack();

	pop();
	pop();
	return 0;
}
