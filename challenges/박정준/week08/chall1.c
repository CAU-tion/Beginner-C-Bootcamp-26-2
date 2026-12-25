#include <stdio.h>
#include <stdlib.h>

typedef struct Node{
	int data;
	struct Node *next;
} Node;

Node* create_node(int value){
	Node *new_node = (Node *)malloc(sizeof(Node));
	if(new_node == NULL){
		printf("메모리 할당 실패");
		exit(1);
	}
	new_node->data = value;
	new_node->next = NULL;
	return new_node;
}

void append(Node **head, int value){
	Node *new_node = create_node(value);

	if(*head == NULL){
		*head = new_node;
		return;
	}

	Node *curr = *head;
	while(curr->next != NULL){
		curr = curr->next;
	}

	curr->next = new_node;
}

void delete_node(Node **head, int value){
	if(*head == NULL){
		printf("리스트가 비어 있어 %d를 삭제할 수 없습니다.\n", value);
		return;
	}

	Node *curr = *head;
	Node *prev = NULL;

	if(curr->data == value){
		*head = curr->next;
		free(curr);
		printf("%d 노드를 삭제했습니다.\n", value);
		return;
	}

	while(curr != NULL && curr->data != value){
		prev = curr;
		curr = curr->next;
	}

	if(curr == NULL){
		printf("%d 값을 가진 노드를 찾지 못했습니다.\n", value);
		return;
	}

	prev->next = curr->next;
	free(curr);
	printf("%d 노드를 삭제했습니다.\n", value);
}

void print_list(const Node *head){
	const Node *curr = head;
	while(curr != NULL){
		printf("[%d] -> ", curr->data);
		curr = curr->next;
	}
	printf("NULL\n");
}

void free_list(Node **head){
	Node *curr = *head;
	while(curr != NULL){
		Node *next = curr->next;
		free(curr);
		curr = next;
	}
	*head = NULL;
}

int main(void){
	Node *head = NULL;

    printf("=== 1. 노드 5개 추가 후 출력 ===\n");
    append(&head, 10);
    append(&head, 20);
    append(&head, 30);
    append(&head, 40);
    append(&head, 50);
    print_list(head);

    printf("\n=== 2. 중간 노드(30) 삭제 후 출력 ===\n");
    delete_node(&head, 30);
    print_list(head);

    printf("\n=== 3. 모든 노드 해제 ===\n");
    free_list(&head);
    print_list(head);

	return 0;
}
