#include<stdio.h>
#include<stdbool.h>
#include<stdlib.h>
//创建不带头结点的
// struct node{
//     int value;
//     struct node *next;
// }
// int main(){
// struct node a;
// struct node b;
// struct node * list=NULL;
// list =&a;
// a.next=&b;
// b.next=NULL;
// return 0;
// }
//创建带头结点的
struct node{
    int value;
    struct node *next;
};
struct node *list_create(int data[],int n){
    //创建头节点
struct node* list=(struct node*)malloc(sizeof(struct node)) ;
if(list==NULL){
    return NULL;
}
struct node* p=list;//p是指到哪里
for(int i=0;i<n;i++){
struct node* cmp=(struct node*)malloc(sizeof(struct node));
cmp->value=data[i];
p->next=cmp;
//p指针后移
p=p->next;
}
p->next=NULL;
return list;
}
//查看链表里面的数据
void list_visit(struct node* list){    //输入头节点的位置即可
    if(list==NULL){
        return;
    }
//链表里面最经典的循环    
for(struct node *p=list->next;p;p=p->next){      //这里面的p相当于是p!=NULL
printf("%d ",p->value);
}
printf("\n");
}
//删除某个结点
bool list_del(struct node* list, int value){
// for (struct node* p=list->next;p;p=p->next){
//     if(p->value==value){
//    };
//这样找到的是指向value的结点，并不是前一个结点
struct node* p;
for(p=list;p->next!=NULL;p=p->next){
    if(p->next->value==value){
        break;
    }
}
if(p->next==NULL){
    return false;
}
//还需要再释放一下被删除的结点
struct node* tmp=p->next;
p->next=tmp->next;
free(tmp);
return true;
}


int main (){
int data[]={1,2,3,4,5,6,7,8,9};
struct node* list=list_create(data,9);
list_visit(list);
list_del(list,4);
list_visit(list);
return 0;   
}