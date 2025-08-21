//////////////////////////////////////////////////////////////////////////////////

/* CE1007/CZ1007 Data Structures
Lab Test: Section E - Binary Trees Questions
Purpose: Implementing the required functions for Question 1 */

//////////////////////////////////////////////////////////////////////////////////

#include <stdio.h>
#include <stdlib.h>

//////////////////////////////////////////////////////////////////////////////////
typedef struct _btnode{//이진트리데이터와 왼쪽 화살표, 오른쪽화살표
	int item;//노드에 저장될 데이터
	struct _btnode *left;//왼쪽 자식 노드를 가리킴
	struct _btnode *right;//오른쪽 자식 노드를 가리킴
} BTNode;   // You should not change the definition of BTNode

/////////////////////////////////////////////////////////////////////////////////

typedef struct _stackNode{//스택간의 노드
    BTNode *btnode; // 스택에 저장할 데이터 (이진트리의 주소(포인터)를 가리킵니다)
    struct _stackNode *next;//스택의 다음 노드를 가리키는 포인터
}StackNode;

typedef struct _stack{
    StackNode *top;//최근에 추가된 노드
}Stack;

///////////////////////// function prototypes ////////////////////////////////////

// You should not change the prototypes of these functions
int identical(BTNode *tree1, BTNode *tree2);

BTNode* createBTNode(int item);

BTNode* createTree();
void push( Stack *stk, BTNode *node);
BTNode* pop(Stack *stk);

void printTree(BTNode *node);
void removeAll(BTNode **node);

///////////////////////////// main() /////////////////////////////////////////////

int main()
{
    int c, s;
    char e;
    BTNode *root1, *root2;

    root1 = NULL;
    root2 = NULL;
    c = 1;

    printf("1: Create a binary tree1.\n");
    printf("2: Create a binary tree2.\n");
    printf("3: Check whether two trees are structurally identical.\n");
    printf("0: Quit;\n");

    while(c != 0){
        printf("Please input your choice(1/2/3/0): ");
        if(scanf("%d", &c) > 0)

        {

            switch(c)
            {
            case 1:
                removeAll(&root1);
                printf("Creating tree1:\n");
                root1 = createTree();
                printf("The resulting tree1 is: ");
                printTree(root1);
                printf("\n");
                break;
            case 2:
                removeAll(&root2);
                printf("Creating tree2:\n");
                root2 = createTree();
                printf("The resulting tree2 is: ");
                printTree(root2);
                printf("\n");
                break;
            case 3:
                s = identical(root1, root2);
                if(s){
                printf("Both trees are structurally identical.\n");
                }
                else{
                printf("Both trees are different.\n");
                }
                removeAll(&root1);
                removeAll(&root2);
                break;
            case 0:
                removeAll(&root1);
                removeAll(&root2);
                break;
            default:
                printf("Choice unknown;\n");
                break;
            }
		}
        else
        {
            scanf("%c",&e);
        }

    }
    return 0;
}

//////////////////////////////////////////////////////////////////////////////////

int identical(BTNode *tree1, BTNode *tree2)
{
    // 1. 두 트리(서브트리)가 모두 비어있으면 동일한 것으로 간주 (기저 사례)
    if (tree1 == NULL && tree2 == NULL)
    {
        return 1; // true
    }

    // 2. 두 트리(서브트리)가 모두 비어있지 않은 경우
    if (tree1 != NULL && tree2 != NULL)
    {
        // 현재 노드의 값이 같고, 왼쪽 서브트리와 오른쪽 서브트리가 모두 동일해야 함
        if (tree1->item == tree2->item &&
            identical(tree1->left, tree2->left) &&
            identical(tree1->right, tree2->right))
        {
            return 1; // true
        }
    }
    
    // 3. 위의 모든 경우에 해당하지 않으면 (한쪽만 비어있거나, 값이 다른 경우)
    // 두 트리는 동일하지 않음
    return 0; // false
}

/////////////////////////////////////////////////////////////////////////////////

BTNode *createBTNode(int item){
    BTNode *newNode = malloc(sizeof(BTNode));//새 노드 할당받고
    newNode->item = item;//함수 인자로 온 데이터 받고
    newNode->left = NULL;//왼쪽 자식 포인터 초기화
    newNode->right = NULL;//오른쪽 자식 포인터 초기화
    return newNode;
}

//////////////////////////////////////////////////////////////////////////////////


BTNode *createTree()
{
    Stack stk;
    BTNode *root, *temp;
    char s;
    int item;

    stk.top = NULL;
    root = NULL;// 루트포인터를 NULL로 초기화

    printf("Input an integer that you want to add to the binary tree. Any Alpha value will be treated as NULL.\n");
    printf("Enter an integer value for the root: ");
    // 노드 값을 입력을 받음
    if(scanf("%d",&item) > 0)
    {
        root = createBTNode(item); //루트 노드 생성
        push(&stk,root);
    }
    else
    {
        scanf("%c",&s);
    }

    while((temp = pop(&stk)) != NULL)
    {

        printf("Enter an integer value for the Left child of %d: ", temp->item);

        if(scanf("%d",&item)> 0)
        {
            temp->left = createBTNode(item);//노드에 왼쪽자식 값을 입력받음
        }
        else
        {
            scanf("%c",&s);
        }

        printf("Enter an integer value for the Right child of %d: ", temp->item);
        if(scanf("%d",&item)>0)
        {
            temp->right = createBTNode(item);//오른쪽 자식 값을 입력받음
        }
        else
        {
            scanf("%c",&s);
        }
        //오른쪽을 먼저 넣고 왼쪽을 나중에 넣음->왼쪽노드가 top에 위치
        //그래서 왼쪽 서브트리부터 순서대로 완성
        if(temp->right != NULL)
            push(&stk,temp->right);
        if(temp->left != NULL)
            push(&stk,temp->left);
    }
    return root;
}

void push( Stack *stk, BTNode *node){
    StackNode *temp;

    temp = malloc(sizeof(StackNode));
    if(temp == NULL)
        return;
    temp->btnode = node;
    if(stk->top == NULL){
        stk->top = temp;
        temp->next = NULL;
    }
    else{
        temp->next = stk->top;
        stk->top = temp;
    }
}

BTNode* pop(Stack *stk){
   StackNode *temp, *top;
   BTNode *ptr;
   ptr = NULL;

   top = stk->top;
   if(top != NULL){
        temp = top->next;
        ptr = top->btnode;

        stk->top = temp;
        free(top);
        top = NULL;
   }
   return ptr;
}

void printTree(BTNode *node){
    if(node == NULL) return;

    printTree(node->left);
    printf("%d ",node->item);
    printTree(node->right);
}

void removeAll(BTNode **node){
    if(*node != NULL){
        removeAll(&((*node)->left));
        removeAll(&((*node)->right));
        free(*node);
        *node = NULL;
    }
}
