#include<stdio.h>
#include<stdlib.h>
#include<string.h>
// Product node (BST) struct
Product {
int id, qty; char name[30];
struct Product *left, *right;
};
// Transaction node (Linked List) struct Transaction {
char detail[100];
struct Transaction *next;
};
struct Product *root = NULL;
struct Transaction *history = NULL;
// Create new product
struct Product* newProduct(int id, char name[], int qty) {
struct Product* p = (struct Product*)malloc(sizeof(struct Product)); p->id = id; strcpy(p-
>name, name); p->qty = qty;
p->left = p->right = NULL; return p;
}
// Insert product into BST
struct Product* insert(struct Product* node, int id, char name[], int qty) { if (!node) {
// log transaction
struct Transaction* t = (struct Transaction*)malloc(sizeof(struct Transaction)); sprintf(t->detail, "Added
Product %d (%s), Qty=%d", id, name, qty); t->next = history; history = t;
return newProduct(id, name, qty);
}
if (id < node->id) node->left = insert(node->left, id, name, qty);
else if (id > node->id) node->right = insert(node->right, id, name, qty); else printf("Product already exists!\n");
return node;
}
// Search product by id
struct Product* search(struct Product* node, int id) { if (!node || node->id
== id) return node;
if (id < node->id) return search(node->left, id); return
search(node->right, id);
}
// Update stock
void updateStock(int id, int change) { struct Product* p =
search(root, id);
if (!p) { printf("Not found!\n"); return; } p->qty += change;
struct Transaction* t = (struct Transaction*)malloc(sizeof(struct Transaction)); sprintf(t-
>detail, "Updated Product %d (%s), NewQty=%d", p->id, p-
>name, p->qty);
t->next = history; history = t;
}
return newProduct(id, name, qty);
}
if (id < node->id) node->left = insert(node->left, id, name, qty);
else if (id > node->id) node->right = insert(node->right, id, name, qty); else printf("Product already exists!\n");
return node;
}
// Search product by id
struct Product* search(struct Product* node, int id) { if (!node || node->id
== id) return node;
if (id < node->id) return search(node->left, id); return
search(node->right, id);
}
// Update stock
void updateStock(int id, int change) { struct Product* p =
search(root, id);
if (!p) { printf("Not found!\n"); return; } p->qty += change;
struct Transaction* t = (struct Transaction*)malloc(sizeof(struct Transaction)); sprintf(t-
>detail, "Updated Product %d (%s), NewQty=%d", p->id, p-
>name, p->qty);
t->next = history; history = t;
}
// Display products inorder
void inorder(struct Product* node) { if (!node) return;
inorder(node->left);
printf("ID:%d Name:%s Qty:%d\n", node->id, node->name, node->qty); inorder(node->right);
}
// Display transaction history void showHistory()
{
struct Transaction* t = history;
if (!t) { printf("No history.\n"); return; 
}
while (t) { printf("%s\n", t->detail); t = t->next;
 }
}
int main() 
{
int ch, id, qty; char name[30];
while (1)
{
printf("\n1.Add 2.Search 3.Update 4.ViewAll 5.History 6.Exit\nChoice: "); scanf("%d",
&ch); if (ch
== 1) 
{
printf("Enter id name qty: "); scanf("%d %s %d", &id, name,
&qty); root = insert(root, id, name, qty);
}
else if (ch == 2) {
printf("Enter id: "); scanf("%d", &id); struct Product*
p = search(root, id);
if (p) printf("Found: %s (Qty=%d)\n", p->name, p->qty); else printf("Not found!\n");
}
else if (ch == 3) {
printf("Enter id change(+/-): ");
scanf("%d %d", &id, &qty); updateStock(id, qty);
}
else if (ch == 4) inorder(root);
else if (ch == 5) showHistory(); else if (ch
== 6) break;
else printf("Invalid!\n");
}
return 0;
}
