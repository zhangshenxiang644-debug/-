//栈，使用数组等静态存储方式
// #include <stdio.h>
//#include <stdlib.h>
// #define MAXSIZE 100     // 栈最大容量
// int stack[MAXSIZE];     // 用数组存数据
// int top = -1;           // 初始栈顶指针为-1，表示栈是空的

// // 入栈操作
// void push(int x) {
//     if (top < MAXSIZE - 1) { // 判断栈是否满了
//         stack[++top] = x;    // 先加1再赋值，相当于top = top + 1
//     } else {
//         printf("栈满了，不能再加了！\n");
//     }
// }

// // 出栈操作
// int pop() {
//     if (top >= 0) {          // 判断栈是否空
//         return stack[top--]; // 先取值再减1
//     } else {
//         printf("栈空了，不能再拿了！\n");
//         return -1;           // 返回特殊值
//     }
// }

// // 查看栈顶元素
// int peek() {
//     if (top >= 0) {
//         return stack[top];
//     } else {
//         printf("栈空！\n");
//         return -1;
//     }
// }

// // 演示
// int main() {
//     push(10);
//     push(20);
//     printf("栈顶是：%d\n", peek()); // 输出20
//     printf("出栈：%d\n", pop());    // 输出20
//     printf("出栈：%d\n", pop());    // 输出10
//     printf("再出栈：%d\n", pop()); // 输出栈空提示
//     return 0;
// }
//使用动态存储方式链表
// #include<stdio.h>

// typedef struct Node {
//     int data;
//     struct Node* next;
// } Node;

// Node* top = NULL;

// void push(int x) {
//     Node* newNode = malloc(sizeof(Node));
//     newNode->data = x;
//     newNode->next = top;
//     top = newNode;
// }

// int pop() {
//     if (top == NULL) { printf("栈空！\n"); return -1; }
//     int x = top->data;
//     Node* temp = top;
//     top = top->next;
//     free(temp);
//     return x;
// }
// int main(){
//     push(10);
//     push(20);
//     printf("%d\n",pop());
//     printf("%d\n",pop());
//     return 0;
// }
//队列，用静态存储方式储存
#include <stdio.h>
#define MAXSIZE 5

int queue[MAXSIZE];
int front = 0, rear = 0; // front指队头，rear指队尾

// 入队操作
void enqueue(int x) {
    if ((rear + 1) % MAXSIZE == front) {
        printf("队列满了，不能再加！\n");
    } else {
        queue[rear] = x;
        rear = (rear + 1) % MAXSIZE;
    }
}

// 出队操作
int dequeue() {
    if (front == rear) {
        printf("队列空了，不能再拿！\n");
        return -1;
    } else {
        int x = queue[front];
        front = (front + 1) % MAXSIZE;
        return x;
    }
}

// 查看队头
int peek() {
    if (front == rear) {
        printf("队列空！\n");
        return -1;
    } else {
        return queue[front];
    }
}

// 演示
int main() {
    enqueue(1);
    enqueue(2);
    enqueue(3);
    printf("队头是：%d\n", peek());   // 输出1
    printf("出队：%d\n", dequeue());  // 输出1
    printf("出队：%d\n", dequeue());  // 输出2
    printf("队头是：%d\n", peek());   // 输出3
    return 0;
}
//为了区分队列满和队列空，约定少用一个位置，所以队列最多只能放4个元素。
//满队列时，(rear + 1) % MAXSIZE == front成立。

//如果队尾的下一个位置是队头，说明【所有空间都已用完了】（除了一个空位）。
//如果前==后，说明队列空了。