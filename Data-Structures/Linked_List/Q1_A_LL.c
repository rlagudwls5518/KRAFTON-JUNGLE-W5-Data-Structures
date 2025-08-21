//////////////////////////////////////////////////////////////////////////////////

/* CE1007/CZ1007 Data Structures
Lab Test: Section A - Linked List Questions
Purpose: Implementing the required functions for Question 1 */

//////////////////////////////////////////////////////////////////////////////////

#include <stdio.h> // 표준 입출력 사용(printf, scanf)
#include <stdlib.h> // 메모리 할당 함수 사용(malloc, free)

//////////////////////////////////////////////////////////////////////////////////
// 연결 리스트의 구조체
typedef struct _listnode{  
	int item;               // 리스트에 저장할 실제 값
	struct _listnode *next; // 다음 노드를 가리키는 포인터
} ListNode;			

typedef struct _linkedlist{
	int size;               // 리스트에 들어있는 노드의 갯수
	ListNode *head;         // 리스트 첫번째 노드를 가리키는 포인터
} LinkedList;			


///////////////////////// function prototypes ////////////////////////////////////

// 함수 선언 부분 

int insertSortedLL(LinkedList *ll, int item);           // 정렬된 상태로 삽입하는 함수

void printList(LinkedList *ll);                         // 리스트 전체를 출력하는 함수
void removeAllItems(LinkedList *ll);                    // 리스트 안에 모든 노드를 삭제하는 함수
ListNode *findNode(LinkedList *ll, int index);          // 특정 인덱스의 해당하는 값을 찾는 함수
int insertNode(LinkedList *ll, int index, int value);  // 특정 위치에 노드를 삽입하는 함수
int removeNode(LinkedList *ll, int index);              // 특정 위치의 노드를 삭제하는 함수


//////////////////////////// main() //////////////////////////////////////////////

int main()
{
	LinkedList ll; // 연결리스트 선언
	int c, i, j; // 사용자 선택, 입력값, 삽입된 위치 저장용 변수 
	c = 1; // 메뉴 루프를 돌기 위한 초기 값

	
	ll.head = NULL; // 리스트의 시작을 비움 (처음에는 아무것도 없긴 함)
	ll.size = 0; // 리스트 크기도 0으로 초기화

	printf("1: Insert an integer to the sorted linked list:\n");        // 정렬된 연결 리스트에 정수를 삽입
	printf("2: Print the index of the most recent input value:\n");     // 가장 최근에 입력된 값의 인덱스를 출력
	printf("3: Print sorted linked list:\n");                           // 정렬된 연결 리스트를 출력                                                     // 정렬된 리스트에 정수 삽입
	printf("0: Quit:");                                                 // 프로그램 종료

	while (c != 0) // 사용자가 0을 입력할 때까지 계속 반복
	{
		printf("\nPlease input your choice(1/2/3/0): ");
		scanf("%d", &c);

		switch (c)
		{
		case 1:
			printf("Input an integer that you want to add to the linked list: ");
			scanf("%d", &i);
			j = insertSortedLL(&ll, i); // 정렬 삽입 함수 호출
			printf("The resulting linked list is: ");
			printList(&ll); // 리스트 출력
			break;
		case 2:
			printf("The value %d was added at index %d\n", i, j);
			break;
		case 3:
			printf("The resulting sorted linked list is: ");
			printList(&ll);
			removeAllItems(&ll);
			break;
		case 0:
			removeAllItems(&ll);
			break;
		default:
			printf("Choice unknown;\n");
			break;
		}


	}
	return 0;
}

//////////////////////////////////////////////////////////////////////////////////
//1. insertSortedLL
// 목표: 오름차순으로 정렬된 연결 리스트에 중복 없이 정수를 삽입
// 요구사항:
// 중복 값은 삽입되지 않음
// 삽입된 위치의 인덱스를 반환, 실패 시 -1 반환

int insertSortedLL(LinkedList *ll, int item){// 정렬삽입 = 숫자를 오름차순으로 삽입시키기 
	/* add your code here */
    ListNode *cur = ll->head; //선언, 리스트 헤드(첫번째 노드)를 가리키는 포인터 cur

    //1.일단 비어있는지 확인
    if(ll == NULL) return -1; // 포인터가 널이면 == 리스트가 존재하지 않으면
    
    if(ll->size == 0 ){ // 리스트가 비어있다면 == 값이 없다면
        insertNode(ll,0,item); // 맨앞에 리스트 삽입 0번 인덱스
        return 0;
    } 

    int index = 0;


    //2.리스트가 비어있지 않다면
    while(cur!=NULL){ // 커런트가 널이 되기 전까지 == 리스트 끝까지
        if(cur->item == item) return -1; // 내가 넣을 값과 같은 값이 있으면 중복이니 -1 출력
        
        if(cur->item > item) break;// 내가 넣을 값보다 크면 멈춰야 됨 다음에 삽입할거라

        cur = cur-> next; // 다음노드로 이동
        index++; // 위치값 증가

    }
    insertNode(ll, index, item);//찾은 위치에 노드 삽입
	
}

///////////////////////////////////////////////////////////////////////////////////

void printList(LinkedList *ll){ // 리스트 출력 함수

	ListNode *cur;
	if (ll == NULL)
		return;
	cur = ll->head;

	if (cur == NULL)
		printf("Empty");
	while (cur != NULL)
	{
		printf("%d ", cur->item);
		cur = cur->next;
	}
	printf("\n");
}


void removeAllItems(LinkedList *ll) // 리스트 초기화 함수
{
	ListNode *cur = ll->head;
	ListNode *tmp;

	while (cur != NULL){
		tmp = cur->next;
		free(cur);
		cur = tmp;
	}
	ll->head = NULL;
	ll->size = 0;
}


ListNode *findNode(LinkedList *ll, int index){ // 리스트 탐색(노드 찾기) 함수

	ListNode *temp;

	if (ll == NULL || index < 0 || index >= ll->size)
		return NULL;

	temp = ll->head;

	if (temp == NULL || index < 0)
		return NULL;

	while (index > 0){
		temp = temp->next;
		if (temp == NULL)
			return NULL;
		index--;
	}

	return temp;
}

int insertNode(LinkedList *ll, int index, int value){ // 노드 삽입 기능

	ListNode *pre, *cur;

	if (ll == NULL || index < 0 || index > ll->size + 1)
		return -1;

	// If empty list or inserting first node, need to update head pointer
	if (ll->head == NULL || index == 0){
		cur = ll->head;
		ll->head = malloc(sizeof(ListNode));
		ll->head->item = value;
		ll->head->next = cur;
		ll->size++;
		return 0;
	}


	// Find the nodes before and at the target position
	// Create a new node and reconnect the links
	if ((pre = findNode(ll, index - 1)) != NULL){
		cur = pre->next;
		pre->next = malloc(sizeof(ListNode));
		pre->next->item = value;
		pre->next->next = cur;
		ll->size++;
		return 0;
	}

	return -1;
}


int removeNode(LinkedList *ll, int index){ // 노드 삭제기능

	ListNode *pre, *cur;

	// Highest index we can remove is size-1
	if (ll == NULL || index < 0 || index >= ll->size)
		return -1;

	// If removing first node, need to update head pointer
	if (index == 0){
		cur = ll->head->next;
		free(ll->head);
		ll->head = cur;
		ll->size--;

		return 0;
	}

	// Find the nodes before and after the target position
	// Free the target node and reconnect the links
	if ((pre = findNode(ll, index - 1)) != NULL){

		if (pre->next == NULL)
			return -1;

		cur = pre->next;
		pre->next = cur->next;
		free(cur);
		ll->size--;
		return 0;
	}

	return -1;
}