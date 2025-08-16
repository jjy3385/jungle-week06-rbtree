#include "rbtree.h"
#include <stdlib.h>

rbtree *new_rbtree(void) {
  rbtree *p = (rbtree *)calloc(1, sizeof(rbtree));
  // TODO: initialize struct if needed
  node_t *nil = (node_t*)calloc(1, sizeof(node_t));
  nil->color = RBTREE_BLACK;
  p->root = nil;
  p->nil = nil;
  return p;
}

void delete_rbtree(rbtree *t) {
  // TODO: reclaim the tree nodes's memory
  node_t *n = t->root;
  removeAllNode(t,&n);
  free(t->nil);
  free(t);
}

// 트리노드 삭제
void removeAllNode(rbtree *t, node_t **n){
  if (*n != t->nil) {
    removeAllNode(t,&((*n)->left));
    removeAllNode(t,&((*n)->right));
    free(*n);
    *n = NULL;
  }
}

node_t *rbtree_insert(rbtree *t, const key_t key) {
  // TODO: implement insert
  node_t *current = t->root;
  node_t *parent = t->nil;


  // newNode 선언 및 초기화
  node_t *newNode = (node_t*)calloc(1,sizeof(node_t));
  newNode->key = key;

  while (current != t->nil) {
    parent = current;
    if (key < current->key) {
      current = current->left;
    } else {
      current = current->right;
    }
  }
  newNode->parent = parent; //삽입 노드의 부모 연결
  
  if (parent == t->nil) {
    t->root = newNode;  // 트리가 비어있으면 삽입 노드가 루트
  } else if (newNode->key < parent->key) {
    parent->left = newNode;
  } else {
    parent->right = newNode;
  }

  // 새 노드의 자식은 모두 경계 노드
  newNode->left = t->nil;
  newNode->right = t->nil;
  // 새 노드는 레드로 시작한다.
  newNode->color = RBTREE_RED;  
  //RB 트리 특성 위반 검사 및 수정
  insert_fixup(t,newNode);
  return newNode;
}

void insert_fixup(rbtree *t, node_t *n) {
  //삼촌노드
  node_t *u = NULL;
  while (n->parent->color == RBTREE_RED) {

    // 새 노드의 부모가 왼쪽 자식인 경우
    if (n->parent == n->parent->parent->left) {
      // 조부모의 오른쪽 자식이 삼촌
      u = n->parent->parent->right;

      // 부모와 삼촌이 모두 RED => 케이스1 
      if (u->color == RBTREE_RED) { 
        n->parent->color = RBTREE_BLACK;
        u->color = RBTREE_BLACK;
        n->parent->parent->color = RBTREE_RED;
        n = n->parent->parent;
      } else {

        // 조부모 - 부모 - 새노드가 꺽여있음 => 케이스2
        if (n == n->parent->right) {
          n = n->parent;
          left_rotate(t,n);           
        }
        // 조부모 - 부모 - 새노드가 왼쪽 방향으로 일직선 => 케이스3
        n->parent->color = RBTREE_BLACK;
        n->parent->parent->color = RBTREE_RED;
        right_rotate(t,n->parent->parent);                  
      }

    } else { // 새 노드의 부모가 오른쪽 자식인 경우
      // 조부모의 왼쪽 자식이 삼촌
      u = n->parent->parent->left;

      // 부모와 삼촌이 모두 RED => 케이스1
      if (u->color == RBTREE_RED) {
        n->parent->color = RBTREE_BLACK;
        u->color = RBTREE_BLACK;
        n->parent->parent->color = RBTREE_RED;
        n = n->parent->parent;
      } else {

        // 조부모 - 부모 - 새노드가 꺽여있음 => 케이스2
        if (n == n->parent->left) {
          n = n->parent;
          right_rotate(t,n);        
        }
        // 조부모 - 부모 - 새노드가 오른쪽 방향으로 일직선 => 케이스3
        n->parent->color = RBTREE_BLACK;
        n->parent->parent->color = RBTREE_RED;
        left_rotate(t,n->parent->parent);  
      }
    }
  }
  t->root->color = RBTREE_BLACK;
}

// 회전 코드는 포인터들만 바꿔주고 있음, 여기선 뭐 색깔은 전혀 신경 안씀
// 아예 RB트리의 특성 규칙같은것도 신경 안쓰는듯

// 왼쪽 회전 : 오른쪽 자식(y)이 서브트리의 루트가 되고 새 노드(n)는 그 왼쪽 자식이 됨
void left_rotate(rbtree *t, node_t *n) {
  node_t *y = n->right;
  n->right = y->left; // y의 왼쪽 서브트리를 n의 오른쪽 서브 트리로 연결 (1)
  if (y->left != t->nil) {  // y의 왼쪽 서브트리가 비어 있지 않은 경우
    y->left->parent = n;  // y의 왼쪽 서브트리의 부모는 n
                          // 이 코드가 (1)과 연결되는 부분,
                          // 부모 -> 자식 연결 +  자식 -> 부모 연결
  }
  y->parent = n->parent;  // n의 부모가 y의 부모가 된다.

  if (n->parent == t->nil) {  // n이 루트인 경우
    t->root = y;  // y기 이제 새 루트
  } else if (n == n->parent->left) {  // n이 왼쪽 자식인 경우
    n->parent->left = y;  // y가 그 자리(부모의 왼쪽자식)를 대체
  } else {
    n->parent->right = y; // n이 오른쪽 자식인 경우 마찬가지로 y가 그 자리 대체
  }
  y->left = n;   // y의 왼쪽 자식은 n
  n->parent = y; // n의 부모는 y (바로 위 코드랑 한세트)
}

// 오른쪽 회전 : 왼쪽 자식(x)이 서브트리의 루트가 되고 새 노드(n)는 그 오른쪽 자식이 됨
void right_rotate(rbtree *t, node_t *n) {
  node_t *x = n->left;
  n->left = x->right; // x의 오른쪽 서브트리를 n의 왼쪽 서브 트리로 연결
  if (x->right != t->nil) { // x의 오른쪽 서브트리가 비어있지 않은 경우
    x->right->parent = n; //x의 오른쪽 서브트리의 부모는 n
  }
  x->parent = n->parent;  // n의 부모가 x의 부모가 된다.

  if (n->parent == t->nil) {  // n이 루트인 경우
    t->root = x; // x가 이제 새 루트
  } else if(n == n->parent->left) { // n이 왼쪽 자식인 경우
    n->parent->left = x;  // y가 그 자리 대체
  } else {
    n->parent->right = x; // n이 오른쪽 자식인 경우, 마찬가지로 y가 그 자리 대체
  }
  x->right = n;   // x의 오른쪽 자식은 n
  n->parent = x;  // n의 부모는 x (바로 위 코드랑 한세트)
}


node_t *rbtree_find(const rbtree *t, const key_t key) {
  // TODO: implement find
  node_t *current = t->root;

  while(current != t->nil) {
    if (current->key > key) {
      current = current->left;
    } else if (current->key < key) {
      current = current->right;
    } else {
      break;
    }
  }

  if (current == t->nil) {
    return NULL;
  }

  return current;
}

node_t *rbtree_min(const rbtree *t) {
  // TODO: implement find
  node_t *cur = t->root;
  while (cur->left != t->nil) {
    cur = cur->left;
  }
  return cur;
}

node_t *rbtree_max(const rbtree *t) {
  // TODO: implement find
  node_t *cur = t->root;
  while (cur->right != t->nil) {
    cur = cur->right;
  }
  return cur;  
}

int rbtree_erase(rbtree *t, node_t *p) {
  // TODO: implement erase
  node_t *y = p;  //삭제되는 노드의 정보(특히 색)  
  node_t *x = NULL;
  color_t y_ori_color = y->color;
  
  if (p->left == t->nil) {  // p 가 오른쪽 자식만 있는 경우
    x = p->right;
    rbtree_transplant(t, p, p->right);  // p 를 오른쪽 자식으로 바꾼다
  } else if (p->right == t->nil) {  // p 가 왼쪽 자식만 있는 경우
    x = p->left;
    rbtree_transplant(t, p, p->left); // p 를 왼쪽 자식으로 바꾼다
  } else {
    y = rbtree_mininum(t, p->right);  // y 는 p의 직후원소
    y_ori_color = y->color;
    x = y->right; //nil 인 경우도 상관없는건가? => 상관없음, 오히려 nil 인 경우에도 rbtree_delete_fixup() 타야되서 필요함
    if (y != p->right) {  // y 가 오른쪽 자식이 아닌 그 서브 트리 따라내려간 노드인 경우 
      rbtree_transplant(t, y,y->right); // y 를 오른쪽 자식으로 바꾼다
      y->right = p->right;  // rbtree_transplant() 를 했어도 여기 y 는 기존에 찾았던 p의 직후원소!!
      y->right->parent = y; // 따라서 여기 코드는 p 위치에 y를 가져다 놓기 위해 p의 오른쪽 자식을 y에 연결하는 처리
    } else {  // y 가 p의 바로 오른쪽 자식인 경우
      x->parent = y;  // if 바로 앞의 x = y->right 와 한쌍
    }
    rbtree_transplant(t, p, y); // 이제 p 위치에 y를 가져다 놓음
    y->left = p->left;    // p의 외쪽자식을 y의 왼쪽자식으로 연결
    y->left->parent = y;  // 위의 코드랑 한쌍
    y->color = p->color;  // y는 p의 색을 취함
  }
  // 메모리 해제 이렇게 그냥 박아넣어놔도 상관없는건가??
  free(p);
  if (y_ori_color == RBTREE_BLACK) {
    rbtree_delete_fixup(t, x);
  }
  return 0;
}

void rbtree_delete_fixup(rbtree *t,node_t *x) {
  node_t *w = NULL; // 형제노드
  while (x != t->root && x->color == RBTREE_BLACK) {
    if (x == x->parent->left) { // x 는 왼쪽자식
      w = x->parent->right; // w는 x의 형제(오른쪽자식)
      
      // w = 레드 => 케이스1
      if (w->color == RBTREE_RED) {   
        w->color = RBTREE_BLACK;
        w->parent->color = RBTREE_RED;
        left_rotate(t, x->parent);
        w = x->parent->right;
      }
      
      // w = 블랙, w의 두 자식 모두 블랙 => 케이스2
      if (w->left->color == RBTREE_BLACK && w->right->color == RBTREE_BLACK) {
        w->color = RBTREE_RED;
        x = x->parent;
      } else {
        // w = 블랙, w의 왼쪽 자식은 레드, 오른쪽 자식은 블랙 => 케이스3
        // 이 조건절이 위의 조건에 맞는 코드 맞나???
        if (w->right->color == RBTREE_BLACK) {
          w->left->color = RBTREE_BLACK;
          w->color = RBTREE_RED;
          right_rotate(t, w);
          w = x->parent->right;
        }

        // w = 블랙, w의 오른쪽 자식은 레드 => 케이스4
        w->color = x->parent->color;
        x->parent->color = RBTREE_BLACK;
        w->right->color = RBTREE_BLACK;
        left_rotate(t, x->parent);
        x = t->root;  // while 루프를 끝낸다는 의미
      }
    } else {  // x 는 오른쪽 자식인 경우
      w = x->parent->left;  // w는 x의 형제(왼쪽자식)
      
      // w = 레드 => 케이스1
      if (w->color == RBTREE_RED) {
        w->color = RBTREE_BLACK;
        w->parent->color = RBTREE_RED;
        right_rotate(t, x->parent);
        w = x->parent->left;
      }

      // w = 블랙, w의 두 자식 모두 블랙 => 케이스2
      if (w->left->color == RBTREE_BLACK && w->right->color == RBTREE_BLACK) {
        w->color = RBTREE_RED;
        x = x->parent;
      } else {
        // w = 블랙, w의 왼쪽 자식은 레드, 오른쪽 자식은 블랙 => 케이스3
        if (w->left->color == RBTREE_BLACK) {
          w->right->color = RBTREE_BLACK;
          w->color = RBTREE_RED;
          left_rotate(t, w);
          w = x->parent->left;
        }

        // w = 블랙, w의 오른쪽 자식은 레드 => 케이스4
        w->color = x->parent->color;
        x->parent->color = RBTREE_BLACK;
        w->left->color = RBTREE_BLACK;
        right_rotate(t, x->parent);
        x = t->root;
      }
    } 
  }
  x->color = RBTREE_BLACK;
}

// 노드 u 가 루트인 서브 트리를 노드 v 가 루트인 서브 트리로 교체하는 함수
void rbtree_transplant(rbtree *t, node_t *u, node_t *v) {
  if (u->parent == t->nil) { // 노드 u 가 트리의 루트인 경우
    t->root = v;  // 트리의 루트는 이제 v
  } else if (u == u->parent->left) {  // u 가 왼쪽 자식인 경우
    u->parent->left = v;  
  } else {  
    u->parent->right = v; // u 가 오른쪽 자식인 경우
  }
  // 위에 코드들은 u의 부모 -> v 연결하는 코드
  // 바로 아래 코드는 v -> 부모 연결하는 코드 
  v->parent = u->parent;
}

// 노드 n 가 루트인 서브 트리의 최소 원소(직후원소)를 찾는 함수
node_t *rbtree_mininum(rbtree *t,node_t *n) {
  while (n->left != t->nil){
    n = n->left;
  }
  return n;
}

// 정렬
int rbtree_to_array(const rbtree *t, key_t *arr, const size_t n) {
  // TODO: implement to_array
  size_t index = 0;
  inorder(t,t->root,arr,&index);
  return 0;
}

void inorder(const rbtree *t, node_t *node, key_t *arr, size_t* index) {
    if (node == t->nil) {
      return;
    }
    inorder(t,node->left,arr,index);
    arr[(*index)++] = node->key;
    inorder(t,node->right,arr,index);
}