#include<stdio.h>
#include<stdlib.h>
#include<string.h>

typedef struct {
	char hoten[30];
	int masv;
	float d1, d2, d3;
}Data;

typedef struct tagNode {
	Data infor;
	struct tagNode*next, *prev;	
}Node;

typedef struct {
	Node *pHead;
	Node *pTail;
	int spt;
}LList;

void initList(LList *L) {
	L->pHead = NULL;
	L->pTail = NULL;
	L->spt = 0;
}

int emptyList(LList L) {
	return (L.spt == 0);
};

//Thêm vào dâu danh sách
void insert_Head(LList *L, Data x) {
	Node *pp;
	pp = (Node*) malloc(sizeof(Node));
	pp->infor = x;
	pp->next = NULL;
	pp->prev = NULL;
	if(emptyList(*L)) {
		L->pHead = pp;
		L->pTail = pp;
	}
	else {
		L->pHead->prev = pp;
		pp->next = L->pHead;
		L->pHead = pp;
	}
	L->spt++;
}

//Thêm vào cuôi danh sách
void insert_Tail(LList *L, Data x) {
	Node *pp;
	pp = (Node*) malloc(sizeof(Node));
	pp->infor = x;
	pp->next = NULL;
	pp->prev = NULL;
	if(emptyList(*L)) {
		L->pHead = pp;
		L->pTail = pp;
	}
	else {
		L->pTail->next = pp;
		pp->prev = L->pTail;
		L->pTail = pp;
	}
	L->spt++;
}

//Thêm vào giua danh sách
void insert_After(LList *L, Node *q, Data x) {
	Node *pp;
	if(NULL==q) return;
	else{
		pp = (Node*) malloc(sizeof(Node));
		pp->infor = x;
		pp->next = q->next;
		q->next->prev = pp;
		q->next = pp;
		pp->prev = q;
		if(q == L->pTail) L->pTail = pp;
		L->spt++;
	}	
}

//Xóa dau danh sách
void del_Head(LList *L) {
	Node *pp;
	if(emptyList(*L)) return;
	else{
		pp = L->pHead;
		L->pHead = pp->next;
		if(L->pHead != NULL) L->pHead->prev = NULL;
		free(pp);
		L->spt--;
		if(L->pHead == NULL) L->pTail = NULL; 
	}
}

//Xóa giua danh sách
void del_After(LList *L, Node *q){
	Node *pp;
	if(NULL == q) return;
	else{
		pp = q->next;
		q->next = pp->next;
		if(pp->next != NULL) pp->next->prev = q;
	}
}

//Xóa theo tên danh sách
void del_K(LList *L, char K[30]){
	Node *pp = L->pHead, *q;
	while(pp != NULL && !strstr(pp->infor.hoten, K))
		pp = pp->next;
	
	if(NULL == pp) return;
	else
		if(pp == L->pHead ) del_Head(L);
		else {
			q = pp->prev;
			del_After(L,q);
		}
}







void nhap(Data *x) {
	printf("Nhap ma sv: ");
	scanf("%d", &(x->masv));
	if(x->masv > 0) {
		printf("Nhap ma ho ten: ");
		scanf("%s", &(x->hoten));
		printf("Nhap diem mon 1: ");
		scanf("%f", &(x->d1));
		printf("Nhap diem mon 2: ");
		scanf("%f", &(x->d2));
		printf("Nhap diem mon 3: ");
		scanf("%f", &(x->d3));
	}
}

void in(Data x) {
	printf("Ten: %s, Ma: %d, Diem 1: %.2f, Diem 2: %.2f, Diem 3: %.2f\n", x.hoten, x.masv, x.d1, x.d2, x.d3);
}

void processList(LList L) {
	Node *pp = L.pHead;
	while(pp != NULL) {
		in(pp->infor);
		pp = pp->next;
	}
}

int main() {
	LList L;
	int kt = 0;
	Data x;
	initList(&L);
	do{
		printf("\nChuong trinh lam viec voi DSLK don SV\n");
		printf("\n1: Them nut vao dau danh sach");
		printf("\n2: Them nut vao cuoi danh sach");
		printf("\n3: Them nut vao sau mot nut khac trong danh sach");
		printf("\n4: Xoa theo ten");
		printf("\n9: Duyet ds");
		printf("\n0: Thoat");
		printf("\nMoi ban chon: ");
		int chon;
		scanf("%d", &chon);
		switch(chon) {
			case 1:
				printf("Nhap so thong tin sv can them\n");
				nhap(&x);
				if(x.masv > 0)
					insert_Head(&L, x);
				break;
			case 2:
				printf("Nhap so thong tin sv can them\n");
				nhap(&x);
				if(x.masv > 0)
					insert_Tail(&L, x);
				break;
			case 3:
				
				break;
			case 4:
				printf("Nhap ten sv can xoa\n");
				char h[30];
				scanf("%s", h);
				del_K(&L, h);
				break;
			case 9:
				processList(L);
				break;
			case 0:
				printf("Bye\n");
				kt = 1;
			default:
				printf("Khong hop le\n");
		}
	}while(kt==0);
}
