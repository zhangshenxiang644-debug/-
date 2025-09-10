//二叉树
TreeNode* createNode(int value) {
    TreeNode* node = (TreeNode*)malloc(sizeof(TreeNode));
    node->val = value;
    node->left = NULL;
    node->right = NULL;
    return node;
}
//前序遍历
void preorder(TreeNode* root) {
    if (root == NULL) return;
    printf("%d ", root->val);      // 访问根
    preorder(root->left);          // 访问左
    preorder(root->right);         // 访问右
}
//中序遍历
void inorder(TreeNode* root){
    if(root==NULL) return;
    inorder(root->left);
    printf("%d",rooot->val);
    inorder(root->right);
}
//后序遍历
void postorder(TreeNode* root){
    if(root==NULL) return;
    postorder(root->left);
    postorder(root->right);
    printf("%d",root);
}
//实例
#include <stdio.h>
#include <stdlib.h>

typedef struct TreeNode {
    int val;
    struct TreeNode* left;
    struct TreeNode* right;
} TreeNode;

TreeNode* createNode(int value) {
    TreeNode* node = (TreeNode*)malloc(sizeof(TreeNode));
    node->val = value;
    node->left = NULL;
    node->right = NULL;
    return node;
}

void preorder(TreeNode* root) {
    if (root == NULL) return;
    printf("%d ", root->val);
    preorder(root->left);
    preorder(root->right);
}

void inorder(TreeNode* root) {
    if (root == NULL) return;
    inorder(root->left);
    printf("%d ", root->val);
    inorder(root->right);
}

void postorder(TreeNode* root) {
    if (root == NULL) return;
    postorder(root->left);
    postorder(root->right);
    printf("%d ", root->val);
}

int main() {
    TreeNode* root = createNode(1);
    root->left = createNode(2);
    root->right = createNode(3);

    printf("前序遍历: ");
    preorder(root);      // 输出 1 2 3
    printf("\n");

    printf("中序遍历: ");
    inorder(root);       // 输出 2 1 3
    printf("\n");

    printf("后序遍历: ");
    postorder(root);     // 输出 2 3 1
    printf("\n");

    return 0;
}
//忘记判断root == NULL，会导致回路死循环或程序崩溃。
//忘记malloc后释放节点，长期会导致内存泄漏（后面讲内存管理会深入）。
//遍历代码里左右顺序写错，导致结果异常。

//多个结点实验
// typedef struct TreeNode{
//     int val;
//     struct TreeNode* left;
//     struct TreeNode* right;
// }TreeNode;
// TreeNode* creatnode(int value){
//     TreeNode* node=(TreeNode*)malloc(sizeof(TreeNode));
//     node->val=value;
//     node->left=NULL;
//     node->right=NULL;
//     return node;
// }
// int main(){
//     TreeNode* root=creatnode(1);
//     root->left=creatnode(2);
//     root->right=creatnode(3);
//     root->left->left=creatnode(4);
//     root->left->right=creatnode(5);
// }