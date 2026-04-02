#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* next;
    struct Node* prev;
};

struct Node* head = NULL;

struct Node* createNode(int value){
    struct Node* nn = (struct Node*)malloc(sizeof(struct Node));
    nn->data = value;
    nn->next = NULL;
    nn->prev = NULL;
    return nn;
}

struct Node* createDLL(int n){
    int value;
    struct Node* head2 = NULL;
    struct Node* tail = NULL;
    int i;
	for(i = 0; i < n; i++){
        scanf("%d", &value);
        struct Node* nn = createNode(value);
        if(head2 == NULL){
            head2 = nn;
            tail = nn;
        } else {
            tail->next = nn;
            nn->prev = tail;
            tail = nn;
        }
    }
    return head2;
}

void insertAtBeginning(int value){
    struct Node* nn = createNode(value);
    if(head == NULL){
        head = nn;
    } else {
        nn->next = head;
        head->prev = nn;
        head = nn;
    }
}

void insertAtEnd(int value){
    struct Node* nn = createNode(value);
    if(head == NULL){
        head = nn;
    } else {
        struct Node* temp = head;
        while(temp->next != NULL)
            temp = temp->next;
        temp->next = nn;
        nn->prev = temp;
    }
}

void insertAtPosition(int value, int pos){
    if(pos < 1) return;
    if(pos == 1){
        insertAtBeginning(value);
        return;
    }
    struct Node* nn = createNode(value);
    struct Node* temp = head;
    int count = 1;
    while(count < pos-1 && temp != NULL){
        temp = temp->next;
        count++;
    }
    if(temp == NULL) return;
    nn->next = temp->next;
    nn->prev = temp;
    if(temp->next != NULL)
        temp->next->prev = nn;
    temp->next = nn;
}

void deleteAtBeginning(){
    if(head == NULL) return;
    struct Node* temp = head;
    head = head->next;
    if(head != NULL)
        head->prev = NULL;
    free(temp);
}

void deleteAtEnd(){
    if(head == NULL) return;
    struct Node* temp = head;
    if(temp->next == NULL){
        free(head);
        head = NULL;
        return;
    }
    while(temp->next != NULL)
        temp = temp->next;
    temp->prev->next = NULL;
    free(temp);
}

void deleteAtPosition(int pos){
    if(head == NULL || pos < 1) return;
    if(pos == 1){
        deleteAtBeginning();
        return;
    }
    struct Node* temp = head;
    int count = 1;
    while(count < pos && temp != NULL){
        temp = temp->next;
        count++;
    }
    if(temp == NULL) return;
    if(temp->next != NULL)
        temp->next->prev = temp->prev;
    if(temp->prev != NULL)
        temp->prev->next = temp->next;
    free(temp);
}

void reverseList(){
    if(head == NULL) return;
    struct Node* temp = NULL;
    struct Node* curr = head;
    while(curr != NULL){
        temp = curr->prev;
        curr->prev = curr->next;
        curr->next = temp;
        curr = curr->prev;
    }
    if(temp != NULL)
        head = temp->prev;
}

void concatenate(struct Node* head2){
    if(head == NULL){
        head = head2;
        return;
    }
    if(head2 == NULL) return;
    struct Node* temp = head;
    while(temp->next != NULL)
        temp = temp->next;
    temp->next = head2;
    head2->prev = temp;
}

void display(){
    if(head == NULL) return;
    struct Node* temp = head;
    while(temp != NULL){
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

int main(){
    int choice, value, pos, n;
    struct Node* head2 = NULL;
    while(1){
        scanf("%d", &choice);
        switch(choice){
            case 1:
                scanf("%d", &n);
                head = createDLL(n);
                break;
            case 2: scanf("%d",&value); insertAtBeginning(value); break;
            case 3: scanf("%d",&value); insertAtEnd(value); break;
            case 4: scanf("%d %d",&value,&pos); insertAtPosition(value,pos); break;
            case 5: deleteAtBeginning(); break;
            case 6: deleteAtEnd(); break;
            case 7: scanf("%d",&pos); deleteAtPosition(pos); break;
            case 8: reverseList(); break;
            case 9:
                scanf("%d",&n);
                head2 = createDLL(n);
                concatenate(head2);
                head2 = NULL;
                break;
            case 10: display(); 
            break;
            case 11: 
            printf("Exit");
            break;
            
            default:
                printf("Invalid choice.\n");
        }
    } while (choice != 11);

    return 0;
}

